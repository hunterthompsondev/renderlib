struct FSInput
{
    [[vk::location(0)]] float3 color : COLOR;
};

[shader("fragment")]
float4 main(FSInput input) : SV_Target
{
    return float4(input.color, 1.0);
}
