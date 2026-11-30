#include "Model.h"
#include <set>

#include "ConstantBuffer.h"

CModel::CModel(const ComPtr<ID3D11Device>& pDevice, const ComPtr<ID3D11DeviceContext>& pContext)
    : CComponent { pDevice, pContext }
{
}

HRESULT CModel::Initialize_Prototype(const vector<MESH_DATA>& MeshDatas, const vector<FBX_NODE_DATA>& NodeDatas, const map<string, string>& JointMap)
{
    if (m_pDevice == nullptr || m_pContext == nullptr)
        return E_FAIL;

    if (MeshDatas.empty() && NodeDatas.empty())
        return E_FAIL;

    // 메시가 없는 모델도 노드가 저장돼 있으면 이미 초기화된 상태다.
    if (!m_Meshes.empty() || !m_NodeDatas.empty())
        return E_FAIL;

    /* Fbx VIBuffer 메시로 만들고 저장 */

    for (const MESH_DATA& MeshData : MeshDatas)
    {
        m_Meshes.push_back(CVIBuffer_Mesh::Create(m_pDevice, m_pContext, MeshData));

        if (m_Meshes.back() == nullptr)
        {
            m_Meshes.pop_back();
            return E_FAIL;
        }
    }

    m_NodeDatas = NodeDatas;
    m_MeshDatas = MeshDatas;

    m_JointMap = JointMap;

    // 뼈 행렬 상수 버퍼 (단위 행렬로 초기화)
    m_BoneMatrices.resize(m_iMaxBones);

    for (auto& BoneMatrix : m_BoneMatrices)
        XMStoreFloat4x4(&BoneMatrix, XMMatrixIdentity());

    m_pCB = CConstantBuffer::Create(m_pDevice, m_pContext, m_BoneMatrices.data(),
        static_cast<uint32_t>(sizeof(float4x4_t) * m_iMaxBones));
    if (nullptr == m_pCB)
        return E_FAIL;

    /* 노드와 클러스터 연결 */
    map<uint64_t, int32_t>  NodeIndicies;

    for (uint64_t iNode = 0; iNode < m_NodeDatas.size(); ++iNode)
    {
        NodeIndicies.emplace(m_NodeDatas[iNode].iNodeID, static_cast<int32_t>(iNode));
    }


    for (MESH_DATA& MeshDatas : m_MeshDatas)
    {
        for (FBX_SKIN_DATA& SkinDatas : MeshDatas.FbxSkins)
        {
            for (FBX_CLUSTER_DATA& ClusterDatas : SkinDatas.FbxClusters)
            {
                auto    iter = NodeIndicies.find(ClusterDatas.iBoneID);
                if (iter == NodeIndicies.end())
                    return E_FAIL;

                ClusterDatas.iNodeIndex = iter->second;
            }
        }
    }

    /* 뼈 매핑을 위한 노드에 뼈 이름 저장 */
    for (uint64_t iNode = 0; iNode < m_NodeDatas.size(); ++iNode)
    {
        FBX_NODE_DATA& NodeData = m_NodeDatas[iNode];
        if (!NodeData.isBone)
            continue;

        auto    iter = m_BoneIndicies.emplace(NodeData.strName, static_cast<int32_t>(iNode));
        if (!iter.second)
            return E_FAIL;
    }


    return S_OK;
}

HRESULT CModel::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    // 사본의 뼈 상태는 원형에서 가져오지 않고 새로 준비합니다.
    m_SourceNodeIndices.clear();
    m_NodeMatrices.clear();

    // 사본의 조립 상태는 원형에서 물려받지 않고 새로 준비합니다.
    m_SourceNodeIndices.clear();
    m_NodeMatrices.clear();

    // 사본이 원본의 조립된 파츠를 그대로 공유하지 않도록 비운다.
    m_Parts.clear();

    return S_OK;
}

HRESULT CModel::Render(uint32_t iMeshIndex)
{
    if (iMeshIndex >= m_Meshes.size() || nullptr == m_Meshes[iMeshIndex])
        return E_FAIL;

    m_Meshes[iMeshIndex]->Begin();
    m_Meshes[iMeshIndex]->Render();
    m_Meshes[iMeshIndex]->End();

    return S_OK;
}

