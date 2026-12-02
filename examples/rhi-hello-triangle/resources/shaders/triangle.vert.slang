static const float2 kPositions[3] = {
    float2( 0.0, -0.5),   // top
    float2(-0.5,  0.5),   // bottom left
    float2( 0.5,  0.5),   // bottom right
};

static const float3 kColors[3] = {
    float3(1.0, 0.0, 0.0),
    float3(0.0, 1.0, 0.0),
    float3(0.0, 0.0, 1.0),
};

struct VSOutput
{
    float4 position : SV_Position;
    [[vk::location(0)]] float3 color : COLOR;
};

[shader("vertex")]
VSOutput main(uint vertexID : SV_VertexID)
{
    VSOutput output;
    output.position = float4(kPositions[vertexID], 0.0, 1.0);
    output.color    = kColors[vertexID];
    return output;
}
