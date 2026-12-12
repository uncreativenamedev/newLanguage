#include "functionInterface.h"

#if TE_OPERATING_SYSTEM == TE_OPERATING_SYSTEM_WINDOWS
int WINAPI wWinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ PWSTR pCmdLine, _In_ int nCmdShow) {
	struct te_Program* program = malloc(sizeof(struct te_Program));
	if (program != NULL) {
		memset((void*)program, 0, sizeof(struct te_Program));
		program->errorValue = TE_ERROR_NONE;
		program->operatingSystem.programHandle = hInstance;
		te_program_interface_run(program);
		free(program);
	}
#if TE_TEST_STATUS == TE_TEST_ENABLED
	else
		return 12;
#endif
	return 0;
}
#endif