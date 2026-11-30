#include "Verso.h"

#include "GameInstance.h"

CVerso::CVerso(const ComPtr<ID3D11Device>& pDevice, const ComPtr<ID3D11DeviceContext>& pContext)
    : CCharacter { pDevice, pContext}
{
}

HRESULT CVerso::Initialize_Prototype()
{
    uint64_t iStart = GetTickCount64();

#pragma region 몸체 등록

    const char* pFilePath = "./Bin/Resources/Models/Characters/Verso/Outfits/Default.fbx";

    if (FAILED(CGameInstance::Get().Add_Model(ETOUI(LEVEL::STATIC), TEXT("Prototype_Verso_Body_Default_Model"), pFilePath)))
    {
#ifdef _DEBUG
        MSG_BOX("베르소 기본 몸통 모델 등록에 실패했습니다.");
#endif
        return E_FAIL;
    }

    {
        char_t szLog[128]{};
        sprintf_s(szLog, "[Time] %s : %llu ms\n", pFilePath, GetTickCount64() - iStart);
        OutputDebugStringA(szLog);
    }

    pFilePath = "./Bin/Resources/Models/Characters/Verso/Outfits/BikiniB.fbx";

    if (FAILED(CGameInstance::Get().Add_Model(ETOUI(LEVEL::STATIC), TEXT("Prototype_Verso_Body_BikniB_Model"), pFilePath)))
    {
#ifdef _DEBUG
        MSG_BOX("베르소 비키니 몸통 모델 등록에 실패했습니다.");
#endif
        return E_FAIL;
    }

    {
        char_t szLog[128]{};
        sprintf_s(szLog, "[Time] %s : %llu ms\n", pFilePath, GetTickCount64() - iStart);
        OutputDebugStringA(szLog);
    }


#ifdef _DEBUG
    MSG_BOX("베르소 몸통 모델 등록에 성공했습니다.");
#endif

#pragma endregion

#pragma region 얼굴 등록

    pFilePath = "./Bin/Resources/Models/Characters/Verso/Faces/Default.fbx";

    if (FAILED(CGameInstance::Get().Add_Model(ETOUI(LEVEL::STATIC), TEXT("Prototype_Verso_Face_Model"), pFilePath)))
    {
#ifdef _DEBUG
        MSG_BOX("베르소 얼굴 모델 등록에 실패했습니다.");
#endif
        return E_FAIL;
    }

    {
        char_t szLog[128]{};
        sprintf_s(szLog, "[Time] %s : %llu ms\n", pFilePath, GetTickCount64() - iStart);
        OutputDebugStringA(szLog);
    }

#ifdef _DEBUG
    MSG_BOX("베르소 얼굴 모델 등록에 성공했습니다.");
#endif

#pragma endregion

#pragma region 애니메이션 등록

    pFilePath = "./Bin/Resources/Models/Characters/Verso/Animations/Verso_Idle_Base.fbx";

    if (FAILED(CGameInstance::Get().Add_Animation(ETOUI(LEVEL::STATIC), TEXT("Verso_Idle_Base"), pFilePath)))
    {
#ifdef _DEBUG
        MSG_BOX("베르소 Idle 애니메이션 등록에 실패했습니다.");
#endif
        return E_FAIL;
    }

    {
        char_t szLog[128]{};
        sprintf_s(szLog, "[Time] %s : %llu ms\n", pFilePath, GetTickCount64() - iStart);
        OutputDebugStringA(szLog);
    }

    pFilePath = "./Bin/Resources/Models/Characters/Verso/Animations/Verso_Skill_Decimate.fbx";

    if (FAILED(CGameInstance::Get().Add_Animation(ETOUI(LEVEL::STATIC), TEXT("Verso_Skill_Decimate"), pFilePath)))
    {
#ifdef _DEBUG
        MSG_BOX("베르소 Skill_Decimate 애니메이션 등록에 실패했습니다.");
#endif
        return E_FAIL;
    }

    {
        char_t szLog[128]{};
        sprintf_s(szLog, "[Time] %s : %llu ms\n", pFilePath, GetTickCount64() - iStart);
        OutputDebugStringA(szLog);
    }

#pragma endregion


    if (FAILED(__super::Initialize_Prototype()))
        return E_FAIL;

    return S_OK;
}

HRESULT CVerso::Initialize(void* pArg)
{
    if(FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(Ready_Components()))
        return E_FAIL;

    // 언리얼은 z축이 위, y축은 -y축이라서 정상적으로 맞추게 하기위한 작업(임시용)
    m_pTransformCom->Rotation(-90.f, 180.f, 0.f);

    return S_OK;
}

void CVerso::Priority_Update(const f32_t fTimeDelta)
{
    __super::Priority_Update(fTimeDelta);
}

void CVerso::Update(const f32_t fTimeDelta)
{
#pragma region 몸체 변경
    if (GetKeyState('1') & 0x8000)
        Change_Parts(m_pDefaultBodyModelCom);

    else if (GetKeyState('2') & 0x8000)
        Change_Parts(m_pBikiniBBodyModelCom);

#pragma endregion

#pragma region 애니메이션
    wstring_t strNextAnimTag = m_strAnimTag;

    if (GetKeyState(VK_F1) & 0x8000)
        strNextAnimTag = TEXT("Verso_Idle_Base");

    else if (GetKeyState(VK_F2) & 0x8000)
        strNextAnimTag = TEXT("Verso_Skill_Decimate");

    // 동작이 실제로 바뀔 때만 한 번 연결 (키를 누르고 있는 동안 매 프레임 다시 걸지 않도록)
    if (strNextAnimTag != m_strAnimTag)
    {
        if (SUCCEEDED(CGameInstance::Get().Set_Animation(ETOUI(LEVEL::STATIC), m_pAssembleModelCom, strNextAnimTag)))
            m_strAnimTag = strNextAnimTag;
    }

    CGameInstance::Get().Play_Animation(m_pAssembleModelCom, fTimeDelta);
#pragma endregion


    __super::Update(fTimeDelta);
}

