/**
 * @file Buffer.cpp
 * @brief Implementación de la creación, actualización, enlace y liberación de buffers D3D11.
 */
#include "Rendering/Buffer.h"
#include "Rendering/Device.h"
#include "Rendering/DeviceContext.h"

 /**
  * @brief Crea un buffer inmutable a partir de los vértices o índices de una malla.
  * @param device Dispositivo de Direct3D 11.
  * @param mesh Malla que proporciona los datos de origen.
  * @param bindFlag Tipo de buffer solicitado: vértices o índices.
  * @return @c S_OK si la creación se completa; de lo contrario, el código @c HRESULT.
  */
HRESULT
Buffer::init(Device& device, const MeshComponent& mesh, unsigned int bindFlag) {
	if (!device.getDevice()) {
		ERROR("Buffer", "init", "Device is null.");
		return E_POINTER;
	}
	if ((bindFlag & D3D11_BIND_VERTEX_BUFFER) && mesh.m_vertex.empty() /*&& mesh.m_skyVertex.empty()*/) {
		ERROR("Buffer", "init", "Vertex buffer is empty");
		return E_INVALIDARG;
	}
	if ((bindFlag & D3D11_BIND_INDEX_BUFFER) && mesh.m_index.empty()) {
		ERROR("Buffer", "init", "Index buffer is empty");
		return E_INVALIDARG;
	}

	D3D11_BUFFER_DESC desc = {};
	D3D11_SUBRESOURCE_DATA data = {};

	desc.Usage = D3D11_USAGE_IMMUTABLE;
	desc.CPUAccessFlags = 0;
	m_bindFlag = bindFlag;
	desc.BindFlags = (D3D11_BIND_FLAG)bindFlag;

	if (bindFlag & D3D11_BIND_VERTEX_BUFFER) {
		if (/*mesh.m_skyVertex.size() > 0 && */mesh.m_vertex.size() == 0) {
			/*m_stride = sizeof(SkyboxVertex);
			desc.ByteWidth = m_stride * static_cast<unsigned int>(mesh.m_skyVertex.size());
			data.pSysMem = mesh.m_skyVertex.data();*/
		}
		else {
			m_stride = sizeof(Vertex);
			desc.ByteWidth = m_stride * static_cast<unsigned int>(mesh.m_vertex.size());
			data.pSysMem = mesh.m_vertex.data();
		}
	}
	else if (bindFlag & D3D11_BIND_INDEX_BUFFER) {
		m_stride = sizeof(unsigned int);
		desc.ByteWidth = m_stride * static_cast<unsigned int>(mesh.m_index.size());
		desc.BindFlags = (D3D11_BIND_FLAG)bindFlag;
		data.pSysMem = mesh.m_index.data();
	}

	return createBuffer(device, desc, &data);
}

/**
 * @brief Crea un constant buffer con el tamaño especificado.
 * @param device Dispositivo de Direct3D 11.
 * @param ByteWidth Tamaño del buffer en bytes.
 * @return @c S_OK si la creación se completa; de lo contrario, el código @c HRESULT.
 */
HRESULT
Buffer::init(Device& device, unsigned int ByteWidth) {
	if (!device.getDevice()) {
		ERROR("ShaderProgram", "init", "Device is null.");
		return E_POINTER;
	}
	if (ByteWidth == 0) {
		ERROR("Buffer", "init", "ByteWidth is zero");
		return E_INVALIDARG;
	}
	m_stride = ByteWidth;

	D3D11_BUFFER_DESC desc = {};
	desc.Usage = D3D11_USAGE_DEFAULT;
	desc.ByteWidth = ByteWidth;
	desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	m_bindFlag = desc.BindFlags;

	return createBuffer(device, desc, nullptr);
}

