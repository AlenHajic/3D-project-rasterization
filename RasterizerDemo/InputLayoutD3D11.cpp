#include "InputLayoutD3D11.h"

InputLayoutD3D11::~InputLayoutD3D11()
{
	if (inputLayout)
	{
		this->inputLayout->Release();
		this->inputLayout = nullptr;
	}
}

void InputLayoutD3D11::AddInputElement(const std::string& semanticName, DXGI_FORMAT format)
{
	if (semanticName.empty() || format == DXGI_FORMAT_UNKNOWN) throw std::invalid_argument("Invalid paramaters");

	if (inputLayout != nullptr) throw std::runtime_error("inputLayout already init");

	D3D11_INPUT_ELEMENT_DESC element{};
	element.SemanticName = nullptr;
	element.SemanticIndex = 0;
	element.Format = format;
	element.InputSlot = 0;
	element.AlignedByteOffset = D3D11_APPEND_ALIGNED_ELEMENT;
	element.InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
	element.InstanceDataStepRate = 0;

	semanticNames.push_back(semanticName);
	elements.push_back(element);
}

void InputLayoutD3D11::FinalizeInputLayout(ID3D11Device* device, const void* vsDataPtr, size_t vsDataSize)
{
	if (device == nullptr || vsDataPtr == nullptr || vsDataSize == 0) throw std::invalid_argument("invalid parameters");

	if (elements.size() > D3D11_IA_VERTEX_INPUT_STRUCTURE_ELEMENT_COUNT) throw std::runtime_error("Too many input elements");

	if (elements.empty()) throw std::runtime_error("elements is empty");

	if (inputLayout != nullptr) throw std::runtime_error("inputLayout already init");

	for (size_t i = 0; i < elements.size(); i++) elements[i].SemanticName = semanticNames[i].c_str();

	HRESULT hr = device->CreateInputLayout(elements.data(), static_cast<UINT>(elements.size()), vsDataPtr, vsDataSize, &inputLayout);

	if (FAILED(hr)) throw std::runtime_error("Failed to create input layout");
}

ID3D11InputLayout* InputLayoutD3D11::GetInputLayout() const
{
	return this->inputLayout;
}
