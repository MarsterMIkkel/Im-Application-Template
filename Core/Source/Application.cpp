// Include associated header
#include "Application.h"

// Include Standard Libraries

// Include Custom Modules

// Include Window essential modules
#include <External/imgui_internal.h>
#include <External/imgui_impl_glfw.h>
#include <External/imgui_impl_opengl3.h>
#include <GLFW/glfw3.h>
#include <GLFW/glfw3native.h>
#include <stdio.h>
#include <stdexcept>
#include <glad/glad.h>

// Globals
ImApp::ImApplication* g_ApplicationInstancePtr = nullptr;

// Namespace
namespace helper {
	static bool call_func(std::function<void()> callback) noexcept {
		if (!callback)
			return false;
		
		callback();
		return true;
	}
}

namespace glfw {
	static void glfw_error_callback(std::int32_t error, const char* desc) noexcept {
		Util::Logger::Error(desc);
		throw std::logic_error("Internal: GLFW Error - Terminated");
	}
}

namespace imgui {
	static void im_gui_draw_application(ImApp::ImApplication* app) noexcept {

	}

	static void SetupImGuiContext() {
		IMGUI_CHECKVERSION();
		ImGui::CreateContext();
		ImGuiIO& io = ImGui::GetIO(); (void)io;
		io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
		io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls
	}

	static void imgui_setup_style() {
		ImGuiStyle* style = &ImGui::GetStyle();
		ImVec4* colors = style->Colors;

		// Optional style vars to match the screenshot closely
		style->WindowRounding = 2.0f;
		style->ChildRounding = 2.0f;
		style->FrameRounding = 2.0f;
		style->PopupRounding = 2.0f;
		style->ScrollbarRounding = 2.0f;
		style->GrabRounding = 2.0f;
		style->TabRounding = 2.0f;
			 
		style->WindowPadding = ImVec2(8, 8);
		style->FramePadding = ImVec2(6, 4);
		style->ItemSpacing = ImVec2(8, 6);
		style->ItemInnerSpacing = ImVec2(6, 4);
		style->IndentSpacing = 20.0f;
		style->ScrollbarSize = 14.0f;

		// Text
		colors[ImGuiCol_Text] = ImVec4(0.90f, 0.90f, 0.90f, 1.00f);
		colors[ImGuiCol_TextDisabled] = ImVec4(0.55f, 0.55f, 0.55f, 1.00f);

		// Window / Panels
		colors[ImGuiCol_WindowBg] = ImVec4(0.08f, 0.08f, 0.08f, 1.00f);
		colors[ImGuiCol_ChildBg] = ImVec4(0.10f, 0.10f, 0.10f, 1.00f);
		colors[ImGuiCol_PopupBg] = ImVec4(0.10f, 0.10f, 0.10f, 0.98f);

		// Borders
		colors[ImGuiCol_Border] = ImVec4(0.20f, 0.20f, 0.20f, 0.65f);
		colors[ImGuiCol_BorderShadow] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);

		// Frames / Inputs
		colors[ImGuiCol_FrameBg] = ImVec4(0.16f, 0.16f, 0.16f, 1.00f);
		colors[ImGuiCol_FrameBgHovered] = ImVec4(0.22f, 0.22f, 0.22f, 1.00f);
		colors[ImGuiCol_FrameBgActive] = ImVec4(0.26f, 0.26f, 0.26f, 1.00f);

