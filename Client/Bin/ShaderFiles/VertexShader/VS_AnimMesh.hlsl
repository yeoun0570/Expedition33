#include "../../../../EngineSDK/hlsl/Engine_VertexShader_Defines.hlsli"

struct Vertex_In
{
    float3 vPosition : POSITION;
    float2 vTexcoord : TEXCOORD0;
    float3 vNormal : NORMAL;
    float3 vTangent : TANGENT;
    uint4 vBlendIndex0 : BLENDINDICES0; // 뼈 번호 0~3
    uint4 vBlendIndex1 : BLENDINDICES1; // 뼈 번호 4~7
    float4 vBlendWeight0 : BLENDWEIGHT0; // 가중치 0~3
    float4 vBlendWeight1 : BLENDWEIGHT1; // 가중치 4~7
};

struct Vertex_Out
{
    float4 vPosition : SV_Position;
    float2 vTexcoord : TEXCOORD0;
    float3 vNormal : NORMAL;
};

Vertex_Out main(Vertex_In In)
{
    Vertex_Out Out;

    // 1. 이 정점의 스킨 행렬 = 뼈 행렬들을 가중치만큼 섞은 것 (가중치 합 = 1)
    matrix matBone =
          g_BoneMatrices[In.vBlendIndex0.x] * In.vBlendWeight0.x
        + g_BoneMatrices[In.vBlendIndex0.y] * In.vBlendWeight0.y
        + g_BoneMatrices[In.vBlendIndex0.z] * In.vBlendWeight0.z
        + g_BoneMatrices[In.vBlendIndex0.w] * In.vBlendWeight0.w
        + g_BoneMatrices[In.vBlendIndex1.x] * In.vBlendWeight1.x
        + g_BoneMatrices[In.vBlendIndex1.y] * In.vBlendWeight1.y
        + g_BoneMatrices[In.vBlendIndex1.z] * In.vBlendWeight1.z
        + g_BoneMatrices[In.vBlendIndex1.w] * In.vBlendWeight1.w;

    // 2. 기본 자세 정점 → 지금 뼈 자세로 이동 (노멀은 방향이라 w = 0)
    float4 vSkinnedPos = mul(float4(In.vPosition, 1.f), matBone);
    float3 vSkinnedNormal = mul(float4(In.vNormal, 0.f), matBone).xyz;

    // 3. 이후는 VS_Mesh와 같다: 월드 → 뷰 → 투영
    matrix matWV = mul(g_WorldMatrix, g_ViewMatrix);
    matrix matWVP = mul(matWV, g_ProjMatrix);

    Out.vPosition = mul(vSkinnedPos, matWVP);
    Out.vTexcoord = In.vTexcoord;
    Out.vNormal = mul(float4(vSkinnedNormal, 0.f), g_WorldMatrix).xyz;

    return Out;
}