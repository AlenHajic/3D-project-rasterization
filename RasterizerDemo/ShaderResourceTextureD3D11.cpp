#include "ShaderResourceTextureD3D11.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#undef STB_IMAGE_IMPLEMENTATION


ShaderResourceTextureD3D11::ShaderResourceTextureD3D11(ID3D11Device* device, UINT width, UINT height, void* textureData)
{
	Initialize(device, width, height, textureData);
}

ShaderResourceTextureD3D11::ShaderResourceTextureD3D11(ID3D11Device* device, const char* pathToTextureFile)
{
	Initialize(device, pathToTextureFile);
}

ShaderResourceTextureD3D11::~ShaderResourceTextureD3D11()
{
	if (srv)
	{
		srv->Release();
		srv = nullptr;
	}

	if (texture)
	{
		texture->Release();
		texture = nullptr;
	}
}

void ShaderResourceTextureD3D11::Initialize(ID3D11Device* device, UINT width, UINT height, void* textureData)
{
	if (!device || width == 0 || height == 0 || !textureData)
	{
		throw std::invalid_argument("Invalid arguments for texture initialization.");
	}

	//Already initialized
	if (texture != nullptr)
	{
		throw std::invalid_argument("Invalid texture.");
	}

	if (srv != nullptr)
	{
		throw std::invalid_argument("Invalid shader resource view.");
	}

	D3D11_TEXTURE2D_DESC textureDesc = {};
	textureDesc.Width = width;
	textureDesc.Height = height;
	textureDesc.MipLevels = 1;
	textureDesc.ArraySize = 1;
	textureDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM; //RGBA format, UNORM makes from 0 - 255 for each chanel into 0 - 1
	textureDesc.SampleDesc.Count = 1;
	textureDesc.SampleDesc.Quality = 0;
	textureDesc.Usage = D3D11_USAGE_IMMUTABLE; //Never chnage our actual pixel info in texture
	textureDesc.BindFlags = D3D11_BIND_SHADER_RESOURCE; 
	textureDesc.CPUAccessFlags = 0; //Immutable
	textureDesc.MiscFlags = 0;

	D3D11_SUBRESOURCE_DATA data{};

	data.pSysMem = textureData;
	data.SysMemPitch = width * 4;
	data.SysMemSlicePitch = 0;

	HRESULT hr = device->CreateTexture2D(&textureDesc , &data , &this->texture );

	if (FAILED(hr))
	{
		throw std::runtime_error("Failed to create texture");
	}

	hr = device->CreateShaderResourceView(this->texture, nullptr, &this->srv);

	if (FAILED(hr))
	{
		//Texture was cretaed before check, release before exception
		texture->Release();
		texture = nullptr;
		throw std::runtime_error("Failed to create shader resource view");
	}



}

void ShaderResourceTextureD3D11::Initialize(ID3D11Device* device, const char* pathToTextureFile)
{
	if (!device || !pathToTextureFile || pathToTextureFile[0] == '\0')
	{
		throw std::invalid_argument("Invalid arguments for texture initialization.");
	}

	int width, height, channels = 0;
	unsigned char* textureData = stbi_load(pathToTextureFile, &width, &height, &channels, 4);

	if (!textureData)
	{
		throw std::runtime_error("Failed to load texture from file: " + std::string(pathToTextureFile));
	}

	try //Two scenrios, the init works without problem we skip catch, if init fails we catch the execpetion and free memory before leting th exception go again
	{
		Initialize(device, static_cast<UINT>(width), static_cast<UINT>(height), textureData);
	}
	catch (...)
	{
		stbi_image_free(textureData);
		throw; // Rethrow the exception
	}

	stbi_image_free(textureData);
	
}

ID3D11ShaderResourceView* ShaderResourceTextureD3D11::GetSRV() const
{
	return this->srv;
}