HRESULT CModel::Assemble(const CModel& SourceModel,const map<wstring_t, shared_ptr<CModel>>& PartModels)
{
    vector<shared_ptr<CModel>> Parts;

    // 한 항목에서 파츠 이름과 모델을 함께 꺼낸다.
    for (const auto& [strPartName, pPart] : PartModels)
    {
        // 교체할 파츠를 구분할 수 있도록 이름이 있어야 한다.
        if (strPartName.empty())
            return E_FAIL;

        // 없는 모델이나 전체 모델 자신을 파츠로 넣지 못하게 한다.
        if (nullptr == pPart || pPart.get() == this)
            return E_FAIL;

        // 파츠가 다른 파츠를 소유하는 중첩 연결을 막는다.
        if (!pPart->m_Parts.empty())
            return E_FAIL;

        // 다른 이름으로 같은 모델을 중복 등록하는 것도 막는다.
        if (find(Parts.begin(), Parts.end(), pPart) != Parts.end())
            return E_FAIL;

        Parts.push_back(pPart);
    }

    // 각 파츠에서 기준 모델과 같은 이름의 뼈를 찾아,
    // 정점 계산에 사용할 기본 자세를 준비한다.
    for (const auto& pPart : Parts)
    {
        // 각 파츠를 별도로 전달받은 기준 뼈대에 연결한다.
        if (FAILED(pPart->Bind_Source(SourceModel)))
            return E_FAIL;
    }

    // 계산이 끝나면 이름과 모델을 함께 보관한다.
    m_Parts = PartModels;

    return S_OK;
}

HRESULT CModel::Set_Animation(const shared_ptr<FBX_ANIM_DATA>& pAnimData)
{
    /* 재생할 클립 지정 + 뼈 이름으로 채널↔노드 연결 */
    if (nullptr == pAnimData || 0 == pAnimData->iFrameCount)
        return E_FAIL;

    vector<int32_t> ChannelNodeIndices(pAnimData->Channels.size(), -1);

    for (size_t iChannel = 0; iChannel < pAnimData->Channels.size(); ++iChannel)
    {
        ChannelNodeIndices[iChannel] = Find_BoneIndex(pAnimData->Channels[iChannel].strBoneName);
    }

    m_pAnimData = pAnimData;
    m_ChannelNodeIndices.swap(ChannelNodeIndices);

    // 새 동작은 처음부터 재생
    m_fAnimTime = 0.0;

    return S_OK;
}

HRESULT CModel::Play_Animation(f64_t fTimeDelta)
{
    /* 조립 모델: 재생 시간 진행 → 공통 뼈대 자세 계산 → 파츠에 전달 */

    if (nullptr == m_pAnimData || m_pAnimData->fDuration <= 0.0)
        return E_FAIL;

    // 1. 재생 위치 진행 (끝나면 처음으로 돌아가 반복 재생)
    m_fAnimTime += fTimeDelta;
    if (m_fAnimTime >= m_pAnimData->fDuration)
        m_fAnimTime -= m_pAnimData->fDuration;

    // 2. 지금 시간의 로컬 → 글로벌
    vector<float4x4_t> LocalMatrices;

    if (FAILED(Sample_LocalMatrices(m_fAnimTime, LocalMatrices)))
        return E_FAIL;

    if (FAILED(Calculate_GlobalMatrices(LocalMatrices, m_GlobalMatrices)))
        return E_FAIL;

    // 3. 각 파츠에 자세 전달 + 정점 다시 계산
    for (const auto& [strPartName, pPart] : m_Parts)
    {
        if (FAILED(pPart->Apply_SourcePose(m_GlobalMatrices)))
            return E_FAIL;
    }

    return S_OK;
}

