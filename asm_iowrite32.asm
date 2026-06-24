section .text
global asm_iowrite32
extern __x86_return_thunk

asm_iowrite32:
    ;rdi = data                 ; mov ebx, dword [ebp + 0x08]
    ;rsi = iomem                ; mov ecx, dword [ebp + 0x0c]
    ;rdx = offset               ; mov edx, dword [ebp + 0x10]

    mov dword [rsi + rdx], edi

    jmp __x86_return_thunk
    int3
