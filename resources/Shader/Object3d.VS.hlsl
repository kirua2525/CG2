#include "Object3d.hlsli"

//struct TransformationMatrix
//{
	
  //float32_t4x4 WVP;
  //float32_t4x4 World;
	
//};

struct ParticleForGPU
{
    
    float32_t4x4 WVP;
    float32_t4x4 world;
    float32_t4 color;
    
};

//ConstantBuffer<TransformationMatrix> gTransformationMatrix : register(b0);
//StructuredBuffer<TransformationMatrix> gTransformationMatrix : register(t0);
StructuredBuffer<ParticleForGPU> gParticle : register(t0);

struct VertexShaderInput
{
    float32_t4 position : POSITION0;
    float32_t2 texcoord : TEXCOORD0; 
   //float32_t3 normal : NORMAL0;
    
};

struct VertexShaderOutput
{
    
    float32_t4 position : SV_Position;
    float32_t4 texcoord : TEXCOORD01;
    float32_t4 color : COLOR0;
    
};

VertexShaderOutput main(VertexShaderInput input, uint instanceId : SV_InstanceID)
{
	
    VertexShaderOutput output;
	
    output.position = mul(input.position, gParticle[instanceId].WVP);
    output.texcoord = input.texcoord;
   // output.normal = normalize(mul(input.normal, (float32_t3x3)gTransformationMatrix[instanceId].World));
    output.color = gParticle[instanceId].color;

    
    return output;
	
}