void CVerso::Late_Update(const f32_t fTimeDelta)
{
    __super::Late_Update(fTimeDelta);

    CGameInstance::Get().Add_RenderGroup(RENDERGROUP::NONBLEND, 
                                        dynamic_pointer_cast<CGameObject>(shared_from_this()));
}

HRESULT CVerso::Render()
{
    if (FAILED(__super::Render()))
        return E_FAIL;
    
    if (FAILED(Bind_Shader_Resources()))
        return E_FAIL;

    if (FAILED(Render_Model(m_pCurBodyModelCom)))
        return E_FAIL;

    if (FAILED(Render_Model(m_pFaceModelCom)))
        return E_FAIL;

    if (FAILED(Release_Shader_Resources()))
        return E_FAIL;

    return S_OK;
}

HRESULT CVerso::Ready_Components()
{
    if (FAILED(__super::Add_Component(ETOUI(LEVEL::STATIC), TEXT("Prototype_Verso_Body_Default_Model"),
        TEXT("Com_Verso_Body_Default_Model"), m_pDefaultBodyModelCom)))
        return E_FAIL;

    if (FAILED(__super::Add_Component(ETOUI(LEVEL::STATIC), TEXT("Prototype_Verso_Body_BikniB_Model"),
        TEXT("Com_Verso_Body_BikiniB_Model"), m_pBikiniBBodyModelCom)))
        return E_FAIL;

    if (FAILED(__super::Add_Component(ETOUI(LEVEL::STATIC), TEXT("Prototype_Verso_Face_Model"),
        TEXT("Com_Verso_Face_Model"), m_pFaceModelCom)))
        return E_FAIL;

    if (FAILED(__super::Add_Component(ETOUI(LEVEL::STATIC), TEXT("Prototype_Component_VS_AnimMesh"),
        TEXT("Com_VS"), m_pShaderCom[ETOUI(SHADER::VERTEX)])))
        return E_FAIL;

    if (FAILED(__super::Add_Component(ETOUI(LEVEL::STATIC), TEXT("Prototype_Component_PS_Mesh"),
        TEXT("Com_PS"), m_pShaderCom[ETOUI(SHADER::PIXEL)])))
        return E_FAIL;


    // 첫 몸체 및 애니메이션 설정
    m_strAnimTag = TEXT("Verso_Idle_Base");

    if (FAILED(Change_Parts(m_pDefaultBodyModelCom)))
        return E_FAIL;

    return S_OK;
}

HRESULT CVerso::Change_Parts(const shared_ptr<CModel>& pBodyModel)
{
    if (nullptr == pBodyModel)
        return E_FAIL;

    // 파츠 이름과 이미 준비한 모델 사본을 연결한다.
    const map<wstring_t, shared_ptr<CModel>> PartModels
    {
        { TEXT("Body"), pBodyModel },
        { TEXT("Face"), m_pFaceModelCom }
    };

    // 몸체에서 기준 노드를 가져오되,
    // 출력할 몸체와 얼굴은 모두 파츠로 전달한다.
    // 생성과 조립 계산은 엔진에서 처리한다.
    if (FAILED(CGameInstance::Get().Assemble_Model(pBodyModel, PartModels, m_pAssembleModelCom)))
        return E_FAIL;

    // 새로 조립된 모델에 보관해 둔 애니메이션 연결
    if (FAILED(CGameInstance::Get().Set_Animation(ETOUI(LEVEL::STATIC), m_pAssembleModelCom, m_strAnimTag)))
        return E_FAIL;
    
    m_pCurBodyModelCom = pBodyModel;
    
    return S_OK;
}

HRESULT CVerso::Bind_Shader_Resources()
{
    for (auto& pShaderCom : m_pShaderCom)
        pShaderCom->Begin();

    if (FAILED(m_pTransformCom->Bind_VertexShader(0)))
        return E_FAIL;

    return S_OK;
}

HRESULT CVerso::Render_Model(const shared_ptr<CModel>& pModel)
{
    if (nullptr == pModel)
        return E_FAIL;

    for (uint32_t i = 0; i < pModel->Get_NumMeshes(); ++i)
    {
        if (FAILED(pModel->Bind_VertexShader(i, ETOUI(V_SLOT::BONE))))
            return E_FAIL;

        if (FAILED(pModel->Render(i)))
            return E_FAIL;
    }

    return S_OK;
}

HRESULT CVerso::Release_Shader_Resources()
{
    for (auto& pShaderCom : m_pShaderCom)
        pShaderCom->End();

    return S_OK;
}

shared_ptr<CVerso> CVerso::Create(const ComPtr<ID3D11Device>& pDevice, const ComPtr<ID3D11DeviceContext>& pContext)
{
    auto    pInstance = shared_ptr<CVerso>(new CVerso(pDevice, pContext));

    if (FAILED(pInstance->Initialize_Prototype()))
    {
        MSG_BOX("Failed to Created : CVerso");
        pInstance.reset();
    }

    return pInstance;
}

shared_ptr<CPrototype> CVerso::Clone(void* pArg)
{
    auto    pInstance = shared_ptr<CVerso>(new CVerso(*this));

    if (FAILED(pInstance->Initialize(pArg)))
    {
        MSG_BOX("Failed to Cloned : CVerso");
        pInstance.reset();
    }

    return pInstance;
}
