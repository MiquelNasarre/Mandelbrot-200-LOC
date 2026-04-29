#define N 20

cbuffer cBuff : register(b0)
{
    float4 colors[N];
};

struct VSOut
{
    float4 complex : TEXCOORD0;
    float4 SCpos : SV_Position;
};

float4 main(VSOut vso) : SV_TARGET
{
    const float divergence = 100;
    const int maxValue = 1000;
    
    const float2 c = vso.complex.xy;
    
    float2 z = float2(0.f, 0.f);
    int i;
    float abs;
    
    for (i = 0; i < maxValue; i++)
    {
        z = float2(z.x * z.x - z.y * z.y, 2 * z.x * z.y) + c;
        
        abs = dot(z, z);
        if (abs > divergence)
            break;
    }
    
    if (i == maxValue)
        return colors[0];
    
    if (i > colors[1].w)
        return colors[1];
    
    for (int j = 2; j < N; j++)
        if (i > colors[j].w)
        {
            float ip = i - sqrt((abs - divergence) / (divergence * (divergence - 1)));
            return colors[j] * (colors[j - 1].w - ip) / (colors[j - 1].w - colors[j].w) + colors[j - 1] * (ip - colors[j].w) / (colors[j - 1].w - colors[j].w);
        }

    return colors[N - 1];
}