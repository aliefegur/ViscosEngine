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
    float4x4 Transform;
};

VSOutput main(VSInput input)
{
    VSOutput output;
    output.Position = mul(Transform, float4(input.Position, 1.0f));
    return output;
}
