#pragma once
#include <Windows.h>
#include <vector>

class ntfile {
public:
    ntfile(); 

    DWORD ExtractNTAPI(const char* name);
    DWORD GetSyscallID(DWORD functionRVA);

private:
    std::vector<char> GetCleanNTDLLFile();
    DWORD RVAToOffset(DWORD rva, IMAGE_NT_HEADERS64* ntHdrs, IMAGE_SECTION_HEADER* sections, int nSections);

    std::vector<char> ntdll;

    IMAGE_DOS_HEADER*       dosHeader   = nullptr;
    IMAGE_NT_HEADERS64*     ntHdrs      = nullptr;
    IMAGE_SECTION_HEADER*   sections    = nullptr;

    int                     nSections   = 0;

    IMAGE_EXPORT_DIRECTORY* exportDir               = nullptr;
    DWORD*                  AddressOfNames          = nullptr;
    DWORD*                  AddressOfFunctions      = nullptr;
    WORD*                   AddressOfNameOrdinals   = nullptr;
} inline NT;