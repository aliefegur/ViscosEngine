struct VSInput
{
    float3 Position : Position;
};

struct VSOutput
{
    float4 Position : SV_Position;
};

VSOutput main(VSInput input)
{
    VSOutput output;
    output.Position = float4(input.Position, 1.0f);
    return output;
}