void CModel::Build_BoneMapping(const CModel& SourceModel, vector<int32_t>& SourceNodeIndices) const
{
    /* 뼈 매핑을 위해서 서로 다른 Fbx모델의 똑같은 뼈 이름 찾기 */

    // 공통 뼈가 없는 경우는 -1로 처리하기 위해서 일단 뼈 개수만큼 -1로 vector를 전부 채우기
    SourceNodeIndices.assign(m_NodeDatas.size(), -1);

    for (uint64_t iNode = 0; iNode < m_NodeDatas.size(); ++iNode)
    {
        const FBX_NODE_DATA& NodeData = m_NodeDatas[iNode];
        if (!NodeData.isBone)
            continue;

        // 매핑 표에 있으면 표가 가리키는 뼈를, 없으면 같은 이름의 뼈를 따라간다
        auto iter = m_JointMap.find(NodeData.strName);
        const string& strSourceName = (iter != m_JointMap.end()) ? iter->second : NodeData.strName;

        SourceNodeIndices[iNode] = SourceModel.Find_BoneIndex(strSourceName);
    }
}

HRESULT CModel::Build_DefaultPose(const CModel& SourceModel, const vector<int32_t>& SourceNodeIndices, vector<float4x4_t>& NodeMatrices) const
{
    /* 뼈 매핑 : 대응되는 번호, 즉 공통 뼈들을 글로벌 행렬 가져와서 저장 */

    if (SourceNodeIndices.size() != m_NodeDatas.size())
        return E_FAIL;

    vector<float4x4_t> Matrices(m_NodeDatas.size());

    for (size_t iNode = 0; iNode < m_NodeDatas.size(); ++iNode)
    {
        const int32_t iSourceIndex = SourceNodeIndices[iNode];
        const FBX_NODE_DATA* pPoseNode = &m_NodeDatas[iNode];

        if (iSourceIndex >= 0)
        {
            if (static_cast<size_t>(iSourceIndex) >= SourceModel.m_NodeDatas.size())
                return E_FAIL;

            pPoseNode = &SourceModel.m_NodeDatas[iSourceIndex];
        }

        for (int32_t iRow = 0; iRow < 4; ++iRow)
        {
            for (int32_t iCol = 0; iCol < 4; ++iCol)
            {
                Matrices[iNode].m[iRow][iCol] = static_cast<f32_t>(pPoseNode->GlobalMatrix[iRow][iCol]);
            }
        }
    }

    // NodeMatrices에다가 부모 뼈의 기본 자세 글로벌 행렬인 m_NodeDatas를 저장해놓는다.
    // 그러면 이제 NodeMatrices를 가지고 애니메이션에 따른 현재 자세를 계산하는데 사용할 것이다.
    NodeMatrices.swap(Matrices);
    return S_OK;
}

HRESULT CModel::Bind_Source(const CModel& SourceModel)
{
    vector<int32_t> SourceNodeIndices;
    vector<float4x4_t> NodeMatrices;

    Build_BoneMapping(SourceModel, SourceNodeIndices);

    if (FAILED(Build_DefaultPose(SourceModel, SourceNodeIndices, NodeMatrices)))
        return E_FAIL;
    

    m_SourceNodeIndices.swap(SourceNodeIndices);
    m_NodeMatrices.swap(NodeMatrices);

    return S_OK;
}

HRESULT CModel::Calculate_GlobalMatrices(const vector<float4x4_t>& LocalMatrices, vector<float4x4_t>& GlobalMatrices) const
{
    /* 로컬 행렬 → 글로벌 행렬 (로컬 * 부모 글로벌) */

    if (LocalMatrices.size() != m_NodeDatas.size())
        return E_FAIL;

    GlobalMatrices.resize(m_NodeDatas.size());

    for (uint64_t iNode = 0; iNode < m_NodeDatas.size(); ++iNode)
    {
        const matrix_t LocalMatrix = XMLoadFloat4x4(&LocalMatrices[iNode]);
        const int32_t  iParent = m_NodeDatas[iNode].iParentIndex;

        // 루트는 부모가 없으니 로컬이 곧 글로벌
        if (iParent < 0)
        {
            XMStoreFloat4x4(&GlobalMatrices[iNode], LocalMatrix);
            continue;
        }

        // 트리구조라서 부모 번호가 자식 번호보다 작아야 한다
        if (static_cast<uint64_t>(iParent) >= iNode)
            return E_FAIL;

        const matrix_t ParentGlobalMatrix = XMLoadFloat4x4(&GlobalMatrices[iParent]);

        // 내 글로벌 = 내 로컬 × 부모 글로벌
        XMStoreFloat4x4(&GlobalMatrices[iNode], XMMatrixMultiply(LocalMatrix, ParentGlobalMatrix));
    }

    return S_OK;
}

