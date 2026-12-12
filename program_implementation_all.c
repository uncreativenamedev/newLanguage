#include "program_implementation_all.h"

void te_program_implementation_all_writeErrorToFile(struct te_Program* program) {
	program->path.inner[0] = 'l';
	program->path.inner[1] = 'o';
	program->path.inner[2] = 'g';
	program->path.inner[3] = '.';
	program->path.inner[4] = 'e';
	program->path.inner[5] = 'r';
	program->path.inner[6] = 'r';
	program->path.inner[7] = 0;
	program->path.inner[8] = 'w';
	program->path.inner[9] = 'b';
	program->path.inner[10] = 0;
#if TE_OPERATING_SYSTEM == TE_OPERATING_SYSTEM_WINDOWS
	FILE* writeError = _wfopen((wchar_t*)&program->path.inner[0], (wchar_t*)&program->path.inner[8]);
#endif
	fwrite((void*)&program->errorValue, sizeof(int), 1, writeError);
	fclose(writeError);
}