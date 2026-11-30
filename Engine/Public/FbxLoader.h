#pragma once

#include "Engine_Defines.h"

NS_BEGIN(Engine)

// 클라이언트에서도 사용해야하니까 ENGINE_DLL 붙임
class CFbxLoader final
{
private:
	CFbxLoader();
	// 복사 생성, = 오버로딩 사용 금지. 객체 중복 생성 방지용.
	CFbxLoader(const CFbxLoader&) = delete;
	CFbxLoader& operator=(const CFbxLoader&) = delete;

public:
	~CFbxLoader();

public:
	HRESULT Initialize();

public:
	HRESULT Load_Model(const char* pFilePath);
	HRESULT Load_Animation(const char* pFilePath);

	const vector<MESH_DATA>&		Get_MeshDatas() const { return m_MeshDatas; }
	const vector<FBX_NODE_DATA>&	Get_NodeDatas() const { return m_NodeDatas; }
	const vector<FBX_ANIM_DATA>&	Get_AnimDatas() const { return m_AnimDatas; }

private:
	FbxManager*				m_pManager = { nullptr };
	vector<MESH_DATA>		m_MeshDatas;
	vector<FBX_NODE_DATA>	m_NodeDatas;
	vector<FBX_ANIM_DATA>	m_AnimDatas;

private:
	HRESULT	Read_BoneNodes(FbxScene* pScene);
	HRESULT	Read_MeshVertexIndex(FbxMesh* pMesh, MESH_DATA& MeshData);
	void	Read_MeshCluster(FbxMesh* pMesh, MESH_DATA& MeshData);
	void	Build_AnimVertices(MESH_DATA& MeshData);
	bool_t	Is_SameVertex(const VTXMESH& Src, const VTXMESH& Dst) const;
	void	Add_PointBone(POINT_BONES& Bone, uint32_t iIndex, f32_t fWeight);


public:
	static unique_ptr<CFbxLoader> Create();
};

NS_END