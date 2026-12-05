#include "Uniforms.hlsli"
#include "Lighting.hlsli"
Texture2D<float4> basemap_texture : register(t0, FRAGMENT_TEXTURE_SPACE);
SamplerState basemap_sampler : register(s0, FRAGMENT_TEXTURE_SPACE);

cbuffer ObjectUniforms : register(OBJECT_SLOT, FRAGMENT_UNIFORM_SPACE)
{
    Object object;
}
cbuffer FrameUniforms : register(FRAME_SLOT, FRAGMENT_UNIFORM_SPACE)
{
    Frame frame;
}

cbuffer LightUniforms : register(LIGHT_SLOT, FRAGMENT_UNIFORM_SPACE)
{
    Lights lights;
}
cbuffer MateralUniforms : register(MATERIAL_SLOT, FRAGMENT_UNIFORM_SPACE)
{
    Material material;
}



struct Input
{
    float2 texcoord : TEXCOORD0;
    float4 position : SV_Position;
};
 
 
float4 main(Input input) : SV_Target0
{
    float3 color = basemap_texture.Sample(basemap_sampler, input.texcoord).rgb;
    
    //invert
    //color = float3(1, 1, 1) - color;
    
    float avg = (color.r + color.g + color.b) / 3;
    color = float3(avg, avg, avg);
    
    //tint
    color *= material.baseColor.rgb;
    
    //brightness
    color *= material.params[1];
    
    return float4(color, 1.0);
    
}