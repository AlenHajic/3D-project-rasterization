#include "ShaderD3D11.h"
#include <d3dcompiler.h>
#include <cstring>

#pragma comment(lib, "d3dcompiler.lib")

ShaderD3D11::~ShaderD3D11()
{
	switch (type)
	{
		case ShaderType::VERTEX_SHADER:
			if (shader.vertex)
			{
				shader.vertex->Release();
				shader.vertex = nullptr;
			}
			break;

		case ShaderType::HULL_SHADER:
			if (shader.hull)
			{
				shader.hull->Release();
				shader.hull = nullptr;
			}
			break;

		case ShaderType::DOMAIN_SHADER:
			if (shader.domain)
			{
				shader.domain->Release();
				shader.domain = nullptr;
			}
			break;

		case ShaderType::GEOMETRY_SHADER:
			if (shader.geometry)
			{
				shader.geometry->Release();
				shader.geometry = nullptr;
			}
			break;

		case ShaderType::PIXEL_SHADER:
			if (shader.pixel)
			{
				shader.pixel->Release();
				shader.pixel = nullptr;
			}
			break;

		case ShaderType::COMPUTE_SHADER:
			if (shader.compute)
			{
				shader.compute->Release();
				shader.compute = nullptr;
			}
			break;

			if (shaderBlob)
			{
				this->shaderBlob->Release();
				this->shaderBlob = nullptr;
			}
			
	}
}

ShaderD3D11::ShaderD3D11(ID3D11Device* device, ShaderType shaderType, const void* dataPtr, size_t dataSize)
{
	Initialize(device, shaderType, dataPtr, dataSize);
}

ShaderD3D11::ShaderD3D11(ID3D11Device* device, ShaderType shaderType, const char* csoPath)
{
	Initialize(device, shaderType, csoPath);
}

void ShaderD3D11::Initialize(ID3D11Device* device, ShaderType shaderType, const void* dataPtr, size_t dataSize)
{
	if (!device || !dataPtr || dataSize == 0)
	{
		throw std::invalid_argument("Invalid parameters");
	}

	//No double init
	if (this->shaderBlob != nullptr)
	{
		throw std::runtime_error("Shader already initialized");
	}

	ID3D10Blob* newBlob = nullptr;

	HRESULT hr = D3DCreateBlob(dataSize, &newBlob);

	if (FAILED(hr))
	{
		throw std::runtime_error("Failed to create shader blob");
	}

	memcpy(newBlob->GetBufferPointer(), dataPtr, dataSize); //copy from dataPtr to newBlob

	switch (shaderType)
	{
		case ShaderType::VERTEX_SHADER:
		{
			hr = device->CreateVertexShader(newBlob->GetBufferPointer(), newBlob->GetBufferSize(), nullptr, &shader.vertex);

			if (FAILED(hr))
			{
				if (shader.vertex)
				{
					shader.vertex->Release();
					shader.vertex = nullptr;
				}

				newBlob->Release();
		
				throw std::runtime_error("Failed to create vertex shader");
			}

			break;
		}

		case ShaderType::HULL_SHADER:
		{
			ID3D11HullShader* hullShader = nullptr;

			hr = device->CreateHullShader(newBlob->GetBufferPointer(), newBlob->GetBufferSize(), nullptr, &hullShader);

			if (FAILED(hr))
			{
				if (hullShader)
				{
					hullShader->Release();
				}
				newBlob->Release();
				throw std::runtime_error("Failed to create hull shader");
			}

			shader.hull = hullShader;
			break;
		}

		case ShaderType::DOMAIN_SHADER:
		{
			ID3D11DomainShader* domainShader = nullptr;

			hr = device->CreateDomainShader(newBlob->GetBufferPointer(), newBlob->GetBufferSize(), nullptr, &domainShader);

			if (FAILED(hr))
			{
				if (domainShader)
				{
					domainShader->Release();
				}
				newBlob->Release();
				throw std::runtime_error("Failed to create domain shader");
			}

			shader.domain = domainShader;
			break;
		}

		case ShaderType::GEOMETRY_SHADER:
		{
			ID3D11GeometryShader* geometryShader = nullptr;

			hr = device->CreateGeometryShader(newBlob->GetBufferPointer(), newBlob->GetBufferSize(), nullptr, &geometryShader);

			if (FAILED(hr))
			{
				if (geometryShader)
				{
					geometryShader->Release();
				}
				newBlob->Release();
				throw std::runtime_error("Failed to create geometry shader");
			}

			shader.geometry = geometryShader;
			break;
		}

		case ShaderType::PIXEL_SHADER:
		{
			ID3D11PixelShader* pixelShader = nullptr;

			hr = device->CreatePixelShader(newBlob->GetBufferPointer(), newBlob->GetBufferSize(), nullptr, &pixelShader);

			if (FAILED(hr))
			{
				if (pixelShader)
				{
					pixelShader->Release();
				}
				newBlob->Release();
				throw std::runtime_error("Failed to create pixel shader");
			}

			shader.pixel = pixelShader;
			break;
		}

		case ShaderType::COMPUTE_SHADER:
		{
			ID3D11ComputeShader* computeShader = nullptr;

			hr = device->CreateComputeShader(newBlob->GetBufferPointer(), newBlob->GetBufferSize(), nullptr, &computeShader);

			if (FAILED(hr))
			{
				if (computeShader)
				{
					computeShader->Release();
				}
				newBlob->Release();
				throw std::runtime_error("Failed to create compute shader");
			}

			shader.compute = computeShader;
			break;
		}
		default:
		{
			newBlob->Release();
			throw std::invalid_argument("Invalid shader type");
		}
	}

	this->type = shaderType;
	this->shaderBlob = newBlob;
}

