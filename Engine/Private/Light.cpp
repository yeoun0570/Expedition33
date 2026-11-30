#include "Light.h"

#include "ConstantBuffer.h"

CLight::CLight(const ComPtr<ID3D11Device>& pDevice, const ComPtr<ID3D11DeviceContext>& pContext)
	: m_pDevice { pDevice },
	m_pContext { pContext }
{
}

HRESULT CLight::Initialize(const LIGHT& eType, const LIGHT_DESC& LightDesc)
{
	m_eLightType = eType;
	m_LightDesc = LightDesc;

	m_pCB = CConstantBuffer::Create(m_pDevice.Get(), m_pContext.Get(), &m_LightDesc, sizeof m_LightDesc);
	if (nullptr == m_pCB)
		return E_FAIL;
	
	return S_OK;
}

HRESULT CLight::Bind_VertexShader(uint32_t iSlot)
{
	if (nullptr == m_pCB)
		return E_FAIL;

	m_pCB->Bind_VertexShader(iSlot);

	return S_OK;
}

HRESULT CLight::Bind_PixelShader(uint32_t iSlot)
{
	if (nullptr == m_pCB)
		return E_FAIL;

	m_pCB->Bind_PixelShader(iSlot);

	return S_OK;
}

shared_ptr<CLight> CLight::Create(const ComPtr<ID3D11Device>& pDevice, const ComPtr<ID3D11DeviceContext>& pContext, const LIGHT& eType, const LIGHT_DESC& LightDesc)
{
	auto	pInstance = shared_ptr<CLight>(new CLight(pDevice, pContext));
	if (FAILED(pInstance->Initialize(eType, LightDesc)))
	{
		MSG_BOX("Failed to Created : CLight");
		pInstance.reset();
	}

	return pInstance;
}
