#include "Particle.hlsli"

struct TransformationMatrix
{
	
    float32_t4x4 WVP;
    float32_t4x4 World;
	
};

struct ParticleForGPU
{
    
    float32_t4x4 WVP;
    float32_t4x4 world;
    float32_t4xx4 color;
    
};

TransformationMatrix gTransformationMatrices[10];

//StructuredBuffer<TransformationMatrix> gTransformationMatrices : register(t0);
StructuredBuffer<ParticleForGPU> gParticle : register(t0);

struct VertexShaderInput
{
    float32_t4 position : POSITION0;
    float32_t2 texcoord : TEXCOORD0; 
    float32_t3 normal : NORMAL0;

};

struct VertexSaderOutput
{
    
    float32_t4 position : SV_Position;
    float32_t4 texcoord : TEXCOORD0;
    float32_t4 color : COLORO;
    
};

VertexShaderOutput main(VertexShaderInput input, uint32_t instanceId : SV_InstanceID)
{
	
    VertexShaderOutput output;
	
    output.position = mul(input.position, gTransformationMatrices[instanceID].WVP);
    output.texcoord = input.texcoord;
    output.normal = normalize(mul(input.normal, (float32_t3x3) gTransformationMatrices[instanceID].World));    
 
    output.color = gParticle[instanceId].color;
    
    output.color = gMaterial.color * textureColor * input.color;
    
    return output;
	
}