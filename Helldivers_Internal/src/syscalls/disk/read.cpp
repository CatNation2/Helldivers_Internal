#include <string>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <cstring>

#include "read.h"

ntfile::ntfile()
{
    ntdll = GetCleanNTDLLFile();
    auto ntdllBytes = ntdll.data();

    dosHeader = reinterpret_cast<IMAGE_DOS_HEADER*>(ntdllBytes);
    ntHdrs = reinterpret_cast<IMAGE_NT_HEADERS64*>(ntdllBytes + dosHeader->e_lfanew);
    sections = IMAGE_FIRST_SECTION(ntHdrs);
    nSections = ntHdrs->FileHeader.NumberOfSections;

    exportDir = reinterpret_cast<IMAGE_EXPORT_DIRECTORY*>(
        ntdllBytes + RVAToOffset(ntHdrs->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress, ntHdrs, sections, nSections)
    );
    AddressOfNames = reinterpret_cast<DWORD*>(
        ntdllBytes + RVAToOffset(exportDir->AddressOfNames, ntHdrs, sections, nSections)
    );
    AddressOfFunctions = reinterpret_cast<DWORD*>(
        ntdllBytes + RVAToOffset(exportDir->AddressOfFunctions, ntHdrs, sections, nSections)
    );
    AddressOfNameOrdinals = reinterpret_cast<WORD*>(
        ntdllBytes + RVAToOffset(exportDir->AddressOfNameOrdinals, ntHdrs, sections, nSections)
    );

}

std::vector<char> ntfile::GetCleanNTDLLFile()
{
    std::string path = "C:\\Windows\\System32\\ntdll.dll";

    std::ifstream file(path, std::ios::in | std::ios::binary | std::ios::ate);
    if (!file.is_open())
        throw std::runtime_error("Failed to open ntdll");

    std::streamsize fileSize = file.tellg();
    file.seekg(0, std::ios::beg);

    std::vector<char> fileBytes(fileSize);
    if (!file.read(fileBytes.data(), fileSize))
        throw std::runtime_error("Failed to read full ntdll file");

    return fileBytes;
}

DWORD ntfile::RVAToOffset(DWORD rva,
    IMAGE_NT_HEADERS64* ntHdrs,
    IMAGE_SECTION_HEADER* sections,
    int nSections
)
{
    for (int i = 0; i < nSections; i++)
    {
        DWORD start = sections[i].VirtualAddress;
        DWORD end = start + sections[i].Misc.VirtualSize;
        if (rva >= start && rva < end)
        {
            DWORD delta = rva - start; 
            return sections[i].PointerToRawData + delta;
        }
    }
    return 0;
}

DWORD ntfile::ExtractNTAPI(const char* name)
{
    auto bytes = ntdll.data();

    for (DWORD i = 0; i < exportDir->NumberOfNames; i++)
    {
        const char* functionName = reinterpret_cast<const char*>(
            bytes + RVAToOffset(AddressOfNames[i], ntHdrs, sections, nSections)
        );

        WORD ordinal = AddressOfNameOrdinals[i];
        DWORD functionRVA = AddressOfFunctions[ordinal];
   
        if (strcmp(name, functionName) == 0)
        {
            DWORD SyscallID = GetSyscallID(functionRVA);

            return(SyscallID);
        }  
    }
    throw std::runtime_error("Failed To Extract Api");
}

DWORD ntfile::GetSyscallID(DWORD functionRVA)
{
    auto bytes = ntdll.data();
    PBYTE pNTAPIbytes = reinterpret_cast<PBYTE>(
        bytes + RVAToOffset(functionRVA, ntHdrs, sections, nSections)
    );
    
    if (pNTAPIbytes[0] == 0x4C &&
        pNTAPIbytes[1] == 0x8B &&
        pNTAPIbytes[2] == 0xD1 &&
        pNTAPIbytes[3] == 0xB8  )
    {
        DWORD ssn = pNTAPIbytes[4];
        return ssn;
    }
    throw std::runtime_error("Failed To Extract SyscallID");
}