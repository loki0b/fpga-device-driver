section .text
global asm_ioread32

asm_ioread32:
    enter 0, 0; create a new stack frame
    
    mov ecx, dword [ebp + 0x08] ; iomem
    mov edx, dword [ebp + 0x0c] ; offset
    mov eax, dword [ecx + edx]  ; load 32 bits of data into eax

    leave

    ret
