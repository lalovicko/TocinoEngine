/**
 * @file RenderTargetView.h
 * @brief Declaración de la clase RenderTargetView.
 */
#pragma once
#include "Engine/Prerequisites.h"

class Device;
class DeviceContext;
class Texture2D;
class DepthStencilView;

/**
 * @class RenderTargetView
 * @brief Envuelve un ID3D11RenderTargetView.
 *
 * Representa el destino sobre el que dibuja el pipeline.
 */
class
    RenderTargetView {
public:
    /** @brief Constructor por defecto. No crea ningún recurso. */
    RenderTargetView() = default;

    /**
     * @brief Destructor por defecto.
     * @note No libera la vista; para eso está destroy().
     */
    ~RenderTargetView() = default;

    /**
     * @brief Crea la vista a partir del back buffer.
     * @param device Dispositivo con el que se crea.
     * @param backBuffer Textura del back buffer.
     * @param Format Formato de la vista.
     * @return S_OK si se creó, o un HRESULT de error.
     */
    HRESULT
        init(Device& device, Texture2D& backBuffer, DXGI_FORMAT Format);

    /**
     * @brief Crea la vista a partir de una textura, indicando su dimensión.
     * @param device Dispositivo con el que se crea.
     * @param inTex Textura de destino.
     * @param ViewDimension Tipo de recurso (por ejemplo, textura 2D).
     * @param Format Formato de la vista.
     * @return S_OK si se creó, o un HRESULT de error.
     */
    HRESULT
        init(Device& device,
            Texture2D& inTex,
            D3D11_RTV_DIMENSION ViewDimension,
            DXGI_FORMAT Format);

    /** @brief Actualiza el estado interno. */
    void
        update();

    /**
     * @brief Limpia el render target y lo asigna junto con el depth stencil.
     * @param deviceContext Contexto en el que se asigna.
     * @param depthStencilView Vista de profundidad que lo acompaña.
     * @param numViews Número de vistas que se asignan.
     * @param ClearColor Color de limpieza en formato RGBA.
     */
    void
        render(DeviceContext& deviceContext,
            DepthStencilView& depthStencilView,
            unsigned int numViews,
            const float ClearColor[4]);

    /**
     * @brief Asigna el render target sin limpiarlo ni usar depth stencil.
     * @param deviceContext Contexto en el que se asigna.
     * @param numViews Número de vistas que se asignan.
     */
    void
        render(DeviceContext& deviceContext,
            unsigned int numViews);

    /** @brief Libera la vista del render target. */
    void
        destroy();

    /**
     * @brief Devuelve la vista de Direct3D.
     * @return Puntero a la vista, o nullptr si no se ha creado.
     */
    ID3D11RenderTargetView*
        getRenderTargetView() const {
        return m_renderTargetView;
    }
private:
    /** @brief Vista del render target de Direct3D. */
    ID3D11RenderTargetView* m_renderTargetView = nullptr;
};