#include "syscall.h"

DWORD Syscall::GetSSN(const char* NTAPI_name)
{
	DWORD ssn = NT.ExtractNTAPI(NTAPI_name);
	return ssn;
}
