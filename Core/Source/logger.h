#ifndef CUSTOM_HEADER_logger
#define CUSTOM_HEADER_logger 

/* ----- Standard Required Modules ----- */
#include <iostream>
#include <string>
#include "External/imgui.h"

/* ----- Custom Required Modules ----- */

/* ----- Namespace Implementation ----- */
namespace Util {
	enum class LogType {
		LOG,
		WARNING,
		ERROR,
		INFO,
		_SIZE
	};

	/* Singleton logger class; Singleton because why tf overengineer this shit; */
	class Logger {
	private:

		// Get sign from type using by index into array / jump table; 
		static const char* get_sign_from_type(const LogType type) noexcept {
			static const char* sign_table[static_cast<std::size_t>(LogType::_SIZE)] = {
				"LOG",
				"WARNING",
				"ERROR",
				"INFO",
			};

			return sign_table[static_cast<std::size_t>(type)];
		}

		// Get color from type using by index into array / jump table; 
		static ImVec4 get_color_from_type(const LogType type) noexcept {
			static ImVec4 color_table[static_cast<std::size_t>(LogType::_SIZE)] = {
				ImVec4{0.65f, 0.65f, 0.65f, 1.0f}, // LOG     - neutral gray
				ImVec4{1.00f, 0.75f, 0.15f, 1.0f}, // WARNING - warm amber/yellow
				ImVec4{1.00f, 0.25f, 0.25f, 1.0f}, // ERROR   - strong red
				ImVec4{0.35f, 0.65f, 1.00f, 1.0f}, // INFO    - clear readable blue
			};

			return color_table[static_cast<std::size_t>(type)];
		}
	public:
		// Pauses the program;
		static void Pause() noexcept {
			std::cin.get();
		}

		// Prints a new line; 
		static void PrintLn(const char* header, const char* msg, const LogType type = LogType::LOG) noexcept {
			auto sign = get_sign_from_type(type);
			auto color = get_color_from_type(type);

			// Convert float colors (0.0-1.0) to RGB (0-255)
			int r = static_cast<int>(color.x * 255.0f);
			int g = static_cast<int>(color.y * 255.0f);
			int b = static_cast<int>(color.z * 255.0f);

			std::cout
				<< "\033[38;2;"
				<< r << ";"
				<< g << ";"
				<< b << "m"
				<< "[" << sign << "] "
				<< "(" << header << ") "
				<< msg
				<< "\033[0m"
				<< std::endl;
		}

		// Prints an error message;
		static void Error(const char* msg) noexcept {
			PrintLn("PAUSED", msg, LogType::ERROR);
			Logger::Pause();
		}
	};
}

#endif