void CModel::Get_DefaultLocalMatrices(vector<float4x4_t>& LocalMatrices) const
{
    /* FBX 기본 자세의 로컬 행렬 목록 */
    LocalMatrices.resize(m_NodeDatas.size());

    for (uint64_t iNode = 0; iNode < m_NodeDatas.size(); ++iNode)
    {
        for (int32_t iRow = 0; iRow < 4; ++iRow)
        {
            for (int32_t iCol = 0; iCol < 4; ++iCol)
            {
                LocalMatrices[iNode].m[iRow][iCol] = static_cast<f32_t>(m_NodeDatas[iNode].LocalMatrix[iRow][iCol]);
            }
        }
    }

}

HRESULT CModel::Sample_LocalMatrices(f64_t fTime, vector<float4x4_t>& LocalMatrices) const
{
    /* t초의 로컬 행렬 목록 (모델 노드 순서) */

    if (nullptr == m_pAnimData || 0 == m_pAnimData->iFrameCount)
        return E_FAIL;

    // 1. 애니메이션에 없는 노드를 위해 기본 자세로 먼저 채움
    Get_DefaultLocalMatrices(LocalMatrices);

    // 2. 시간 → 칸 번호 (일단 보간 없이 앞 칸 사용)
    uint32_t iFrame = static_cast<uint32_t>(fTime * m_pAnimData->fSampleRate);
    iFrame = min(iFrame, m_pAnimData->iFrameCount - 1);

    // 3. 채널(t초 로컬 행렬) 값을 연결된 노드 자리에 덮어쓰기
    for (size_t iChannel = 0; iChannel < m_pAnimData->Channels.size(); ++iChannel)
    {
        const int32_t iNode = m_ChannelNodeIndices[iChannel];
        if (iNode < 0)
            continue;

        LocalMatrices[iNode] = m_pAnimData->Channels[iChannel].LocalMatrices[iFrame];
    }

    return S_OK;
}

HRESULT CModel::Apply_SourcePose(const vector<float4x4_t>& SourceGlobalMatrices)
{
    /* 파츠: 뼈 매핑표대로 공통 뼈대 자세를 내 뼈 자리에 복사 */
    
    if (m_SourceNodeIndices.size() != m_NodeMatrices.size())
        return E_FAIL;

    for (uint64_t iNode = 0; iNode < m_NodeMatrices.size(); ++iNode)
    {
        const int32_t iSourceIndex = m_SourceNodeIndices[iNode];

        // 공통 뼈대에 없는 뼈는 Build_DefaultPose에서 넣은 기본 자세 유지
        if (iSourceIndex < 0)
            continue;

        if (static_cast<uint64_t>(iSourceIndex) >= SourceGlobalMatrices.size())
            return E_FAIL;

        m_NodeMatrices[iNode] = SourceGlobalMatrices[iSourceIndex];
    }

    return S_OK;
}

