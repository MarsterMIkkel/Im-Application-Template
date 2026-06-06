#ifndef CUSTOM_HEADER_Error
#define CUSTOM_HEADER_Error 

/* ----- Standard Required Modules ----- */
#include <cstdint>

/* ----- Custom Required Modules ----- */

/* ----- Namespace Implementation ----- */
namespace Util {
#define SUCCESS 0
#define NOTSUCCESS 1
	using ErrorCode = std::uint32_t;

	extern ErrorCode ERROR(const char* msg);
	extern const char* UNPACK_ERROR(const ErrorCode code);
}

#endif