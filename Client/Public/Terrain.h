#pragma once

#include "Client_Defines.h"
#include "GameObject.h"

NS_BEGIN(Engine)
class CShader;
class CTexture;
class CVIBuffer_Terrain;
NS_END

NS_BEGIN(Client)

class CTerrain final : public CGameObject
{
public:
	typedef struct tagTerrainDesc : public CGameObject::GAMEOBJECT_DESC
	{
		MATERIAL_DESC   MaterialDesc = {};      // 레이어 수, 반복 값 등 재질 값
	}TERRAIN_DESC;
private:
	CTerrain(const ComPtr<ID3D11Device>& pDevice, const ComPtr<ID3D11DeviceContext>& pContext);
public:
	virtual ~CTerrain() = default;

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Priority_Update(f32_t fTimeDelta) override;
	virtual void Update(f32_t fTimeDelta) override;
	virtual void Late_Update(f32_t fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	MATERIAL_DESC							m_MaterialDesc = {};
	shared_ptr<class CConstantBuffer>		m_pCB = { nullptr };
	shared_ptr<CTexture>					m_pLayerTextureCom = { nullptr };
	shared_ptr<CTexture>					m_pMaskTextureCom = { nullptr };
	shared_ptr<CVIBuffer_Terrain>			m_pVIBufferCom = { nullptr };
	shared_ptr<CShader>						m_pShaderCom[ETOUI(SHADER::END)] = { nullptr };


private:
	HRESULT Ready_Components();
	HRESULT Bind_Shader_Resources();
	HRESULT Release_Shader_Resources();

public:
	static shared_ptr<CTerrain> Create(const ComPtr<ID3D11Device>& pDevice, const ComPtr<ID3D11DeviceContext>& pContext);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END
