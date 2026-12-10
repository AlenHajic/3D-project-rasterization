#include <array>
#include <d3d11.h>
#include <string>

#include "VertexBufferD3D11.h"
#include "IndexBufferD3D11.h"

#include "ShaderResourceTextureD3D11.h"
#include "SamplerD3D11.h"

#include "ShaderD3D11.h"

#include "InputLayoutD3D11.h"

using namespace std;

struct SimpleVertex
{
	float pos[3];
	float nrml[3];
	float uv[2];

	SimpleVertex(const std::array<float, 3>& position, const std::array<float, 3>& normal, const std::array<float, 2>& uv_coords)
	{
		for (int i = 0; i < 3; ++i)
		{
			pos[i] = position[i];
			nrml[i] = normal[i];
		}

		uv[0] = uv_coords[0];
		uv[1] = uv_coords[1];
	}
};

bool CreateIndexBuffer(ID3D11Device* device, IndexBufferD3D11& indexBuffe);
bool SetupPipeline(ID3D11Device * device, VertexBufferD3D11& vertexBuffer, IndexBufferD3D11& indexBuffer, ShaderD3D11& vShader, ShaderD3D11& pShader, InputLayoutD3D11& inputLayout, 
	               ShaderResourceTextureD3D11& texture, SamplerD3D11& sampler);
bool LoadTexture(ID3D11Device* device, ShaderResourceTextureD3D11& texture, const char* filename);
bool CreateSamplerState(ID3D11Device* device, SamplerD3D11& sampler);

