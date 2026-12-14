#pragma once
#include "defineUniversal.h"

#if TE_OPERATING_SYSTEM == TE_OPERATING_SYSTEM_WINDOWS
struct te_Input {
	uint8_t inner[TE_INPUT_LENGTH]; //only used for inputs in key combinations or toggles
};
#elif TE_OPERATING_SYSTEM == TE_OPERATING_SYSTEM_LINUX
struct te_Input {

};
#endif