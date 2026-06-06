#ifndef CUSTOM_HEADER_Process
#define CUSTOM_HEADER_Process 

/* ----- Standard Required Modules ----- */
#include <concepts>
#include <vector>
#include <memory>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <type_traits>

/* ----- Custom Required Modules ----- */
#include "logger.h"

/* ----- Namespace Implementation ----- */
namespace ImApp {
	static constexpr std::uint32_t INVALID_PROCESS_ID =
		std::numeric_limits<std::uint32_t>::max();

	// Create Process Interface
	struct iProcess {
		virtual ~iProcess() = default;

	private:
		virtual void Init() = 0;
		virtual void Update() = 0;
		virtual void Shutdown() = 0;

		friend class ApplicationProcessManager;
	};

	// Safe guarded process handle
	struct ProcessHandle {
	private:
		// Keep track of pointer
		iProcess* m_ProcessInstancePtr{ nullptr };
		bool m_Cached{ false };

		friend class ApplicationProcessManager;
	public:
		ProcessHandle() = default;
		~ProcessHandle() = default;

		// Disable copying
		ProcessHandle(const ProcessHandle&) = delete;
		ProcessHandle& operator=(const ProcessHandle&) = delete;

		// Optional: allow moving
		ProcessHandle(ProcessHandle&&) noexcept = default;
		ProcessHandle& operator=(ProcessHandle&&) noexcept = default;

		// Operators
		operator bool() const noexcept {
			return m_Cached;
		}

		// Safe gateway
		iProcess* Get() const {
			if (m_Cached)
				return m_ProcessInstancePtr;

			throw std::runtime_error(
				"Pointer to instance was nullptr, perhaps you detached the process?"
			);
		}

		// Allow easy pointer-like dereferencing
		iProcess& operator*() const { return *Get(); }
		iProcess* operator->() const { return Get(); }
	};

	// Forward declare ImApplication to Allow ApplicationProcessManager to friend it
	class ImApplication;

	// Manages processes and a child of Application
	class ApplicationProcessManager {
	private:
		std::vector<std::unique_ptr<iProcess>> m_ActiveProcesses;

		// Increment id every time function is called 
		const std::uint32_t FetchNextId() const {
			static std::uint32_t id;
			return id++;
		}
		// Create function for each type and call FetchNextId once to get uniqe type id starting from zero
		template<typename T> requires std::is_base_of_v<iProcess, T>
		std::uint32_t GetStaticTypeId() const {
			static std::uint32_t id{ INVALID_PROCESS_ID };
			if (id != INVALID_PROCESS_ID)
				return id;

			id = FetchNextId();
			return id;
		}

		// Create process handle & return it
		template<typename T> requires std::is_base_of_v<iProcess, T>
		ProcessHandle& CreateProcessHandle(const std::uint32_t id) noexcept {
			static ProcessHandle handle;
			handle.m_ProcessInstancePtr = m_ActiveProcesses[id].get();
			handle.m_Cached = m_ActiveProcesses[id].get() != nullptr;

			return handle;
		}

		// Update every process
		void UpdateProcesses() const noexcept {
			for (auto& process : m_ActiveProcesses)
				process->Update();
		}

		friend class ImApplication;
	public:
		ApplicationProcessManager() = default;
		~ApplicationProcessManager() {
			Util::Logger::PrintLn("APM", "[Application Process Manager] - RAII Cleanup, shutting down all running processes...", Util::LogType::WARNING);

			// If application process manager gets closed, shutdown all processes, not already shutdown
			for (auto& process : m_ActiveProcesses) {
				if (!process)
					continue;

				process->Shutdown();
				process.reset();
			}
		};

		template<typename T> requires std::is_base_of_v<iProcess, T>
		ProcessHandle& AttachProcess() {
			// Create uniqe id
			static std::uint32_t id = GetStaticTypeId<T>();

			// Ensure slot exists
			if (id >= m_ActiveProcesses.size())
				m_ActiveProcesses.resize(static_cast<size_t>(id + 1));

			// Prevent double attach
			if (m_ActiveProcesses[id])
				throw std::runtime_error("Process already attached.");

			// Reuse permanent slot
			m_ActiveProcesses[id] = std::make_unique<T>();
			m_ActiveProcesses[id]->Init();

			// Create and return handle
			return CreateProcessHandle<T>(id);
		}

		template<typename T> requires std::is_base_of_v<iProcess, T>
		void DetachProcess() {
			// Create uniqe type id
			static std::uint32_t id = GetStaticTypeId<T>();
			if (id >= m_ActiveProcesses.size())
				throw std::out_of_range("ID in DetachProcess was out of range! Perhaps you forgot to Attach the process type first?");
			
			// Ensure process hasnt already been detached
			if (!m_ActiveProcesses[id])
				throw std::runtime_error("Process not attached");

			// Shutdown & Delete process
			m_ActiveProcesses[id]->Shutdown();
			m_ActiveProcesses[id].reset();

			// Update the process handle
			ImApp::ProcessHandle& handle = CreateProcessHandle<T>(id);
			handle.m_Cached = false;
			handle.m_ProcessInstancePtr = nullptr;
		}

		template<typename T> requires std::is_base_of_v<iProcess, T>
		ProcessHandle& FetchProcess() {
			static std::uint32_t id = GetStaticTypeId<T>();
			if (id >= m_ActiveProcesses.size())
				throw std::out_of_range("ID in FetchProcess was out of range! Perhaps you forgot to Attach the process type first?");

			return CreateProcessHandle<T>(id);
		}
	};
}

#endif