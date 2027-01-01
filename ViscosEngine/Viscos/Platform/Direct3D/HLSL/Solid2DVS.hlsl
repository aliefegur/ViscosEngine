struct VSInput
{
    float3 Position : Position;
    float2 TexCoords : TEXCOORD0;
};

struct VSOutput
{
    float4 Position : SV_Position;
    float2 TexCoords : TEXCOORD0;
};

cbuffer TransformBuffer : register(b0)
{
    float4x4 ModelTransform;
};

cbuffer CameraBuffer : register(b1)
{
    float4x4 ViewProjection;
}

VSOutput main(VSInput input)
{
    VSOutput output;
    output.Position = mul(ViewProjection, mul(ModelTransform, float4(input.Position, 1.0f)));
    output.TexCoords = input.TexCoords;
    return output;
}