		// Title bars
		colors[ImGuiCol_TitleBg] = ImVec4(0.10f, 0.10f, 0.10f, 1.00f);
		colors[ImGuiCol_TitleBgActive] = ImVec4(0.12f, 0.12f, 0.12f, 1.00f);
		colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.08f, 0.08f, 0.08f, 1.00f);

		// Headers / Collapsing headers
		colors[ImGuiCol_Header] = ImVec4(0.18f, 0.18f, 0.18f, 1.00f);
		colors[ImGuiCol_HeaderHovered] = ImVec4(0.24f, 0.24f, 0.24f, 1.00f);
		colors[ImGuiCol_HeaderActive] = ImVec4(0.28f, 0.28f, 0.28f, 1.00f);

		// Buttons
		colors[ImGuiCol_Button] = ImVec4(0.18f, 0.18f, 0.18f, 1.00f);
		colors[ImGuiCol_ButtonHovered] = ImVec4(0.24f, 0.24f, 0.24f, 1.00f);
		colors[ImGuiCol_ButtonActive] = ImVec4(0.30f, 0.30f, 0.30f, 1.00f);

		// Scrollbar
		colors[ImGuiCol_ScrollbarBg] = ImVec4(0.06f, 0.06f, 0.06f, 1.00f);
		colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.22f, 0.22f, 0.22f, 1.00f);
		colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.30f, 0.30f, 0.30f, 1.00f);
		colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.36f, 0.36f, 0.36f, 1.00f);

		// Checkboxes / Sliders
		colors[ImGuiCol_CheckMark] = ImVec4(0.82f, 0.82f, 0.82f, 1.00f);
		colors[ImGuiCol_SliderGrab] = ImVec4(0.55f, 0.55f, 0.55f, 1.00f);
		colors[ImGuiCol_SliderGrabActive] = ImVec4(0.72f, 0.72f, 0.72f, 1.00f);

		// Selection
		colors[ImGuiCol_TextSelectedBg] = ImVec4(0.28f, 0.28f, 0.28f, 0.35f);

		// Tabs
		colors[ImGuiCol_Tab] = ImVec4(0.12f, 0.12f, 0.12f, 1.00f);
		colors[ImGuiCol_TabHovered] = ImVec4(0.20f, 0.20f, 0.20f, 1.00f);
		colors[ImGuiCol_TabSelected] = ImVec4(0.24f, 0.24f, 0.24f, 1.00f);
		colors[ImGuiCol_TabDimmed] = ImVec4(0.10f, 0.10f, 0.10f, 1.00f);
		colors[ImGuiCol_TabDimmedSelected] = ImVec4(0.15f, 0.15f, 0.15f, 1.00f);

		// Tables
		colors[ImGuiCol_TableHeaderBg] = ImVec4(0.14f, 0.14f, 0.14f, 1.00f);
		colors[ImGuiCol_TableRowBgAlt] = ImVec4(1.00f, 1.00f, 1.00f, 0.02f);
		colors[ImGuiCol_TableBorderLight] = ImVec4(0.18f, 0.18f, 0.18f, 0.60f);
		colors[ImGuiCol_TableBorderStrong] = ImVec4(0.22f, 0.22f, 0.22f, 0.80f);

		// Misc
		colors[ImGuiCol_Separator] = ImVec4(0.18f, 0.18f, 0.18f, 0.60f);
		colors[ImGuiCol_ResizeGrip] = ImVec4(0.22f, 0.22f, 0.22f, 0.35f);
		colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.30f, 0.30f, 0.30f, 0.70f);
		colors[ImGuiCol_ResizeGripActive] = ImVec4(0.36f, 0.36f, 0.36f, 0.90f);

		//ImGui::StyleColorsDark();
	}

	static void SetupImGuiStyle(float main_scale) {
		imgui::imgui_setup_style();
		//ImGui::StyleColorsDark();

		// Setup scaling
		ImGuiStyle& style = ImGui::GetStyle();
		style.ScaleAllSizes(main_scale);        // Bake a fixed style scale. (until we have a solution for dynamic style scaling, changing this requires resetting Style + calling this again)
		style.FontScaleDpi = main_scale;        // Set initial font scale. (in docking branch: using io.ConfigDpiScaleFonts=true automatically overrides this for every window depending on the current monitor)
	}
}

