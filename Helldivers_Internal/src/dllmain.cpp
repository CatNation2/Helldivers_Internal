#include <windows.h>
#include <iostream>
#include <subauth.h>

#include "entry.h"

typedef struct _OBJECT_ATTRIBUTES {
    ULONG           Length;
    HANDLE          RootDirectory;
    PUNICODE_STRING ObjectName;
    ULONG           Attributes;
    PVOID           SecurityDescriptor;
    PVOID           SecurityQualityOfService;
} OBJECT_ATTRIBUTES, *POBJECT_ATTRIBUTES;

typedef NTSTATUS(NTAPI* NtCreateThreadEx_t)(
    OUT PHANDLE ThreadHandle,
    IN ACCESS_MASK DesiredAccess,
    IN POBJECT_ATTRIBUTES ObjectAttributes OPTIONAL,
    IN HANDLE ProcessHandle,
    IN PVOID StartRoutine,
    IN PVOID Argument OPTIONAL,
    IN ULONG CreateFlags,
    IN SIZE_T ZeroBits,
    IN SIZE_T StackReserve,
    IN SIZE_T StackCommit,
    IN PVOID AttributeList OPTIONAL
    );


NtCreateThreadEx_t NtCreateThreadEx = (NtCreateThreadEx_t)GetProcAddress(
    GetModuleHandle("ntdll.dll"),
    "NtCreateThreadEx"
);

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

