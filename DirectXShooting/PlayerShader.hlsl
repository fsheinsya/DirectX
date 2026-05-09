//c++の構造体と連携をしてvertex構造体と連携する
struct VSInput
{
    float3 position : POSITION;
};

//頂点シェーダーからピクセルシェーダーへ
struct VSOutput
{
    float4 position : SV_POSITION;
};

//頂点シェーダー
VSOutput VSMain(VSInput input)
{
    VSOutput output;
    
    output.position = float4(input.position, 1.0f);
    
    return output;
}

float4 PSMain(VSOutput input) : SV_Target
{
    return float4(0.0f, 0.3f, 1.0f, 1.0f);
}