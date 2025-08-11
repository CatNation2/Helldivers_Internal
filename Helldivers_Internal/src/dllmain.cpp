#include <windows.h>
#include <iostream>
#include <subauth.h>

#include "entry.h"
#include "syscalls/ntapi.h"

pNtCreateThreadEx NtCreateThreadEx = syscall.Bind<pNtCreateThreadEx>("NtCreateThreadEx");

BOOL APIENTRY DllMain( HMODULE hModule, DWORD  ul_reason_for_call, LPVOID lpReserved)
{
    HANDLE hThread;
    HANDLE hProcess = GetCurrentProcess();

    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
        NtCreateThreadEx(&hThread,
            THREAD_ALL_ACCESS,
            NULL,
            hProcess,
            &entry,
            hModule,
            0,
            0, 0, 0,
            NULL
        );

        if (hThread)
            CloseHandle(hThread);
    }
    return TRUE;
}

