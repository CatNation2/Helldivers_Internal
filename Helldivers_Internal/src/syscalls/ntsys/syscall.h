#pragma once
#include <iostream>
#include <Windows.h>
#include <exception>

#include "../disk/read.h"

extern "C" DWORD SSN;
extern "C" NTSTATUS SyscallStub;

class Syscall
{
public:
    DWORD GetSSN(const char* NTAPI_name);


    template<typename T>
    T Bind(const char* name)
    {
        SSN = GetSSN(name);
        return reinterpret_cast<T>(&SyscallStub);
    }
}inline syscall;