void ShaderD3D11::Initialize(ID3D11Device* device, ShaderType shaderType, const char* csoPath)
{
	if (!device || !csoPath)
	{
		throw std::invalid_argument("Invalid parameters");
	}

	if (this->shaderBlob != nullptr)
	{
		throw std::invalid_argument("Invalid shader type");
	}


	std::string path(csoPath); //Get the whole string not just first char
	std::wstring widePath(path.begin(), path.end()); //convert to wide string 
	ID3D10Blob* newBlob = nullptr;

	HRESULT hr = D3DReadFileToBlob(widePath.c_str(), &newBlob);

	if (FAILED(hr))
	{
		throw std::runtime_error("Failed to read shader file");
	}

	try
	{
		Initialize(device, shaderType, newBlob->GetBufferPointer(), newBlob->GetBufferSize());
	}
	catch (...)
	{
		newBlob->Release();
		throw;
	}

	newBlob->Release();

}

const void* ShaderD3D11::GetShaderByteData() const
{
	if (!this->shaderBlob)
	{
		throw std::runtime_error("Shader blob is not initialized");
	}

	return this->shaderBlob->GetBufferPointer();
}

size_t ShaderD3D11::GetShaderByteSize() const
{
	if (!this->shaderBlob)
	{
		return 0;
	}

	return this->shaderBlob->GetBufferSize();
}

void ShaderD3D11::BindShader(ID3D11DeviceContext* context) const
{
	if (!context)
	{
		throw std::invalid_argument("Invalid device context");
	}

	if (!shaderBlob)
	{
		throw std::runtime_error("Shader blob is not initialized");
	}

	switch(type)
	{
		case ShaderType::VERTEX_SHADER:
		{
			context->VSSetShader(shader.vertex, nullptr, 0);
			break;
		}

		case ShaderType::HULL_SHADER:
		{
			context->HSSetShader(shader.hull, nullptr, 0);
			break;
		}

		case ShaderType::DOMAIN_SHADER:
		{
			context->DSSetShader(shader.domain, nullptr, 0);
			break;
		}

		case ShaderType::GEOMETRY_SHADER:
		{
			context->GSSetShader(shader.geometry, nullptr, 0);
			break;
		}

		case ShaderType::PIXEL_SHADER:
		{
			context->PSSetShader(shader.pixel, nullptr, 0);
			break;
		}

		case ShaderType::COMPUTE_SHADER:
		{
			context->CSSetShader(shader.compute, nullptr, 0);
			break;
		}

		default:
		{
			throw std::invalid_argument("Invalid shader type");
		}
	}
}
