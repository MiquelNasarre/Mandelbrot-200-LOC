
// Default Constant buffer bound to slot 0 by every Graphics instance.
cbuffer Perspective : register(b0)
{
    float4 observer;    // Quaternion defining observer
    float4 center;      // Center of the scene
    float4 scaling;     // Scaling data (scale / WindowDim, scale, 0)
};

struct VSOut
{
    float4 complex : TEXCOORD0;
    float4 SCpos : SV_Position;
};

VSOut main(float4 pos : Position)
{
    VSOut vso;
    
    vso.SCpos = pos;
    vso.complex = float4(pos.x / scaling.x + center.x, pos.y / scaling.y + center.y, 0.f, 0.f);

    return vso;
}