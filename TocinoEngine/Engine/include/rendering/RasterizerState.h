/**
 * @file RasterizerState.h
 * @brief Declaración de la clase RasterizerState.
 */
#pragma once
#include "Engine/Prerequisites.h"

class Device;
class DeviceContext;


/**
 * @class RasterizerState
 * @brief Envuelve un ID3D11RasterizerState.
 *
 * Define cómo se rasterizan las primitivas: relleno, culling,
 * orientación de las caras y recorte por profundidad.
 */
class
    RasterizerState {
public:
    /** @brief Constructor por defecto. No crea ningún recurso. */
    RasterizerState() = default;

    /**
     * @brief Destructor por defecto.
     * @note No libera el estado; para eso está destroy().
     */
    ~RasterizerState() = default;

    /**
     * @brief Crea el estado de rasterización sin parámetros extra.
     * @param device Dispositivo con el que se crea (se pasa por valor).
     * @return S_OK si se creó, o un HRESULT de error.
     */
    HRESULT
        init(Device device);

    /**
     * @brief Crea el estado de rasterización con una configuración específica.
     * @param device Dispositivo con el que se crea.
     * @param fill Modo de relleno (sólido o wireframe).
     * @param cull Caras que se descartan.
     * @param frontCCW true si las caras frontales van en sentido antihorario.
     * @param depthClip true para activar el recorte por profundidad.
     * @return S_OK si se creó, o un HRESULT de error.
     */
    HRESULT
        init(Device& device,
            D3D11_FILL_MODE fill,
            D3D11_CULL_MODE cull,
            bool frontCCW,
            bool depthClip);

    /** @brief Actualiza el estado interno. */
    void
        update();

    /**
     * @brief Asigna el estado de rasterización al pipeline.
     * @param deviceContext Contexto en el que se asigna.
     */
    void
        render(DeviceContext& deviceContext);

    /** @brief Libera el estado de rasterización. */
    void
        destroy();

    /**
     * @brief Devuelve el estado de Direct3D.
     * @return Puntero al estado, o nullptr si no se ha creado.
     */
    ID3D11RasterizerState*
        getRasterizerState() const {
        return m_rasterizerState;
    }

private:
    /** @brief Estado de rasterización de Direct3D. */
    ID3D11RasterizerState* m_rasterizerState = nullptr;
};