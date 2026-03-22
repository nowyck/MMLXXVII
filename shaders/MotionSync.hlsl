cbuffer Params : register(b0)
{
    float scanPos;
    float thickness;
    float intensity;
    float padding;
};

Texture2D inputTexture : register(t0);
SamplerState linearSampler : register(s0);

struct VSInput
{
    float3 pos : POSITION;
    float2 uv  : TEXCOORD;
};

struct PSInput
{
    float4 pos : SV_POSITION;
    float2 uv  : TEXCOORD;
};

PSInput VSMain(VSInput input)
{
    PSInput output;
    output.pos = float4(input.pos, 1.0f);
    output.uv = input.uv;
    return output;
}

float4 PSMain(PSInput input) : SV_TARGET
{
    float4 color = inputTexture.Sample(linearSampler, input.uv);

    float dist = abs(input.uv.y - scanPos);
    if (dist < thickness)
    {
        float edge = smoothstep(thickness, 0.0f, dist);
        color.rgb = lerp(color.rgb, float3(0.0f, 0.0f, 0.0f), intensity * edge);
    }

    return color;
}