/**
 * @brief Actualiza el contenido del buffer mediante @c UpdateSubresource.
 * @param deviceContext Contexto desde el que se realiza la actualización (el método actual
 *                      utiliza directamente el contexto almacenado en este objeto).
 * @param pDstResource Recurso de destino recibido por la API.
 * @param DstSubresource Índice del subrecurso.
 * @param pDstBox Región que se actualizará; @c nullptr indica el recurso completo.
 * @param pSrcData Datos de origen.
 * @param SrcRowPitch Paso de fila en bytes.
 * @param SrcDepthPitch Paso de profundidad en bytes.
 * @note La implementación utiliza @c m_buffer como destino e ignora @p pDstResource.
 */
void
Buffer::update(DeviceContext& deviceContext,
	ID3D11Resource* pDstResource,
	unsigned int DstSubresource,
	const D3D11_BOX* pDstBox,
	const void* pSrcData,
	unsigned int SrcRowPitch,
	unsigned int SrcDepthPitch) {
	if (!m_buffer) {
		ERROR("ShaderProgram", "update", "m_buffer is null.");
		return;
	}
	if (!pSrcData) {
		ERROR("ShaderProgram", "update", "pSrcData is null.");
		return;
	}

	deviceContext.getDeviceContext()->UpdateSubresource(m_buffer,
		DstSubresource,
		pDstBox,
		pSrcData,
		SrcRowPitch,
		SrcDepthPitch);
}

/**
 * @brief Enlaza el buffer a la etapa correspondiente del pipeline.
 * @param deviceContext Contexto inmediato que recibirá el enlace.
 * @param StartSlot Slot inicial.
 * @param NumBuffers Cantidad de buffers a enlazar.
 * @param setPixelShader Indica si un constant buffer también debe enlazarse al Pixel Shader.
 * @param format Formato de índices cuando se enlaza un index buffer.
 */
void
Buffer::render(DeviceContext& deviceContext,
	unsigned int StartSlot,
	unsigned int NumBuffers,
	bool setPixelShader,
	DXGI_FORMAT format) {
	if (!deviceContext.getDeviceContext()) {
		ERROR("RenderTargetView", "render", "DeviceContext is nullptr.");
		return;
	}
	if (!m_buffer) {
		ERROR("Buffer", "render", "m_buffer is null.");
		return;
	}

	switch (m_bindFlag) {
	case D3D11_BIND_VERTEX_BUFFER:
		deviceContext.getDeviceContext()->IASetVertexBuffers(StartSlot, NumBuffers, &m_buffer, &m_stride, &m_offset);
		break;
	case D3D11_BIND_CONSTANT_BUFFER:
		deviceContext.getDeviceContext()->VSSetConstantBuffers(StartSlot, NumBuffers, &m_buffer);
		if (setPixelShader) {
			deviceContext.getDeviceContext()->PSSetConstantBuffers(StartSlot, NumBuffers, &m_buffer);
		}
		break;
	case D3D11_BIND_INDEX_BUFFER:
		deviceContext.getDeviceContext()->IASetIndexBuffer(m_buffer, format, m_offset);
		break;
	default:
		ERROR("Buffer", "render", "Unsupported BindFlag");
		break;
	}
}

/** @brief Libera el recurso COM almacenado en @c m_buffer. */
void
Buffer::destroy() {
	SAFE_RELEASE(m_buffer);
}

/**
 * @brief Crea el recurso D3D11 usando un descriptor y datos iniciales opcionales.
 * @param device Dispositivo que creará el recurso.
 * @param desc Descriptor del buffer.
 * @param initData Datos iniciales; puede ser @c nullptr.
 * @return @c S_OK si la creación fue exitosa; en otro caso, el código @c HRESULT.
 */
HRESULT
Buffer::createBuffer(Device& device,
	D3D11_BUFFER_DESC& desc,
	D3D11_SUBRESOURCE_DATA* initData) {
	if (!device.getDevice()) {
		ERROR("Buffer", "createBuffer", "Device is nullptr");
		return E_POINTER;
	}

	HRESULT hr = device.getDevice()->CreateBuffer(&desc, initData, &m_buffer);
	if (FAILED(hr)) {
		ERROR("Buffer", "createBuffer", "Failed to create buffer");
		return hr;
	}
	return S_OK;
}
