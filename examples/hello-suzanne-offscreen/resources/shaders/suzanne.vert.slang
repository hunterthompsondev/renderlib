struct VertexInput {
    [[vk::location(0)]] float3 position : POSITION;
    [[vk::location(1)]] float3 normal : NORMAL;
    [[vk::location(2)]] float2 uv : TEXCOORD0;
};

struct VertexOutput {
    float4 position : SV_Position;
    [[vk::location(0)]] float3 worldPosition : POSITION;
    [[vk::location(1)]] float3 worldNormal : NORMAL;
    [[vk::location(2)]] float2 uv : TEXCOORD0;
};

struct FrameData {
    float4x4 view;
    float4x4 projection;
    float4x4 viewProjection;
    float3 cameraPosition;
    uint time;
};

[[vk::binding(0,0)]] ConstantBuffer<FrameData> frameData;


[[shader("vertex")]]
VertexOutput main(VertexInput input) {
    VertexOutput output;

    output.worldPosition = input.position;
    output.worldNormal = input.normal;
    output.uv = input.uv;

    output.position = mul(frameData.viewProjection, float4(output.worldPosition, 1.0));
    return output;
}
