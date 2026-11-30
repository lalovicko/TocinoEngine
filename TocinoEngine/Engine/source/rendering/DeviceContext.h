/**
 * @file DeviceContext.h
 * @brief Declaración del envoltorio de @c ID3D11DeviceContext.
 * @details Expone operaciones habituales del pipeline de Direct3D 11 y administra
 *          la referencia COM del contexto inmediato.
 */
#pragma once
#include "Engine/Prerequisites.h"

 /**
  * @class DeviceContext
  * @brief Encapsula el contexto inmediato de Direct3D 11 (@c ID3D11DeviceContext).
  * @details Proporciona métodos de conveniencia para limpiar destinos, configurar el
  *          pipeline, actualizar recursos y emitir llamadas de dibujo.
  */
class
	DeviceContext {
public:
	/** @brief Construye el envoltorio sin un contexto asociado. */
	DeviceContext() = default;

	/** @brief Limpia y libera el contexto asociado. */
	~DeviceContext();

	/**
	 * @brief Punto de inicialización del contexto.
	 * @note En la implementación proporcionada no existe una definición de este método;
	 *       el contexto se recibe mediante @c getDeviceContextAddress() al crear el dispositivo.
	 */
	void
		init();

	/** @brief Limpia el estado del contexto y libera su referencia COM. */
	void
		destroy();

	/** @brief Obtiene el puntero al contexto inmediato sin transferir su propiedad. */
	ID3D11DeviceContext*
		getDeviceContext() const noexcept
	{
		return m_deviceContext;
	}

	/**
	 * @brief Obtiene la dirección del puntero interno para funciones COM de salida.
	 * @return Dirección de @c m_deviceContext.
	 */
	ID3D11DeviceContext**
		getDeviceContextAddress() noexcept
	{
		return &m_deviceContext;
	}

	/**
		* @brief Devuelve una referencia al contexto inmediato.
		* @pre El contexto debe estar inicializado; si el puntero es nulo se registra un error, pero no se lanza una excepción.
		* @return Referencia a la interfaz @c ID3D11DeviceContext.
		*/
	ID3D11DeviceContext&
		requireContext() const noexcept;

	/**
		* @brief Limpia la vista de destino de renderizado con el color indicado.
		* @param pRenderTargetView Vista de destino que se limpiará.
		* @param colorRGBA Arreglo de cuatro valores flotantes en orden RGBA.
		*/
	void
		ClearRenderTargetView(ID3D11RenderTargetView* pRenderTargetView,
			const float colorRGBA[4]) noexcept;

	/**
		* @brief Limpia la vista de profundidad/stencil con los valores indicados.
		* @param pDepthStencilView Vista de profundidad/stencil que se limpiará.
		* @param clearFlags Banderas que indican si se limpia profundidad, stencil o ambos.
		* @param depth Valor de profundidad de limpieza (normalmente entre 0.0 y 1.0).
		* @param stencil Valor de stencil de limpieza.
		*/
	void
		ClearDepthStencilView(ID3D11DepthStencilView* pDepthStencilView,
			unsigned int clearFlags,
			float depth,
			unsigned int stencil) noexcept;

	/**
		* @brief Establece los destinos de renderizado de la etapa Output-Merger.
		* @param numViews Cantidad de vistas de destino.
		* @param ppRenderTargetViews Arreglo de punteros a vistas de destino.
		* @param pDepthStencilView Vista de profundidad/stencil; puede ser @c nullptr.
		*/
	void
		OMSetRenderTargets(unsigned int numViews,
			ID3D11RenderTargetView* const* ppRenderTargetViews,
			ID3D11DepthStencilView* pDepthStencilView) noexcept;

	/**
	  * @brief Establece las áreas de visualización (viewports) del rasterizador.
	  * @param numViewports Cantidad de viewports.
	  * @param pViewports Arreglo de estructuras @c D3D11_VIEWPORT.
	  */
	void
		RSSetViewports(unsigned int numViewports,
			const D3D11_VIEWPORT* pViewports) noexcept;

	/**
		* @brief Asigna recursos de shader a la etapa Pixel Shader.
		* @param StartSlot Primer slot que se actualizará.
		* @param NumViews Cantidad de vistas de recursos.
		* @param ppShaderResourceViews Arreglo de punteros a vistas de recursos de shader.
		*/
	void
		PSSetShaderResources(unsigned int StartSlot,
			unsigned int NumViews,
			ID3D11ShaderResourceView* const* ppShaderResourceViews);

	/**
		* @brief Establece el estado del rasterizador.
		* @param pRasterizerState Estado de rasterizado que se aplicará.
		*/
	void
		RSSetState(ID3D11RasterizerState* pRasterizerState) noexcept;

	/**
		* @brief Establece el layout de entrada de la etapa Input-Assembler.
		* @param pInputLayout Layout de entrada que se aplicará.
		*/
	void
		IASetInputLayout(ID3D11InputLayout* pInputLayout) noexcept;

	/**
		* @brief Establece la topología de primitivas de la etapa Input-Assembler.
		* @param topology Topología que se utilizará (por ejemplo, @c D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST).
		*/
	void
		IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY topology) noexcept;

	/**
		* @brief Enlaza buffers de vértices a la etapa Input-Assembler.
		* @param startSlot Primer slot de entrada.
		* @param numBuffers Cantidad de buffers que se enlazarán.
		* @param ppVertexBuffers Arreglo de punteros a buffers de vértices.
		* @param pStrides Arreglo con el tamaño, en bytes, de cada vértice.
		* @param pOffsets Arreglo con los desplazamientos iniciales de cada buffer.
		*/
	void
		IASetVertexBuffers(unsigned int startSlot,
			unsigned int numBuffers,
			ID3D11Buffer* const* ppVertexBuffers,
			const unsigned int* pStrides,
			const unsigned int* pOffsets) noexcept;

	/**
		  * @brief Enlaza el buffer de índices a la etapa Input-Assembler.
		  * @param pIndexBuffer Buffer de índices que se enlazará.
		  * @param format Formato de los índices (por ejemplo, @c DXGI_FORMAT_R32_UINT).
		  * @param offset Desplazamiento inicial dentro del buffer, en bytes.
		  */
	void
		IASetIndexBuffer(ID3D11Buffer* pIndexBuffer,
			DXGI_FORMAT format,
			unsigned int offset) noexcept;

	/**
		  * @brief Establece el vertex shader activo.
		  * @param pVertexShader Vertex shader que se aplicará.
		  * @param ppClassInstances Arreglo opcional de instancias de clase.
		  * @param numClassInstances Cantidad de instancias de clase.
		  */
	void
		VSSetShader(ID3D11VertexShader* pVertexShader,
			ID3D11ClassInstance* const* ppClassInstances = nullptr,
			unsigned int numClassInstances = 0) noexcept;

	/**
		  * @brief Establece el pixel shader activo.
		  * @param pPixelShader Pixel shader que se aplicará.
		  * @param ppClassInstances Arreglo opcional de instancias de clase.
		  * @param numClassInstances Cantidad de instancias de clase.
		  */
	void
		PSSetShader(ID3D11PixelShader* pPixelShader,
			ID3D11ClassInstance* const* ppClassInstances = nullptr,
			unsigned int numClassInstances = 0) noexcept;

	/**
		  * @brief Enlaza buffers de constantes al vertex shader.
		  * @param startSlot Primer slot de constantes.
		  * @param numBuffers Cantidad de buffers de constantes.
		  * @param ppConstantBuffers Arreglo de punteros a buffers de constantes.
		  */
	void
		VSSetConstantBuffers(unsigned int startSlot,
			unsigned int numBuffers,
			ID3D11Buffer* const* ppConstantBuffers) noexcept;

	/**
		* @brief Actualiza un subrecurso del recurso de destino.
		* @param pDstResource Recurso que recibirá los datos.
		* @param dstSubresource Índice del subrecurso de destino.
		* @param pDstBox Región de destino; puede ser @c nullptr para actualizar el recurso completo.
		* @param pSrcData Puntero a los datos de origen.
		* @param srcRowPitch Tamaño de una fila de datos, en bytes.
		* @param srcDepthPitch Tamaño de una región de profundidad, en bytes.
		*/
	void
		UpdateSubresource(ID3D11Resource* pDstResource,
			unsigned int dstSubresource,
			const D3D11_BOX* pDstBox,
			const void* pSrcData,
			unsigned int srcRowPitch,
			unsigned int srcDepthPitch) noexcept;

	/**
		* @brief Emite una llamada de dibujo de geometría indexada.
		* @param indexCount Cantidad de índices que se dibujarán.
		* @param startIndexLocation Índice inicial dentro del buffer de índices.
		* @param baseVertexLocation Desplazamiento base de vértices.
		*/
	void
		DrawIndexed(unsigned int indexCount,
			unsigned int startIndexLocation = 0,
			int baseVertexLocation = 0) noexcept;


private:
	/** @brief Referencia COM al contexto inmediato de Direct3D 11. */
	ID3D11DeviceContext* m_deviceContext = nullptr;
};