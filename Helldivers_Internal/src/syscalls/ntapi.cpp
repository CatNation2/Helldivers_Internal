#include "ntapi.h"

pNtCreateThreadEx			NtCreateThreadEx		= syscall.Bind<pNtCreateThreadEx>		("NtCreateThreadEx");
pNtProtectVirtualMemory		NtProtectVirtualMemory	= syscall.Bind<pNtProtectVirtualMemory>	("NtProtectVirtualMemory");
pNtWriteVirtualMemory		NtWriteVirtualMemory	= syscall.Bind<pNtWriteVirtualMemory>	("NtWriteVirtualMemory");
pNtAllocateVirtualMemory	NtAllocateVirtualMemory = syscall.Bind<pNtAllocateVirtualMemory>("NtAllocateVirtualMemory");
pNtQueryVirtualMemory		NtQueryVirtualMemory	= syscall.Bind<pNtQueryVirtualMemory>	("NtQueryVirtualMemory");
pNtFreeVirtualMemory		NtFreeVirtualMemory		= syscall.Bind<pNtFreeVirtualMemory>	("NtFreeVirtualMemory");