namespace ImApp {
	// Constructor for ImApplication
	ImApplication::ImApplication() noexcept {
		g_ApplicationInstancePtr = this;
	}
	ImApplication::~ImApplication() noexcept {
		g_ApplicationInstancePtr = nullptr;
	}

	// Initialse the application using ImGui's glfw & opengl 3.0 implementation; 
	Util::ErrorCode ImApplication::Init(const char* application_name, int width, int height) {
		glfwSetErrorCallback(glfw::glfw_error_callback);
		
		// Init GLFW
		Util::Logger::PrintLn("ImApp", "[ImApplication] - Initialising GLFW", Util::LogType::INFO);
		if (!glfwInit()) {
			Util::ERROR("Failed to initialise GLFW");
			helper::call_func(m_ErrorCallback);
		}

		// Set Window Hints
		Util::Logger::PrintLn("ImApp", "[ImApplication] - Setting GLFW version & hints", Util::LogType::LOG);
		const char* glsl_version = "#version 130";
		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
		glfwWindowHint(GLFW_DECORATED, GLFW_TRUE);


		this->m_WindowInstance.SetWindowTitle("ImGui - Renpy Node Tool");
		GLFWwindow* window = glfwCreateWindow((int)1280, (int)740, this->m_WindowInstance.GetWindowTitle(), nullptr, nullptr);
		if (window == nullptr)
			return Util::ERROR("Failed to create glfw window");
		glfwMakeContextCurrent(window);
		this->m_WindowInstance.SetGLFWwindowPtr(window);

		/* Load GLAD; */
		gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

		/* Enable VSYNC; */
		glfwSwapInterval(1);

		/* Set icon; */
		//glfw::glfw_set_window_icon(window);

		/* ImGui setup; */
		Util::Logger::PrintLn("ImApp", "[ImApplication] - Setting up ImGui Context and Style");
		imgui::SetupImGuiContext();
		imgui::SetupImGuiStyle(1);

		/* Setup Platform / Renderer backends */
		Util::Logger::PrintLn("ImApp", "[ImApplication] - Setting up platform / renderer backends");
		ImGui_ImplGlfw_InitForOpenGL(window, true);
		ImGui_ImplOpenGL3_Init(glsl_version);

		/* Register all init-dependant processes via callback; */
		Util::Logger::PrintLn("ImApp", "[ImApplication] - Registering init-dependant processes via callback");
		helper::call_func(m_ProcessRegistrationCallback);

		/* Set window state; */
		Util::Logger::PrintLn("ImApp", "[ImApplication] - Finished initialisation", Util::LogType::INFO);
		return SUCCESS;
	}

	// Shutdown & cleanup application;
	void ImApplication::Stop() {
		/* Ensure glfw window isnt already closed; */
		GLFWwindow* windowPtr = this->m_WindowInstance.GetGLFWwindowPtr();
		if (!glfwWindowShouldClose(windowPtr))
			return;

		Util::Logger::PrintLn("ImApp", "[ImApplication] - Closing application...", Util::LogType::INFO);

		/* Clean up ImGui; */
		Util::Logger::PrintLn("ImApp", "[ImApplication] - Shutting down ImGui...");
		ImGui_ImplOpenGL3_Shutdown();
		ImGui_ImplGlfw_Shutdown();
		ImGui::DestroyContext();

		/* Clean up glfw window; */
		Util::Logger::PrintLn("ImApp", "[ImApplication] - Destroying glfw window object...");
		glfwDestroyWindow(windowPtr);
		glfwTerminate();

		/* Set window state; */
		Util::Logger::PrintLn("ImApp", "[ImApplication] - Done closing application!", Util::LogType::INFO);
	}

	// Request the application to close next frame;
	void ImApplication::Close() {
		/* Ensure glfw window isnt already closed; */
		GLFWwindow* windowPtr = this->m_WindowInstance.GetGLFWwindowPtr();
		glfwSetWindowShouldClose(windowPtr, true);

		Util::Logger::PrintLn("ImApp", "[ImApplication] - Stop of application was requested", Util::LogType::WARNING);
	}

