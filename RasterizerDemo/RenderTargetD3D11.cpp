#include "RenderTargetD3D11.h"

RenderTargetD3D11::~RenderTargetD3D11()
{
	if (rtv) { rtv->Release(); rtv = nullptr;  }

	if (srv) { srv->Release(); srv = nullptr;  }

	if (texture) { texture->Release(); texture = nullptr; }
}

void RenderTargetD3D11::Initialize(ID3D11Device* device, UINT width, UINT height, DXGI_FORMAT format, bool hasSRV)
{
	if (!device || width == 0 || height == 0 || format == DXGI_FORMAT_UNKNOWN) throw std::invalid_argument("Invalid rtv buffer parameters during init");

	if (texture || rtv || srv) throw std::runtime_error("RenderTargetD3D11 is already init");

	D3D11_TEXTURE2D_DESC textureDesc{};
	textureDesc.Width = width;
	textureDesc.Height = height;
	textureDesc.MipLevels = 1;
	textureDesc.ArraySize = 1;
	textureDesc.Format = format;
	textureDesc.SampleDesc.Count = 1;
	textureDesc.SampleDesc.Quality = 0;
	textureDesc.Usage = D3D11_USAGE_DEFAULT;
	textureDesc.BindFlags = D3D11_BIND_RENDER_TARGET;

	if (hasSRV)
	{
		textureDesc.BindFlags |= D3D11_BIND_SHADER_RESOURCE;
	}

	textureDesc.CPUAccessFlags = 0;
	textureDesc.MiscFlags = 0;

	HRESULT hr = device->CreateTexture2D(&textureDesc, nullptr, &texture);

	if (FAILED(hr)) throw std::runtime_error("Failed to create render target texture");

	hr = device->CreateRenderTargetView(texture, nullptr, &rtv);

	if (FAILED(hr)) { texture->Release(); texture = nullptr; throw std::runtime_error("Failed to create render target view"); }

	if (hasSRV)
	{
		hr = device->CreateShaderResourceView(texture, nullptr, &srv);
		if (FAILED(hr))
		{ 
			rtv->Release();
			rtv = nullptr;
			
			texture->Release(); 
			texture = nullptr; 
			
			throw std::runtime_error("Failed to create shader resource view"); 
		}
	}

}

ID3D11RenderTargetView* RenderTargetD3D11::GetRTV() const
{
	return this->rtv;
}

ID3D11ShaderResourceView* RenderTargetD3D11::GetSRV() const
{
	return this->srv;
}
