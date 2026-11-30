
sampler g_LinearSampler : register(s0);
sampler g_PointSampler : register(s1);


cbuffer LightBuffer : register(b0)
{
    float4 g_vLightDirection;
    float4 g_vLightPosition;
    float4 g_vLightRange;
           
    float4 g_vLightDiffuse;
    float4 g_vLightAmbient;
    float4 g_vLightSpecular;
};


cbuffer MaterialBuffer : register(b1)
{
    float4 g_vMtrlDiffuseColor;
    float2 g_vUVTiling;
    uint g_iNumTextures;
    float g_fMtrlPadding;
};