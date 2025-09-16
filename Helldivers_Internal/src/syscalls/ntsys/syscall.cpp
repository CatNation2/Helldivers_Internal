#include "syscall.h"

DWORD Syscall::GetSSN(const char* NTAPI_name)
{
	DWORD ssn = 0;

	try
	{	
		ssn = NT.ExtractNTAPI(NTAPI_name);
	}
	catch (const std::exception& error)
	{
		std::cout << "GetSSN failed" << std::endl;
	}

	return ssn;
}
