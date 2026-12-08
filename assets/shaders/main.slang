struct VertexInput {
    float3 position : POSITION;
    float2 tex_coord : TEXCOORD;
};

struct VertexOutput {
    float4 position : SV_Position;
    float2 tex_coord : TEXCOORD0;
};

struct Constants
{
    float4 color;
};

Texture2D albedo: register(t0);
SamplerState linear_sampler : register(s1);
ConstantBuffer<Constants> constants : register(b2);

[shader("vertex")]
VertexOutput vertexMain(VertexInput input) {
    VertexOutput output;
    output.position = float4(input.position, 1.0);
    output.tex_coord = input.tex_coord;
    return output;
}

[shader("fragment")]
float4 fragmentMain(VertexOutput input) : SV_Target {
    return albedo.Sample(linear_sampler, input.tex_coord) * constants.color;
}
