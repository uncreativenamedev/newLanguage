#pragma once
#include "defineUniversal.h"
#if TE_OPERATING_SYSTEM == TE_OPERATING_SYSTEM_WINDOWS

struct te_OperatingSystem {
	HINSTANCE programHandle;
};
#endif