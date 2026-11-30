#ifndef Engine_Struct_h__
#define Engine_Struct_h__

namespace Engine
{
	/* 엔진 설정 */
	typedef struct tagEngineDesc
	{
		HINSTANCE		hInstance;
		HWND			hWnd;
		WINMODE			eWinMode;
		uint32_t		iWinSizeX;
		uint32_t		iWinSizeY;
		uint32_t		iNumLevels;
	}ENGINE_DESC;


	/* 정점/픽셀 셰이더에 적용할 상수 버퍼용 구조체 설정 */

	typedef struct tagVertexPositionTexcoord
	{
		float3_t			vPosition;
		float2_t			vTexcoord;

		static const uint32_t iNumElements = { 2 };

		static constexpr D3D11_INPUT_ELEMENT_DESC    Elements[2] =
		{
			{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		};

	}VTXPOSTEX;

	typedef struct tagVertexPositionNormalTexcoord
	{
		XMFLOAT3			vPosition;
		XMFLOAT3			vNormal;
		XMFLOAT2			vTexcoord;

		static const unsigned int			   iNumElements = { 3 };

		static constexpr D3D11_INPUT_ELEMENT_DESC        Elements[iNumElements] = {
			{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 24, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		};
	}VTXNORTEX;

	typedef struct tagVertexMesh
	{
		float3_t		vPosition;		// 위치
		float2_t		vTexCoord;		// UV
		float3_t		vNormal;		// 면이 바라보는 방향
		float3_t		vTangent;		// 노멀맵

		static const uint32_t iNumElements = { 4 };

		static constexpr D3D11_INPUT_ELEMENT_DESC    Elements[4] =
		{
			{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0,  0, D3D11_INPUT_PER_VERTEX_DATA, 0 },	// float3 12
			{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT,    0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },	// float2 8
			{ "NORMAL",   0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 20, D3D11_INPUT_PER_VERTEX_DATA, 0 },	// float3 12
			{ "TANGENT",  0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 32, D3D11_INPUT_PER_VERTEX_DATA, 0 },	// float3 12
		};
	}VTXMESH;
	
	typedef struct tagVertexAnimationMesh
	{
		float3_t		vPosition;			// 위치
		float2_t		vTexCoord;			// UV
		float3_t		vNormal;			// 표면이 바라보는 방향
		float3_t		vTangent;			// 노멀맵용
		uint32_t		iBlendIndices[8];	// 영향을 주는 뼈 번호 (최대 8개)
		f32_t			fBlendWeights[8];	// 각 뼈의 가중치 (합 = 1)

		static const uint32_t iNumElements = { 8 };

		static constexpr D3D11_INPUT_ELEMENT_DESC    Elements[8] =
		{
			{ "POSITION",     0, DXGI_FORMAT_R32G32B32_FLOAT,    0,  0, D3D11_INPUT_PER_VERTEX_DATA, 0 },	// float3 12
			{ "TEXCOORD",     0, DXGI_FORMAT_R32G32_FLOAT,       0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },	// float2 8
			{ "NORMAL",       0, DXGI_FORMAT_R32G32B32_FLOAT,    0, 20, D3D11_INPUT_PER_VERTEX_DATA, 0 },	// float3 12
			{ "TANGENT",      0, DXGI_FORMAT_R32G32B32_FLOAT,    0, 32, D3D11_INPUT_PER_VERTEX_DATA, 0 },	// float3 12
			{ "BLENDINDICES", 0, DXGI_FORMAT_R32G32B32A32_UINT,  0, 44, D3D11_INPUT_PER_VERTEX_DATA, 0 },	// 뼈 0~3
			{ "BLENDINDICES", 1, DXGI_FORMAT_R32G32B32A32_UINT,  0, 60, D3D11_INPUT_PER_VERTEX_DATA, 0 },	// 뼈 4~7
			{ "BLENDWEIGHT",  0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 76, D3D11_INPUT_PER_VERTEX_DATA, 0 },	// 가중치 0~3
			{ "BLENDWEIGHT",  1, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 92, D3D11_INPUT_PER_VERTEX_DATA, 0 },	// 가중치 4~7
		};
	}VTXANIMMESH;

	typedef struct tagPipelineDesc
	{
		float4x4_t	OrthoTransformMatrix[ETOUI(D3DTS::END)];			// 직교 뷰/투영 행렬
		float4x4_t	OrthoTransformMatrix_Inverse[ETOUI(D3DTS::END)];	// 직교 뷰/투영 역행렬
		float4x4_t	TransformMatrix[ETOUI(D3DTS::END)];					// 원근 뷰/투영 행렬
		float4x4_t	TransformMatrix_Inverse[ETOUI(D3DTS::END)];			// 원근 뷰/투영 역행렬
		float4_t	vCamPostion;										// 카메라 위치
	}PIPELINE_DESC;


	/* 조명 연산을 위한 상수 버퍼용 구조체 설정 */
	typedef struct tagLightDesc
	{
		float4_t	vDirection;
		float4_t	vPosition;
		float4_t	vRange;

		float4_t	vDiffuse;
		float4_t	vAmbient;
		float4_t	vSpecular;
	}LIGHT_DESC;



	/* 재질 텍스처 상수 버퍼용 구조체 */
	typedef struct tagMaterialDesc
	{
		float4_t	vDiffuseColor;		// 텍스처 색에 곱할 색
		float2_t	vUVTiling;			// 텍스처 반복 횟수
		uint32_t	iNumTextures;		// 사용하는 텍스처(레이어) 수
		f32_t		fPadding;			// 16바이트 맞춤
	}MATERIAL_DESC;



	/* FBX를 위한 구조체 */

	// 클러스터 데이터들
	typedef struct tagFbxPointWeight
	{
		int32_t iPointIndex;
		f64_t fWeight;
	} FBX_POINT_WEIGHT;



	typedef struct tagFbxClusterData
	{
		string	strBoneName;
		vector<FBX_POINT_WEIGHT> FbxPointWeights;

		uint64_t		iBoneID;
		f64_t			MeshBindMatrix[4][4]{}; // 바인드 메시
		f64_t			BoneBindMatrix[4][4]{}; // 바인드 뼈

		int32_t			iNodeIndex = -1;	// 노드 연결용 인덱스
		float4x4_t		OffsetMatrix{};		// (로딩 때 한 번 계산)
	} FBX_CLUSTER_DATA;



	typedef struct tagFbxSkinData
	{
		vector<FBX_CLUSTER_DATA> FbxClusters;
	} FBX_SKIN_DATA;


	// 컨트롤 포인트 하나에 영향을 주는 뼈 (최대 8개)
	typedef struct tagPointBones
	{
		uint32_t	iBoneIndices[8]{};	// 클러스터 번호
		f32_t		fWeights[8]{};		// 가중치 (0이면 빈 칸)
	}POINT_BONES;


	// 정점 + 인덱스 + 클러스터합친 Fbx데이터
	typedef struct tagMeshData
	{
		vector<VTXMESH>				Verticles;
		vector<uint32_t>			Indices;
		vector<FBX_SKIN_DATA>		FbxSkins;
		vector<float3_t>			Points;			// 컨트롤 포인트 원래 위치 (스키닝 계산용)
		vector<uint32_t>			PointIndices;	// 정점 i → 원래 컨트롤 포인트(위치) 번호
		vector<VTXANIMMESH>			AnimVerticles;	// 스킨이 있을 때만 채움 (GPU 스키닝용)
	}MESH_DATA;


	// 뼈대 가져오기용
	typedef struct tagFbxNodeData
	{
		uint64_t	iNodeID;
		string		strName;				// 현재 노드 이름
		int32_t		iParentIndex = -1;		// 부모 노드 번호(부모가 없으면 -1)
		bool_t		isBone = false;			// 노드에 뼈가 존재하는지
		f64_t		LocalMatrix[4][4]{};	// FBX 기본 자세 행렬
		f64_t		GlobalMatrix[4][4]{};	// FBX 파일 기준 월드 행렬(게임에 반영되는 월드 행렬이 아니라 FBX 파일 안의 월드 행렬임)
	}FBX_NODE_DATA;


	/* FBX 애니메이션을 위한 구조체 */

	// 뼈 하나의 시간별 로컬 행렬
	typedef struct tagFbxAnimChannel
	{
		string				strBoneName;	// 뼈 이름 (몸체 뼈와 이름으로 연결)
		vector<float4x4_t>	LocalMatrices;	// 프레임마다 로컬 행렬 (부모 기준 자세)
	}FBX_ANIM_CHANNEL;


	// 애니메이션 클립 하나
	typedef struct tagFbxAnimData
	{
		string						strName;			// 클립 이름
		f64_t						fDuration = 0.0;	// 길이(초)
		f64_t						fSampleRate = 0.0;	// 샘플링 간격(초당 몇 번 찍었는지)
		uint32_t					iFrameCount = 0;	// 찍은 프레임 수
		vector<FBX_ANIM_CHANNEL>	Channels;			// 뼈별 데이터
	}FBX_ANIM_DATA;

}


#endif // Engine_Struct_h__
