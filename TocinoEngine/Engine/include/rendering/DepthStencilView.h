/**
 * @file DepthStencilView.h
 * @brief Declaración de la clase DepthStencilView.
 */
#pragma once
#include "Engine/Prerequisites.h"

class Device;
class DeviceContext;
class Texture2D;


/**
 * @class DepthStencilView
 * @brief Envuelve un ID3D11DepthStencilView.
 *
 * Permite usar una textura como buffer de profundidad y stencil.
 */
class
    DepthStencilView {
public:
    /** @brief Constructor por defecto. No crea ningún recurso. */
    DepthStencilView() = default;

    /**
     * @brief Destructor por defecto.
     * @note No libera la vista; para eso está destroy().
     */
    ~DepthStencilView() = default;

    /**
     * @brief Crea la vista de profundidad y stencil.
     * @param device Dispositivo con el que se crea.
     * @param depthStencil Textura que sirve como buffer.
     * @param format Formato de la vista.
     * @return S_OK si se creó, o un HRESULT de error.
     */
    HRESULT
        init(Device& device, Texture2D& depthStencil, DXGI_FORMAT format);

    /**
     * @brief Crea la vista indicando también su dimensión.
     * @param device Dispositivo con el que se crea.
     * @param depthStencil Textura que sirve como buffer.
     * @param format Formato de la vista.
     * @param viewDimension Tipo de recurso (por ejemplo, textura 2D).
     * @return S_OK si se creó, o un HRESULT de error.
     */
    HRESULT
        init(Device& device,
            Texture2D& depthStencil,
            DXGI_FORMAT format,
            D3D11_DSV_DIMENSION viewDimension);

    /** @brief Actualización por frame. Actualmente no hace nada. */
    void
        update() {};

    /**
     * @brief Usa la vista en el pipeline.
     * @param deviceContext Contexto en el que se usa.
     */
    void
        render(DeviceContext& deviceContext);

    /** @brief Libera la vista de profundidad y stencil. */
    void
        destroy();

    /**
     * @brief Devuelve la vista de Direct3D.
     * @return Puntero a la vista, o nullptr si no se ha creado.
     */
    ID3D11DepthStencilView*
        getDepthStencilView() const
    {
        return m_depthStencilView;
    }

public:
    /** @brief Vista de profundidad y stencil de Direct3D. */
    ID3D11DepthStencilView* m_depthStencilView = nullptr;
};