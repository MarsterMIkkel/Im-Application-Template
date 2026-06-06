/* ----- Include Assosciated Module ----- */
#include "Error.h"

/* ----- Standard Required Modules ----- */
#include <vector>

/* ----- Custom Required Modules ----- */

/* ----- Namespace Implementation ----- */
namespace Util {
	std::vector<const char*> g_ERROR_MSG = { "Code 0: Success" };

	ErrorCode ERROR(const char* msg) {
		g_ERROR_MSG.push_back(msg);
		return g_ERROR_MSG.size() - 1;
	}

	const char* UNPACK_ERROR(const ErrorCode code) {
		if (code >= g_ERROR_MSG.size())
			return "ErrorCode Provided Was Invalid!";

		return g_ERROR_MSG[code];
	}
}