#include "IndexBufferD3D11.h"

IndexBufferD3D11::IndexBufferD3D11(ID3D11Device* device, size_t nrOfIndicesInBuffer, uint32_t* indexData)
{
	Initialize(device, nrOfIndicesInBuffer, indexData);
}

IndexBufferD3D11::~IndexBufferD3D11()
{
	if (buffer)
	{
		buffer->Release();
		buffer = nullptr;
	}
}

void IndexBufferD3D11::Initialize(ID3D11Device* device, size_t nrOfIndicesInBuffer, uint32_t* indexData)
{
	if (!device || !indexData || nrOfIndicesInBuffer == 0)
	{
		throw std::invalid_argument("Invalid index buffer parameters");
	}

	if (this->buffer != nullptr)
	{
		throw std::runtime_error("Index buffer already initialized");
	}

	if (nrOfIndicesInBuffer > UINT_MAX / sizeof(uint32_t))
	{
		throw std::invalid_argument("Index buffer is too large");
	}

	D3D11_BUFFER_DESC bufferDesc{};
	bufferDesc.ByteWidth = static_cast<UINT>(sizeof(uint32_t) * nrOfIndicesInBuffer);
	bufferDesc.Usage = D3D11_USAGE_IMMUTABLE;
	bufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
	bufferDesc.CPUAccessFlags = 0;
	bufferDesc.MiscFlags = 0;
	bufferDesc.StructureByteStride = 0;

	D3D11_SUBRESOURCE_DATA data{};
	data.pSysMem = indexData;
	data.SysMemPitch = 0; //working with buffer not texture
	data.SysMemSlicePitch = 0; 

	HRESULT hr = device->CreateBuffer(&bufferDesc, &data, &this->buffer);
	if (FAILED(hr))
	{
		throw std::runtime_error("Failed to create index buffer");
	}
	
	this->nrOfIndices = nrOfIndicesInBuffer;
}

size_t IndexBufferD3D11::GetNrOfIndices() const
{
	return this->nrOfIndices;
}

ID3D11Buffer* IndexBufferD3D11::GetBuffer() const
{
	return this->buffer;
}
