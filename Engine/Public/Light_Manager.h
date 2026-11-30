#pragma once

#include "Engine_Defines.h"

NS_BEGIN(Engine)

class CLight_Manager final
{
private:
	CLight_Manager(const ComPtr<ID3D11Device>& pDevice, const ComPtr<ID3D11DeviceContext>& pContext);

public:
	~CLight_Manager() = default;

public:
	HRESULT Add_Light(const LIGHT& eType, const LIGHT_DESC& LightDesc);
	HRESULT Bind_VertexShader(uint32_t iIndex, uint32_t iSlot);
	HRESULT Bind_PixelShader(uint32_t iIndex, uint32_t iSlot);

private:
	list<shared_ptr<class CLight>>		m_Lights;

private:
	ComPtr<ID3D11Device>					m_pDevice = { nullptr };
	ComPtr<ID3D11DeviceContext>				m_pContext = { nullptr };

public:
	static unique_ptr<CLight_Manager>	Create(const ComPtr<ID3D11Device>& pDevice, const ComPtr<ID3D11DeviceContext>& pContext);
};

NS_END