#include "lighting.hlsli"
#include "uniforms.hlsli"
cbuffer ObjectUniforms : register(OBJECT_SLOT, VERTEX_UNIFORM_SPACE)
{
    Object object;
}

cbuffer FrameUniforms : register(FRAME_SLOT, VERTEX_UNIFORM_SPACE)
{
    Frame frame;
}

cbuffer MaterialUniforms : register(MATERIAL_SLOT, VERTEX_UNIFORM_SPACE)
{
    Material material;
}

struct Input
{
    float3 position : TEXCOORD0;
    float2 texcoord : TEXCOORD1;
    float3 normal : TEXCOORD2;
};

struct Output
{
    float4 position : SV_Position;
    float3 texcoord : TEXCOORD0;
};

Output main(Input input)
{
    Output output;
    
    float3 worldPosition = mul(object.model, float4(input.position, 1.0f)).xyz;
    output.position = mul(frame.viewProjection, float4(worldPosition, 1.0f));
    float3 worldNormal = normalize(mul((float3x3) object.normalMatrix, input.normal));
    
    float3 viewDirection = normalize(worldPosition - frame.cameraPosition);
    output.texcoord = refract(viewDirection, worldNormal, 1.0 / material.params[0]);
    
    return output;
}