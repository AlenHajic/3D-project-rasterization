#include <fstream>
#include <string>
#include <iostream>

#include "PipelineHelper.h"
#include "WindowHelper.h"
#include "VertexBufferD3D11.h"

using namespace std;

//Load shaders? Check a little more
bool LoadShaders(ID3D11Device* device, ShaderD3D11& vShader, ShaderD3D11& pShader)
{
	vShader.Initialize(device, ShaderType::VERTEX_SHADER, "VertexShader.cso");
	pShader.Initialize(device, ShaderType::PIXEL_SHADER, "PixelShader.cso");

	return true;
}

//Load textures
bool LoadTexture(ID3D11Device* device, ShaderResourceTextureD3D11& texture, const char* filename)
{
	texture.Initialize(device, filename);

	return true;
}

//Create our samplerstate
bool CreateSamplerState(ID3D11Device* device, SamplerD3D11& sampler)
{
	sampler.Initialize(device, D3D11_TEXTURE_ADDRESS_WRAP);

	return true;
}

//Create inputlayout
bool CreateInputLayout(ID3D11Device* device, InputLayoutD3D11& inputLayout, const ShaderD3D11& vShader)
{
	inputLayout.AddInputElement("SV_POSITION", DXGI_FORMAT_R32G32B32_FLOAT);
	inputLayout.AddInputElement("NORMAL", DXGI_FORMAT_R32G32B32_FLOAT);
	inputLayout.AddInputElement("UV", DXGI_FORMAT_R32G32_FLOAT);

	inputLayout.FinalizeInputLayout(device, vShader.GetShaderByteData(), vShader.GetShaderByteSize());

	return true;
}

//Create vertex buffer
bool CreateVertexBuffer(ID3D11Device* device, VertexBufferD3D11& vertexBuffer)
{
	//Clockwise by default in D3D11
	SimpleVertex quad[] =
	{
		{ {-0.5, 0.5f, 0.0f}, {0, 0, -1}, {0, 0}},
		{ {0.5, 0.5f, 0.0f}, {0, 0, -1}, {1, 0}},
		{ {-0.5, -0.5f, 0.0f}, {0, 0, -1}, {0, 1}},
		{ {0.5, -0.5f, 0.0f}, {0, 0, -1}, {1, 1}},
	};

	vertexBuffer.Initialize(device, sizeof(SimpleVertex), 4, quad);

	return true;
}

bool CreateIndexBuffer(ID3D11Device* device, IndexBufferD3D11& indexBuffer)
{
	uint32_t indices[] =
	{
		0, 1, 2,
		2, 1, 3
	};

	indexBuffer.Initialize(device, sizeof(indices) / sizeof(uint32_t), indices);

	return true;
}

//Setup for everything
bool SetupPipeline(ID3D11Device* device, VertexBufferD3D11& vertexBuffer, IndexBufferD3D11& indexBuffer,  ShaderD3D11& vShader, ShaderD3D11& pShader, InputLayoutD3D11& inputLayout,
		ShaderResourceTextureD3D11& texture, SamplerD3D11& sampler)
{
	std::string vShaderByteCode;
	//Load Shader
	if (!LoadShaders(device, vShader, pShader))
	{
		std::cerr << "Error loading shaders!" << std::endl;
		return false;
	}

	//Load/Create texture
	if (!LoadTexture(device, texture, "HEHE.png"))
	{
		std::cerr << "Error loading shaders!" << std::endl;
		return false;
	}

	//Create our samplerstate
	if (!CreateSamplerState(device, sampler))
	{
		std::cerr << "Error creating samplerstate!" << endl;
		return false;
	}

	//Create input layout
	if (!CreateInputLayout(device, inputLayout, vShader))
	{
		std::cerr << "Error creating input layout!" << std::endl;
		return false;
	}

	//Create vertex buffer
	if (!CreateVertexBuffer(device, vertexBuffer))
	{
		std::cerr << "Error creating vertex buffer!" << std::endl;
		return false;
	}

	if (!CreateIndexBuffer(device, indexBuffer))
	{
		std::cerr << "Error creating index buffer!" << std::endl;
		return false;
	}

	return true;
}




