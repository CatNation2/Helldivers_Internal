PUBLIC SyscallStub
PUBLIC SSN 

.data
SSN DWORD 0

.code 
SyscallStub proc 
	mov r10, rcx 
	mov eax, SSN
	syscall
	ret
SyscallStub endp
end