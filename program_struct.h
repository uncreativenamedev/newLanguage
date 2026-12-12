#pragma once
#include "defineUniversal.h"
#include "window_struct.h"
#include "input_struct.h"
#include "operatingSystem_struct.h"
#include "path_struct.h"

struct te_Program {
	struct te_Window window;
	struct te_Input input;
	struct te_OperatingSystem operatingSystem;
	struct te_Path path;
	int errorValue;
};