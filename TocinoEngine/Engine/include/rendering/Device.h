/**
 * @file Device.h
 * @brief Declara el envoltorio del dispositivo de Direct3D 11 y sus fábricas de recursos.
 */
#pragma once
#include "Engine/Prerequisites.h"

 /**
  * @class Device
  * @brief Encapsula el dispositivo lógico de Direct3D 11 (@c ID3D11Device).
  * @details Centraliza las llamadas de creación de vistas, texturas, shaders, buffers,
  *          layouts de entrada y estados del rasterizador.
  * @note La clase conserva una referencia COM al dispositivo y la libera en @c destroy().
  */
class
    Device {
public:
    /** @brief Construye un envoltorio sin un dispositivo asociado. */
    Device() = default;

    /** @brief Libera el dispositivo asociado al destruir el objeto. */
    ~Device();

    /**
     * @brief Inicializa el dispositivo Direct3D 11.
     * @note Esta función está declarada en el encabezado, pero no cuenta con una definición
     *       en el archivo @c Device.cpp incluido en el paquete.
     */
    void
        init();

    /**
     * @brief Libera la referencia COM al dispositivo.
     * @post @c m_device queda en @c nullptr.
     */
    void
        destroy();

    /**
     * @brief Obtiene el puntero al dispositivo sin transferir su propiedad.
     * @return Puntero a @c ID3D11Device o @c nullptr si no está inicializado.
     */
    ID3D11Device*
        getDevice() const noexcept
    {
        return m_device;
    }

    /**
     * @brief Obtiene la dirección del puntero interno para funciones COM de salida.
     * @return Dirección de @c m_device.
     */
    ID3D11Device**
        getDeviceAddress() noexcept
    {
        return &m_device;
    }

    /**
     * @brief Crea una vista de destino de renderizado para un recurso.
     * @param pResource Recurso de origen para la vista.
     * @param pDesc Descriptor de la vista; puede ser @c nullptr para usar valores predeterminados.
     * @param ppRTView Dirección del puntero que recibirá la vista creada.
     * @return @c S_OK si se crea correctamente; en otro caso, un código @c HRESULT.
     */
    HRESULT
        CreateRenderTargetView(ID3D11Resource* pResource,
            const D3D11_RENDER_TARGET_VIEW_DESC* pDesc,
            ID3D11RenderTargetView** ppRTView);

    /**
     * @brief Crea un recurso de textura 2D.
     * @param pDesc Descriptor que define dimensiones, formato, muestreo y banderas de enlace.
     * @param pInitialData Datos iniciales de la textura; puede ser @c nullptr.
     * @param ppTexture2D Dirección del puntero que recibirá la textura creada.
     * @return @c S_OK si se crea correctamente; en otro caso, un código @c HRESULT.
     */
    HRESULT
        CreateTexture2D(const D3D11_TEXTURE2D_DESC* pDesc,
            const D3D11_SUBRESOURCE_DATA* pInitialData,
            ID3D11Texture2D** ppTexture2D);

    /**
     * @brief Crea una vista de profundidad/stencil para un recurso.
     * @param pResource Recurso de origen para la vista.
     * @param pDesc Descriptor de la vista; puede ser @c nullptr para usar valores predeterminados.
     * @param ppDepthStencilView Dirección del puntero que recibirá la vista creada.
     * @return @c S_OK si se crea correctamente; en otro caso, un código @c HRESULT.
     */
    HRESULT
        CreateDepthStencilView(ID3D11Resource* pResource,
            D3D11_DEPTH_STENCIL_VIEW_DESC* pDesc,
            ID3D11DepthStencilView** ppDepthStencilView);

    /**
     * @brief Crea un vertex shader a partir de bytecode compilado.
     * @param pShaderBytecode Puntero al bytecode compilado del shader.
     * @param BytecodeLength Tamaño del bytecode en bytes.
     * @param pClassLinkage Enlace de clases opcional; puede ser @c nullptr.
     * @param ppVertexShader Dirección del puntero que recibirá el shader.
     * @return @c S_OK si se crea correctamente; en otro caso, un código @c HRESULT.
     */
    HRESULT
        CreateVertexShader(const void* pShaderBytecode,
            unsigned int BytecodeLength,
            ID3D11ClassLinkage* pClassLinkage,
            ID3D11VertexShader** ppVertexShader);

    /**
     * @brief Crea un pixel shader a partir de bytecode compilado.
     * @param pShaderBytecode Puntero al bytecode compilado del shader.
     * @param BytecodeLength Tamaño del bytecode en bytes.
     * @param pClassLinkage Enlace de clases opcional; puede ser @c nullptr.
     * @param ppPixelShader Dirección del puntero que recibirá el shader.
     * @return @c S_OK si se crea correctamente; en otro caso, un código @c HRESULT.
     */
    HRESULT
        CreatePixelShader(const void* pShaderBytecode,
            unsigned int BytecodeLength,
            ID3D11ClassLinkage* pClassLinkage,
            ID3D11PixelShader** ppPixelShader);

    /**
     * @brief Crea un layout de entrada compatible con la firma del shader indicada.
     * @param pInputElementDescs Arreglo que describe los elementos del vértice.
     * @param NumElements Cantidad de elementos del arreglo.
     * @param pShaderBytecodeWithInputSignature Bytecode que contiene la firma de entrada.
     * @param BytecodeLength Tamaño del bytecode en bytes.
     * @param ppInputLayout Dirección del puntero que recibirá el layout.
     * @return @c S_OK si se crea correctamente; en otro caso, un código @c HRESULT.
     */
    HRESULT
        CreateInputLayout(const D3D11_INPUT_ELEMENT_DESC* pInputElementDescs,
            unsigned int NumElements,
            const void* pShaderBytecodeWithInputSignature,
            unsigned int BytecodeLength,
            ID3D11InputLayout** ppInputLayout);

    /**
     * @brief Crea un recurso de tipo buffer.
     * @param pDesc Descriptor que define el tamaño, uso y banderas del buffer.
     * @param pInitialData Datos iniciales opcionales; puede ser @c nullptr.
     * @param ppBuffer Dirección del puntero que recibirá el buffer creado.
     * @return @c S_OK si se crea correctamente; en otro caso, un código @c HRESULT.
     */
    HRESULT
        CreateBuffer(const D3D11_BUFFER_DESC* pDesc,
            const D3D11_SUBRESOURCE_DATA* pInitialData,
            ID3D11Buffer** ppBuffer);

    /**
     * @brief Crea un objeto de estado del rasterizador.
     * @param pRasterizerDesc Descriptor que define el comportamiento del rasterizador.
     * @param ppRasterizerState Dirección del puntero que recibirá el estado creado.
     * @return @c S_OK si se crea correctamente; en otro caso, un código @c HRESULT.
     */
    HRESULT
        CreateRasterizerState(const D3D11_RASTERIZER_DESC* pRasterizerDesc,
            ID3D11RasterizerState** ppRasterizerState);

private:
    /** @brief Referencia COM al dispositivo de Direct3D 11. */
    ID3D11Device* m_device = nullptr;

    /** @brief Puntero a niveles de característica; no se utiliza en las funciones implementadas de este archivo. */
    D3D_FEATURE_LEVEL* m_featureLevels = nullptr;
};
