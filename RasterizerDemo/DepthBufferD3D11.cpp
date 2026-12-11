#include "DepthBufferD3D11.h"

DepthBufferD3D11::DepthBufferD3D11(ID3D11Device* device, UINT width, UINT height, bool hasSRV)
{
	Initialize(device, width, height, hasSRV);
}

DepthBufferD3D11::~DepthBufferD3D11()
{
	if (srv)
	{
		srv->Release();
		srv = nullptr;
	}

	if (!depthStencilViews.empty())
	{
		for (size_t i = 0; i < depthStencilViews.size(); i++)
		{
			if (depthStencilViews[i])
			{
				depthStencilViews[i]->Release();
			}
		}
		depthStencilViews.clear();
	}

	if (texture)
	{
		texture->Release();
		texture = nullptr;
	}
}

void DepthBufferD3D11::Initialize( ID3D11Device* device, UINT width, UINT height, bool hasSRV, UINT arraySize)
{
    if (!device || width == 0 || height == 0 || arraySize == 0) throw std::invalid_argument("Invalid depth buffer parameters during init");

	if (texture || srv || !depthStencilViews.empty()) throw std::runtime_error("Depth buffer already init");


    D3D11_TEXTURE2D_DESC textureDesc{};

    textureDesc.Width = width;
    textureDesc.Height = height;
    textureDesc.MipLevels = 1;
    textureDesc.ArraySize = arraySize;

    if (hasSRV)
    {
        textureDesc.Format = DXGI_FORMAT_R32_TYPELESS;
    }
    else
    {
        textureDesc.Format = DXGI_FORMAT_D32_FLOAT;
    }

    textureDesc.SampleDesc.Count = 1;
    textureDesc.SampleDesc.Quality = 0;
    textureDesc.Usage = D3D11_USAGE_DEFAULT;
    textureDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;

    if (hasSRV) textureDesc.BindFlags |= D3D11_BIND_SHADER_RESOURCE;

    textureDesc.CPUAccessFlags = 0;
    textureDesc.MiscFlags = 0;

    try
    {
        HRESULT hr = device->CreateTexture2D(&textureDesc, nullptr, &texture);

        if (FAILED(hr)) throw std::runtime_error("Failed to create depth buffer texture");

        D3D11_DEPTH_STENCIL_VIEW_DESC dsvDesc{};

        dsvDesc.Format = DXGI_FORMAT_D32_FLOAT;
        dsvDesc.Flags = 0;

        if (arraySize == 1)
        {
            dsvDesc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
            dsvDesc.Texture2D.MipSlice = 0;
        }
        else
        {
            dsvDesc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2DARRAY;
            dsvDesc.Texture2DArray.MipSlice = 0;
            dsvDesc.Texture2DArray.FirstArraySlice = 0;
            dsvDesc.Texture2DArray.ArraySize = 1;
        }

        depthStencilViews.resize(arraySize, nullptr);

        for (int i = 0; i < arraySize; i++)
        {
            if (arraySize > 1)
            {
                dsvDesc.Texture2DArray.FirstArraySlice = i;
            }

            hr = device->CreateDepthStencilView(texture, &dsvDesc, &depthStencilViews[i]);

            if (FAILED(hr)) throw std::runtime_error("Failed to create depth stencil view");
        }

        if (hasSRV)
        {
            D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc{};

            srvDesc.Format = DXGI_FORMAT_R32_FLOAT;

            if (arraySize == 1)
            {
                srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
                srvDesc.Texture2D.MostDetailedMip = 0;
                srvDesc.Texture2D.MipLevels = 1;
            }
            else
            {
                srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2DARRAY;

                srvDesc.Texture2DArray.MostDetailedMip = 0;
                srvDesc.Texture2DArray.MipLevels = 1;
                srvDesc.Texture2DArray.FirstArraySlice = 0;
                srvDesc.Texture2DArray.ArraySize = arraySize;
            }

            hr = device->CreateShaderResourceView(texture, &srvDesc, &srv);

            if (FAILED(hr)) throw std::runtime_error("Failed to create depth buffer SRV");
        }
    }
    catch (...)
    {
        if (srv)
        {
            srv->Release();
            srv = nullptr;
        }

        for (size_t i = 0; i < depthStencilViews.size(); i++)
        {
            if (depthStencilViews[i])
            {
                depthStencilViews[i]->Release();
                depthStencilViews[i] = nullptr;
            }
        }

        depthStencilViews.clear();

        if (texture)
        {
            texture->Release();
            texture = nullptr;
        }

        throw;
    }
}

ID3D11DepthStencilView* DepthBufferD3D11::GetDSV(UINT arrayIndex) const
{
	if (arrayIndex >= depthStencilViews.size())
	{
		throw std::out_of_range("Index out of range.");
	}

	return this->depthStencilViews[arrayIndex];
}

ID3D11ShaderResourceView* DepthBufferD3D11::GetSRV() const
{
	return this->srv;
}
