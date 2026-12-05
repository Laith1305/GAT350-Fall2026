#include "uniforms.hlsli"
cbuffer FrameUniforms : register(FRAME_SLOT, VERTEX_UNIFORM_SPACE)
{
    Frame frame;
};
struct Input
{
    float4 position : TEXCOORD0;
    float2 texcoord : TEXCOORD1;
};
struct Output
{
    float2 TexCoord : TEXCOORD0;
    float4 Position : SV_Position;
};
Output main(Input input)
{
    Output output;
    output.TexCoord = input.texcoord;
    output.Position = float4(input.position.xy, 0, 1);
    return output;
}