#pragma once

#include "VIBuffer.h"

NS_BEGIN(Engine)

class ENGINE_DLL CVIBuffer_Terrain final : public CVIBuffer
{
protected:
	CVIBuffer_Terrain(const ComPtr<ID3D11Device>& pDevice, const ComPtr<ID3D11DeviceContext>& pContext);
public:
	virtual ~CVIBuffer_Terrain() = default;
public:
	virtual HRESULT Initialize_Prototype(const wchar_t* pHeightMapFilePath, f32_t fInterval = 1.f, f32_t fHeightScale = 0.1f);
	virtual HRESULT Initialize(void* pArg) override;

private:
	uint32_t		m_iNumVerticesX{}, m_iNumVerticesZ{};

public:
	static shared_ptr<CVIBuffer_Terrain> Create(const ComPtr<ID3D11Device>& pDevice, const ComPtr<ID3D11DeviceContext>& pContext, const wchar_t* pHeightMapFilePath, f32_t fInterval = 1.f, f32_t fHeightScale = 0.1f);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END