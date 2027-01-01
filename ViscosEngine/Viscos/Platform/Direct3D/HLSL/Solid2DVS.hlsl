struct VSInput
{
    float3 Position : Position;
};

struct VSOutput
{
    float4 Position : SV_Position;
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
    return output;
}
