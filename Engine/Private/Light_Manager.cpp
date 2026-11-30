#include "Light_Manager.h"

#include "Light.h"

CLight_Manager::CLight_Manager(const ComPtr<ID3D11Device>& pDevice, const ComPtr<ID3D11DeviceContext>& pContext)
	: m_pDevice { pDevice },
	m_pContext { pContext }
{
}

HRESULT CLight_Manager::Add_Light(const LIGHT& eType, const LIGHT_DESC& LightDesc)
{
	auto	pLight = CLight::Create(m_pDevice, m_pContext, eType, LightDesc);
	if (nullptr == pLight)
		return E_FAIL;

	m_Lights.push_back(pLight);

	return S_OK;
}

HRESULT CLight_Manager::Bind_VertexShader(uint32_t iIndex, uint32_t iSlot)
{
	auto	iter = m_Lights.begin();

	for (int i = 0; i < iIndex; ++i)
		++iter;

	return (*iter)->Bind_VertexShader(iSlot);
}

HRESULT CLight_Manager::Bind_PixelShader(uint32_t iIndex, uint32_t iSlot)
{
	auto	iter = m_Lights.begin();

	for (int i = 0; i < iIndex; ++i)
		++iter;

	return (*iter)->Bind_PixelShader(iSlot);
}

unique_ptr<CLight_Manager> CLight_Manager::Create(const ComPtr<ID3D11Device>& pDevice, const ComPtr<ID3D11DeviceContext>& pContext)
{
	return unique_ptr<CLight_Manager>(new CLight_Manager(pDevice, pContext));
}