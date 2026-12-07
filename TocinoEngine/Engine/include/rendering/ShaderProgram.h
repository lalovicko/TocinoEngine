/**
 * @file ShaderProgram.h
 * @brief Declaración de la clase ShaderProgram.
 */
#pragma once
#include "Engine/Prerequisites.h"
#include "Rendering/InputLayout.h"


class Device;
class DeviceContext;
class LayoutBuilder;


/**
 * @class ShaderProgram
 * @brief Agrupa un vertex shader, un pixel shader y su input layout.
 *
 * Se encarga de compilar los shaders, crear sus recursos de Direct3D 11
 * y asignarlos al pipeline.
 */
class
    ShaderProgram {
public:
    /** @brief Constructor por defecto. No crea ningún recurso. */
    ShaderProgram() = default;

    /**
     * @brief Destructor por defecto.
     * @note No libera los recursos de Direct3D; para eso está destroy().
     */
    ~ShaderProgram() = default;

    /**
     * @brief Inicializa los shaders y el input layout desde un archivo.
     * @param device Dispositivo con el que se crean los recursos.
     * @param fileName Ruta del archivo de shaders.
     * @param layoutBuilder Descripción del formato de los vértices.
     * @return S_OK si todo salió bien, o un HRESULT de error.
     */
    HRESULT
        init(Device& device, const std::string& fileName, LayoutBuilder layoutBuilder);

    /** @brief Actualiza el estado interno del programa de shaders. */
    void
        update();

    /**
     * @brief Asigna los shaders y el input layout al pipeline.
     * @param deviceContext Contexto en el que se asignan.
     */
    void
        render(DeviceContext& deviceContext);

    /**
     * @brief Asigna al pipeline solo el shader del tipo indicado.
     * @param deviceContext Contexto en el que se asigna.
     * @param type Etapa del shader (por ejemplo, vertex o pixel).
     */
    void
        render(DeviceContext& deviceContext, ShaderType type);

    /** @brief Libera los recursos creados por el programa de shaders. */
    void
        destroy();

    /**
     * @brief Crea el input layout.
     * @param device Dispositivo con el que se crea.
     * @param layoutBuilder Descripción del formato de los vértices.
     * @return S_OK si se creó, o un HRESULT de error.
     */
    HRESULT
        CreateInputLayout(Device& device, LayoutBuilder);

    /**
     * @brief Crea un shader del tipo indicado.
     * @param device Dispositivo con el que se crea.
     * @param type Etapa del shader que se quiere crear.
     * @return S_OK si se creó, o un HRESULT de error.
     */
    HRESULT
        CreateShader(Device& device, ShaderType type);

    /**
     * @brief Crea un shader del tipo indicado a partir de un archivo.
     * @param device Dispositivo con el que se crea.
     * @param type Etapa del shader que se quiere crear.
     * @param fileName Ruta del archivo de shaders.
     * @return S_OK si se creó, o un HRESULT de error.
     */
    HRESULT
        CreateShader(Device& device, ShaderType type, const std::string& fileName);

    /**
     * @brief Compila un shader desde un archivo.
     * @param szFileName Ruta del archivo de shaders.
     * @param szEntryPoint Nombre de la función de entrada.
     * @param szShaderModel Modelo de shader (por ejemplo, "vs_5_0").
     * @param[out] ppBlobOut Recibe el bytecode compilado.
     * @return S_OK si compiló, o un HRESULT de error.
     */
    HRESULT
        CompileShaderFromFile(char* szFileName,
            LPCSTR szEntryPoint,
            LPCSTR szShaderModel,
            ID3DBlob** ppBlobOut);

public:
    /** @brief Vertex shader de Direct3D. */
    ID3D11VertexShader* m_VertexShader = nullptr;

    /** @brief Pixel shader de Direct3D. */
    ID3D11PixelShader* m_PixelShader = nullptr;

    /** @brief Input layout asociado al vertex shader. */
    InputLayout m_inputLayout;

private:
    /** @brief Nombre del archivo de shaders. */
    std::string m_shaderFileName;

    /** @brief Bytecode compilado del vertex shader. */
    ID3DBlob* m_vertexShaderData = nullptr;

    /** @brief Bytecode compilado del pixel shader. */
    ID3DBlob* m_pixelShaderData = nullptr;
};