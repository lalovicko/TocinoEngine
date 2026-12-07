/**
 * @file Window.h
 * @brief Declara la ventana Win32 que usa el Sandbox.
 */
#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <Windows.h>

 /**
  * @class Window
  * @brief Envuelve la creación, los mensajes y la destrucción de una ventana Win32.
  * @note No se puede copiar.
  */
class
	Window final {
public:
	/** @brief Constructor por defecto. No crea la ventana. */
	Window() = default;

	/** @brief Destructor. */
	~Window();

	/** @brief La copia está deshabilitada. */
	Window(const Window&) = delete;
	Window& operator=(const Window&) = delete;

	/**
		  * @brief Crea una ventana de Windows con el título y tamaño especificados.
		  * @param instance El identificador de la instancia de la aplicación.
		  * @param title El título de la ventana.
		  * @param clientWidth El ancho del área cliente de la ventana.
		  * @param clientHeight El alto del área cliente de la ventana.
		  * @return true si la ventana se creó correctamente, false en caso contrario.
	  */
	bool
		Create(HINSTANCE instance, const wchar_t* title,
			UINT clientWidth, UINT clientHeight) noexcept;

	/**
	 * @brief Muestra la ventana.
	 * @param showCommand Modo de visualización que recibe wWinMain.
	 */
	void
		Show(int showCommand) noexcept;

	/** @brief Destruye la ventana. */
	void
		Destroy() noexcept;

	/**
	 * @brief Procesa los mensajes pendientes de la ventana.
	 * @return false cuando se recibe WM_QUIT.
	 */
	bool
		ProcessMessages() noexcept;

	/**
	 * @brief Devuelve el identificador de la ventana.
	 * @return El HWND, o nullptr si no hay ventana.
	 */
	HWND
		GetHandle() const noexcept { return m_handle; }

	/**
	 * @brief Indica si la ventana está minimizada.
	 * @return true si está minimizada.
	 */
	bool
		IsMinimized() const noexcept;

private:
	/** @brief Procedimiento de ventana que atiende los mensajes de Windows. */
	static LRESULT CALLBACK
		WindowProcedure(HWND handle, UINT message,
			WPARAM wParam, LPARAM lParam);

	/** @brief Nombre de la clase de ventana registrada en Windows. */
	static constexpr const wchar_t* ClassName =
		L"NovaEngineWindow";

	/** @brief Instancia de la aplicación. */
	HINSTANCE m_instance = nullptr;
	/** @brief Identificador de la ventana. */
	HWND m_handle = nullptr;
	/** @brief Indica si la clase de ventana ya se registró. */
	bool m_classRegistered = false;
};