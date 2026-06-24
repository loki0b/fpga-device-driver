section .text
global asm_ioread32
extern __x86_return_thunk

asm_ioread32:
    ;rdi = iomem                ; mov ecx, dword [ebp + 0x08]
    ;rsi = offset               ; mov edx, dword [ebp + 0x0c]

    mov eax, dword [rdi + rsi]  ; load 32 bits of data into eax

    jmp __x86_return_thunk
    int3
