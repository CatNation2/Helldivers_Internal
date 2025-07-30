#pragma once
#include <Windows.h>
#include "ntsys/syscall.h"

#ifdef __cplusplus
extern "C" {
#endif

    // NTSTATUS is already defined in <winnt.h>, but you can ensure it:
#ifndef NT_SUCCESS
#define NT_SUCCESS(Status) (((NTSTATUS)(Status)) >= 0)
#endif
        typedef enum _MEMORY_INFORMATION_CLASS {
            MemoryBasicInformation,              // 0
            MemoryWorkingSetInformation,         // 1
            MemoryMappedFilenameInformation,     // 2
            MemoryRegionInformation,             // 3
            MemoryWorkingSetExInformation        // 4
        } MEMORY_INFORMATION_CLASS, *PMEMORY_INFORMATION_CLASS;


        typedef NTSTATUS(NTAPI* pNtQuerySystemTime)(
            PLARGE_INTEGER SystemTime
            );

        typedef NTSTATUS(NTAPI* pNtProtectVirtualMemory)(
            HANDLE ProcessHandle,
            PVOID* BaseAddress,
            PSIZE_T RegionSize,
            ULONG NewProtect,
            PULONG OldProtect
            );

        typedef NTSTATUS(NTAPI* pNtWriteVirtualMemory)(
            HANDLE ProcessHandle,
            PVOID BaseAddress,
            PVOID Buffer,
            SIZE_T BufferSize,
            PSIZE_T NumberOfBytesWritten
            );

        typedef NTSTATUS(NTAPI* pNtAllocateVirtualMemory)(
            HANDLE ProcessHandle,
            PVOID* BaseAddress,
            ULONG_PTR ZeroBits,
            PSIZE_T RegionSize,
            ULONG AllocationType,
            ULONG Protect
            );

        typedef NTSTATUS(NTAPI* pNtCreateThreadEx)(
            PHANDLE ThreadHandle,
            ACCESS_MASK DesiredAccess,
            PVOID ObjectAttributes,
            HANDLE ProcessHandle,
            PVOID StartRoutine,
            PVOID Argument,
            ULONG CreateFlags,
            SIZE_T ZeroBits,
            SIZE_T StackSize,
            SIZE_T MaximumStackSize,
            PVOID AttributeList
            );

        typedef NTSTATUS(NTAPI* pNtQueryVirtualMemory)(
            HANDLE ProcessHandle,
            PVOID BaseAddress,
            MEMORY_INFORMATION_CLASS MemoryInformationClass,
            PVOID MemoryInformation,
            SIZE_T MemoryInformationLength,
            PSIZE_T ReturnLength
            );

        typedef NTSTATUS(NTAPI* pNtFreeVirtualMemory)(
            HANDLE ProcessHandle,
            PVOID* BaseAddress,
            PSIZE_T RegionSize,
            ULONG FreeType
            );

#ifdef __cplusplus
    }
#endif

extern pNtCreateThreadEx        NtCreateThreadEx;
extern pNtProtectVirtualMemory  NtProtectVirtualMemory;
extern pNtWriteVirtualMemory    NtWriteVirtualMemory;
extern pNtAllocateVirtualMemory NtAllocateVirtualMemory;
extern pNtQueryVirtualMemory    NtQueryVirtualMemory;
extern pNtFreeVirtualMemory     NtFreeVirtualMemory;



