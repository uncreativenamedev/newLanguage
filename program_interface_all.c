#include "functionInterface.h"

void te_program_interface_run(struct te_Program* program) {
#if TE_RENDERER_2D_SOFTWARE == TE_RENDERER_2D_SOFTWARE_WINAPI
	te_window_interface_setup(program);
#endif
	//if (program->errorValue == TE_ERROR_NONE)
		//setup menuBase, and more following
	if (program->errorValue == TE_ERROR_NONE) {
		te_window_interface_run(program);
	}
	te_program_implementation_all_writeErrorToFile(program);
}