HRESULT CModel::Bind_VertexShader(uint32_t iMeshIndex, uint32_t iSlot)
{
    /*
        목적: 셰이더가 쓸 "뼈 번호 → 스킨 행렬" 표를 만들어서 상수 버퍼(b2)에 올린다.

        - 뼈 번호  = 클러스터 순서 번호 (2단계 Build_AnimVertices에서 정점에 넣은 번호)
        - 스킨 행렬 = "기본 자세의 정점"을 "지금 뼈 자세의 정점"으로 옮기는 행렬
    */

    // 없는 메시 번호면 실패
    if (iMeshIndex >= m_Meshes.size() || iMeshIndex >= m_MeshDatas.size())
        return E_FAIL;

    // 정적 메시(뼈 없음)는 표가 필요 없으니 아무것도 안 하고 성공 처리
    if (!m_Meshes[iMeshIndex]->Is_Skinned())
        return S_OK;

    const MESH_DATA& MeshData = m_MeshDatas[iMeshIndex];

    // 이 엔진은 메시 하나에 스킨 하나만 지원한다.
    if (MeshData.FbxSkins.size() != 1)
        return E_FAIL;

    // 클러스터 = "뼈 하나 + 그 뼈에 붙은 정점 목록 + 바인드 정보"
    // 이 배열의 순서가 그대로 "뼈 번호"가 된다.
    const vector<FBX_CLUSTER_DATA>& Clusters = MeshData.FbxSkins[0].FbxClusters;

    // 상수 버퍼에 담을 수 있는 최대 개수(1024)를 넘으면 실패
    if (Clusters.size() > m_iMaxBones)
        return E_FAIL;

    /* ---------- 표 만들기: 클러스터(뼈)마다 스킨 행렬 하나 ---------- */
    for (uint64_t iCluster = 0; iCluster < Clusters.size(); ++iCluster)
    {
        // 이 클러스터가 가리키는 뼈가 "우리 노드 배열"에서 몇 번인지
        // (Bind_Source에서 이름으로 찾아 미리 정해 둔 번호)
        const int32_t iNode = Clusters[iCluster].iNodeIndex;

        // 노드 번호가 잘못됐으면 실패
        if (iNode < 0 || static_cast<uint64_t>(iNode) >= m_NodeMatrices.size())
            return E_FAIL;

        // OffsetMatrix  : 기본 자세의 정점 → "뼈 기준 위치"로 바꾸는 행렬 (로딩 때 계산, 고정)
        // m_NodeMatrices: 그 뼈의 "지금 자세" (애니메이션이 매 프레임 바꿈)
        //
        // 두 개를 곱하면: 기본 자세 정점 → 뼈 기준 → 지금 뼈 자세를 따라 이동
        //               = 스킨 행렬
        XMStoreFloat4x4(&m_BoneMatrices[iCluster],
            XMMatrixMultiply(XMLoadFloat4x4(&Clusters[iCluster].OffsetMatrix),
                XMLoadFloat4x4(&m_NodeMatrices[iNode])));
    }

    /* ---------- 표를 GPU로 보내기 ---------- */

    // 1024칸 전부가 아니라, 실제 쓰는 클러스터 수만큼만 복사한다.
    if (FAILED(m_pCB->Update(m_BoneMatrices.data(), static_cast<uint32_t>(sizeof(float4x4_t) * Clusters.size()))))
        return E_FAIL;

    // 정점 셰이더의 iSlot(b2)에 연결 → 셰이더의 g_BoneMatrices[]로 읽게 된다.
    return m_pCB->Bind_VertexShader(iSlot);
}

int32_t CModel::Find_BoneIndex(const string& strBoneName) const
{
    auto    iter = m_BoneIndicies.find(strBoneName);
    if (iter == m_BoneIndicies.end())
        return -1;

    return iter->second;
}

shared_ptr<CPrototype> CModel::Clone(void* pArg)
{
    auto    pInstance = shared_ptr<CModel>(new CModel(*this));

    if (FAILED(pInstance->Initialize(pArg)))
    {
        MSG_BOX("Failed to Cloned : CModel");
        pInstance.reset();
    }

    return pInstance;
}

shared_ptr<CModel> CModel::Create(const ComPtr<ID3D11Device>& pDevice, const ComPtr<ID3D11DeviceContext>& pContext, const vector<MESH_DATA>& MeshDatas, const vector<FBX_NODE_DATA>& NodeDatas, const map<string, string>& JointMap)
{
    auto pInstance = shared_ptr<CModel>(new CModel(pDevice, pContext));

    if (FAILED(pInstance->Initialize_Prototype(MeshDatas, NodeDatas, JointMap)))
    {
        MSG_BOX("Failed to Created : CModel");
        pInstance.reset();
    }

    return pInstance;
}
