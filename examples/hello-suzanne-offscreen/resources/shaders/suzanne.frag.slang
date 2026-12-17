static const uint MAX_LIGHTS = 8;

static const float3 AMBIENT_COLOR = float3(1.0, 1.0, 1.0);
static const float AMBIENT_STRENGTH = 0.02;
static const float3 ALBEDO = float3(0.8, 0.6, 0.4);
static const float SPECULAR_STRENGTH = 0.3;
static const float SHININESS = 32.0;
static const float ATTENUATION_LINEAR = 0.0;
static const float ATTENUATION_QUADRATIC = 1.0;

struct VertexOutput {
    float4 position : SV_Position;
    [[vk::location(0)]] float3 worldPosition : POSITION;
    [[vk::location(1)]] float3 worldNormal : NORMAL;
    [[vk::location(2)]] float2 uv : TEXCOORD0;
};

struct PointLight {
    float3 position;
    float _pad;
    float3 color;
    float intensity;
};

struct LightData {
    uint lightCount;
    uint _pad0;
    uint _pad1;
    uint _pad2;
    PointLight lights[MAX_LIGHTS];
};

struct FrameData {
    float4x4 view;
    float4x4 projection;
    float4x4 viewProjection;
    float3 cameraPosition;
    uint time;
};

[[vk::binding(0,0)]] ConstantBuffer<FrameData> frameData;
[[vk::binding(1,0)]] StructuredBuffer<LightData> lightData;

float3 shadePointLight(PointLight light, float3 position, float3 N, float3 V)
{
    float3 toLight = light.position - position;
    float dist = max(length(toLight), 0.0001);
    float3 L = toLight / dist;

    float attenuation = 1.0 / (1.0 + ATTENUATION_LINEAR * dist + ATTENUATION_QUADRATIC * dist * dist);
    float3 radiance = light.color * light.intensity * attenuation;

    float NdotL = max(dot(N, L), 0.0);
    float3 diffuse = ALBEDO * NdotL;

    float3 specular = float3(0.0);
    if (NdotL > 0.0)
    {
        float3 H = normalize(L + V);
        specular = float3(SPECULAR_STRENGTH * pow(max(dot(N, H), 0.0), SHININESS));
    }

    return (diffuse + specular) * radiance;
}

[[shader("fragment")]]
float4 main(VertexOutput input) : SV_Target
{
    float3 N = normalize(input.worldNormal);
    float3 V = normalize(frameData.cameraPosition - input.worldPosition);

    float3 result = AMBIENT_COLOR * AMBIENT_STRENGTH * ALBEDO;

    uint count = min(lightData[0].lightCount, MAX_LIGHTS);
    for (uint i = 0; i < count; ++i)
    {
        result += shadePointLight(lightData[0].lights[i], input.worldPosition, N, V);
    }

    return float4(result, 1.0);
}
