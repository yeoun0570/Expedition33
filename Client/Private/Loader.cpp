#include "Loader.h"

#include "GameInstance.h"
#include "BackGround.h"
#include "Verso.h"
#include "Terrain.h"
#include "Camera_Free.h"

CLoader::CLoader(ComPtr<ID3D11Device>& pDevice, ComPtr<ID3D11DeviceContext>& pContext)
	: m_pDevice { pDevice },
	m_pContext { pContext }
{
}

CLoader::~CLoader()
{
    WaitForSingleObject(m_hThread, INFINITE);

    DeleteObject(m_hThread);

    CloseHandle(m_hThread);

    DeleteCriticalSection(&m_CrticalSection);
}

uint32_t APIENTRY ThreadMain(void* pArg)
{
    auto    pLoaoder = static_cast<CLoader*>(pArg);

    if (FAILED(pLoaoder->Loading()))
        return 1;

    return 0;
}

HRESULT CLoader::Initialize(LEVEL eNextLevelID)
{
    m_eNextLevelID = eNextLevelID;

    InitializeCriticalSection(&m_CrticalSection);

    /* 스레드를 생성한다. */
    m_hThread = (HANDLE)_beginthreadex(nullptr, 0, ThreadMain, this, 0, nullptr);
    if (nullptr == m_hThread)
        return E_FAIL;

    return S_OK;
}

HRESULT CLoader::Loading()
{
    EnterCriticalSection(&m_CrticalSection);

    CoInitializeEx(nullptr, 0);

    HRESULT hr = {};

    switch (m_eNextLevelID)
    {
    case LEVEL::LOGO:
        hr = Loading_For_LogoLV();
        break;
    case LEVEL::GAMEPLAY:
        hr = Loading_For_GamePlayLV();
        break;
    default:
        break;
    }

    CoUninitialize();

    LeaveCriticalSection(&m_CrticalSection);

    if (FAILED(hr))
        return E_FAIL;

    return S_OK;
}

HRESULT CLoader::Loading_For_LogoLV()
{
    lstrcpy(m_szLoadingText, TEXT("텍스쳐를 로딩 중 입니다."));
    /* For.Prototype_GameObject_BackGround */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::LOGO), TEXT("Prototype_Component_Texture_BackGround"),
                                                CTexture::Create(m_pDevice, 
                                                                m_pContext, 
                                                                TEXT("Bin/Resources/Textures/Default%d.dds"), 
                                                 2))))
        return E_FAIL;

    lstrcpy(m_szLoadingText, TEXT("원형을 로딩 중 입니다."));
    /* For.Prototype_GameObject_BackGround */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::LOGO), TEXT("Prototype_GameObject_BackGround"),
        CBackGround::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    m_isFinished = true;

    return S_OK;
}

HRESULT CLoader::Loading_For_GamePlayLV()
{
    /* For.Prototype_Component_Texture_Gestral */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Gestral"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("Bin/Resources/Textures/Terrain/Gestral/Textures/Layer%d.dds"), 4))))
        return E_FAIL;

    /* For.Prototype_Component_Texture_Gestral_Mask */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_Texture_Gestral_Mask"),
        CTexture::Create(m_pDevice, m_pContext, TEXT("Bin/Resources/Textures/Terrain/Gestral/Splat_Mask.dds")))))
        return E_FAIL;

    /* For.Prototype_Component_VIBuffer_Terrain */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_VIBuffer_Terrain"),
        CVIBuffer_Terrain::Create(m_pDevice, m_pContext, TEXT("Bin/Resources/Textures/Terrain/Gestral/Height_Quarter.bmp"), 0.8f, 0.0879534f))))
        return E_FAIL;


    /* For.Prototype_Component_VertexShader_Terrain */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_VertexShader_Terrain"),
        CVertexShader::Create(m_pDevice, m_pContext, TEXT("Bin/ShaderFiles/VertexShader/VS_PosNorTex.hlsl"),
            VTXNORTEX::Elements, VTXNORTEX::iNumElements,
            "main_terrain"))))
        return E_FAIL;

    /* For.Prototype_Component_PixelShader_Terrain */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_Component_PixelShader_Terrain"),
        CPixelShader::Create(m_pDevice, m_pContext, TEXT("Bin/ShaderFiles/PixelShader/PS_PosNorTex.hlsl"),
            "main_terrain"))))
        return E_FAIL;

    /* For.Prototype_GameObject_Terrain */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Terrain"),
                                                  CTerrain::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    if(FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::GAMEPLAY), TEXT("Prototype_GameObject_Camera_Free"), 
        CCamera_Free::Create(m_pDevice, m_pContext))))
        return E_FAIL;

    m_isFinished = true;

    return S_OK;
}

shared_ptr<CLoader> CLoader::Create(ComPtr<ID3D11Device>& pDevice, ComPtr<ID3D11DeviceContext>& pContext, LEVEL eNextLevelID)
{
    auto    pInstance = shared_ptr<CLoader>(new CLoader(pDevice, pContext));

    if (FAILED(pInstance->Initialize(eNextLevelID)))
    {
        MSG_BOX("Failed to Created : CLoader");
        pInstance.reset();
    }

    return pInstance;
}