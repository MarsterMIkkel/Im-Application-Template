#ifndef IMWINDOW_APPLICATION_H
#define IMWINDOW_APPLICATION_H

// Standard Libraries
#include <functional>

// Window essential modules
#include <External/imgui.h>
#include <External/imgui_internal.h>

// Custom Modules
#include "Process.h"
#include "Error.h"
#include "logger.h"

// Forward declare
struct GLFWwindow;

// Namespace
namespace ImApp {
	
	// Data structure for ImApplication Window
	class ImAppWindow {
	private:
		const char* m_Title				= "";
		GLFWwindow* m_GLFWwindowPtr = nullptr;

		void SetWindowTitle(const char* title)						   noexcept { m_Title = title; }
		void SetGLFWwindowPtr(GLFWwindow* const windowInstancePtr) noexcept { m_GLFWwindowPtr = windowInstancePtr; }

		friend class ImApplication;
	public:
		const char* GetWindowTitle()		 const noexcept { return m_Title; }
		GLFWwindow* const GetGLFWwindowPtr() noexcept { return m_GLFWwindowPtr; }
	};

	// Data structure for application
	class ImApplication {
	private:
		// Window Data;
		ImAppWindow m_WindowInstance;
		ApplicationProcessManager m_ProcessManagerInstance;

		// Callbacks; 
		std::function<void()> m_DrawMenuCallback{ nullptr };
		std::function<void()> m_DrawCallback{nullptr};
		std::function<void()> m_ErrorCallback{nullptr};
		std::function<void()> m_ProcessRegistrationCallback{ nullptr };
	public:
		// Constructors; 
		ImApplication() noexcept;
		~ImApplication() noexcept;

		// Main API; 
		Util::ErrorCode Init(const char* application_name, int width = 1280, int height = 740);
		void Stop();
		void Close();
		Util::ErrorCode Run();

		// Callbacks;
		void SetDrawMenuCallback(std::function<void()> callback) noexcept;
		void SetDrawRegionCallback(std::function<void()> callback) noexcept;
		void SetErrorCallback(std::function<void()> callback) noexcept;
		void SetProcessRegistrationCallback(std::function<void()> callback) noexcept;

		// Fetch API;
		static ImApplication& Get() noexcept;
		const ImAppWindow& GetWindowInstanceRef() const noexcept { return m_WindowInstance; }
		ApplicationProcessManager& GetProcessManager() noexcept { return m_ProcessManagerInstance; }

		// Set API;
		void SetApplicationTargetFPS(const std::uint32_t targetFps) const noexcept; /// TODO
	};
}


#endif // !IMWINDOW_APPLICATION_H