	// Run the application;
	Util::ErrorCode ImApplication::Run() {
		GLFWwindow* windowPtr = this->m_WindowInstance.GetGLFWwindowPtr();

		Util::Logger::PrintLn("ImApp", "[ImApplication] - Started Main Thread", Util::LogType::LOG);

		// Main thread
		while (!glfwWindowShouldClose(windowPtr)) {
			// New Frame Setup
			{
				// Let glfw handle events
				glfwPollEvents();
				if (glfwGetWindowAttrib(windowPtr, GLFW_ICONIFIED) != 0)
				{
					// Sleep
					ImGui_ImplGlfw_Sleep(10);
					continue;
				}

				// Start new ImGui frame
				ImGui_ImplOpenGL3_NewFrame();
				ImGui_ImplGlfw_NewFrame();
				ImGui::NewFrame();
			}

			// Run processes
			ApplicationProcessManager& processManager = this->GetProcessManager();
			processManager.UpdateProcesses();

			// Drawing
			std::int32_t width;
			std::int32_t height;
			glfwGetWindowSize(windowPtr, &width, &height);
			ImGui::SetNextWindowPos(ImVec2{ 0, 0 });
			ImGui::SetNextWindowSize(ImVec2{ static_cast<float>(width), static_cast<float>(height) });
			ImGui::Begin(
				"APP_REGION", 
				nullptr, 
				ImGuiWindowFlags_NoCollapse |
				ImGuiWindowFlags_NoResize |
				ImGuiWindowFlags_NoSavedSettings |
				ImGuiWindowFlags_NoTitleBar |
				ImGuiWindowFlags_MenuBar
			);
			if (ImGui::BeginMenuBar()) {
				helper::call_func(m_DrawMenuCallback);
				ImGui::EndMenuBar();
			}
			helper::call_func(m_DrawCallback);
			ImGui::End();

			// End frame
			{
				ImVec4 clear_color = { 0.15f, 0.15f, 0.15f, 1.0f };

				// Render ImGui drawlist
				ImGui::Render();
				int display_w, display_h;
				glfwGetFramebufferSize(windowPtr, &display_w, &display_h);
				glViewport(0, 0, display_w, display_h);
				glClearColor(clear_color.x, clear_color.y, clear_color.z, clear_color.w);
				glClear(GL_COLOR_BUFFER_BIT);
				ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

				// Swap the back buffers
				glfwSwapBuffers(windowPtr);
			}
		}

		Util::Logger::PrintLn("ImApp", "[ImApplication] - Stopped Main Thread", Util::LogType::LOG);

		return SUCCESS;
	}

	// Callbacks;
	void ImApplication::SetDrawMenuCallback(std::function<void()> callback) noexcept {
		m_DrawMenuCallback = callback;
	}
	void ImApplication::SetDrawRegionCallback(std::function<void()> callback) noexcept {
		m_DrawCallback = callback;
	}
	void ImApplication::SetErrorCallback(std::function<void()> callback) noexcept {
		m_ErrorCallback = callback;
	}
	void ImApplication::SetProcessRegistrationCallback(std::function<void()> callback) noexcept {
		m_ProcessRegistrationCallback = callback;

		if (this->m_WindowInstance.GetGLFWwindowPtr())
			throw std::runtime_error("SetProcessRegistrationCallback must be called before Process::ImApplication::Init()");
	}

	// Fetch
	ImApplication& ImApplication::Get() noexcept {
		if (!g_ApplicationInstancePtr)
			Util::Logger::Error("Failed to get ImApplication. Have you remembered to create and define a ImApplication object?");

		return *g_ApplicationInstancePtr;
	}

	// Set
	void ImApplication::SetApplicationTargetFPS(const std::uint32_t targetFps) const noexcept {
		/// TODO
	}
}