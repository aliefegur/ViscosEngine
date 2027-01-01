Texture2D<float4> Texture : register(t0);
SamplerState Sampler : register(s0);

struct PSInput
{
    float4 Position : SV_Position;
    float2 TexCoords : TEXCOORD0;
};

float4 main(PSInput input) : SV_Target
{
    return Texture.Sample(Sampler, input.TexCoords);
}
