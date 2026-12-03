#include "uniforms.hlsli"

cbuffer FrameUniforms : register(FRAME_SLOT, VERTEX_UNIFORM_SPACE)
{
    Frame frame;
};

struct Input
{
    float3 position : TEXCOORD0;
    float2 texcoord : TEXCOORD1;
};

struct Output
{
    float2 texcoord : TEXCOORD0;
    float4 position : SV_Position;
};

Output main(Input input)
{
    Output output;
    
    output.texcoord = input.texcoord;
    output.position = float4(input.position.xy, 0, 1);
   
    return output;
}