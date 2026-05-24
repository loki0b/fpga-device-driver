section .text
global asm_iowrite32

asm_iowrite32:
    enter 0, 0
    push ebx

    mov ebx, dword [ebp + 0x08] ; data
    mov ecx, dword [ebp + 0x0c] ; iomem
    mov edx, dword [ebp + 0x10] ; offset

    mov dword [ecx + edx], ebx
    
    pop ebx
    leave

    ret
