
#include "../../../../EngineSDK/hlsl/Engine_PixelShader_Defines.hlsli"

texture2D g_DiffuseTexture[4] : register(t0); // t0~t3 : 레이어 텍스처 4장
texture2D g_MaskTexture : register(t4); // t4    : Splat_Mask

struct Pixel_In
{
    float4 vPosition : SV_POSITION;
    float3 vNormal : NORMAL;
    float2 vTexcoord : TEXCOORD0;
};

struct Pixel_Out
{
    float4 vColor : SV_TARGET0;
};

Pixel_Out main_terrain(Pixel_In In)
{
    Pixel_Out Out;

    // 1) 마스크는 지형 전체 기준 UV(0~1) 그대로 사용
    vector vMask = g_MaskTexture.Sample(g_LinearSampler, In.vTexcoord);

    // 2) 레이어 텍스처는 반복
    float2 vTileUV = In.vTexcoord * g_vUVTiling;

    vector vLayer0 = g_DiffuseTexture[0].Sample(g_LinearSampler, vTileUV);
    vector vLayer1 = g_DiffuseTexture[1].Sample(g_LinearSampler, vTileUV);
    vector vLayer2 = g_DiffuseTexture[2].Sample(g_LinearSampler, vTileUV);
    vector vLayer3 = g_DiffuseTexture[3].Sample(g_LinearSampler, vTileUV);

    // 3) 가중치 합으로 섞기 (합이 0이면 나눗셈 방지)
    vMask *= float4(g_iNumTextures > 0, g_iNumTextures > 1, g_iNumTextures > 2, g_iNumTextures > 3);
    
    float fSum = max(vMask.r + vMask.g + vMask.b + vMask.a, 0.0001f);
    vMask.r += saturate(1.f - fSum);
    vector vMtrlDiffuse = (vLayer0 * vMask.r + vLayer1 * vMask.g + vLayer2 * vMask.b + vLayer3 * vMask.a) / fSum;

    Out.vColor = g_vLightDiffuse * vector(vMtrlDiffuse.rgb, 1.f) * g_vMtrlDiffuseColor;

    return Out;
}