global start
extern kmain

section .text
bits 32
start:
    mov esp, stack_top
    call check_multiboot
    call kmain
    hlt

check_multiboot:
    cmp eax, 0x36d76289
    jne .no_multiboot
    ret
.no_multiboot:
    mov al, "M"
    jmp error

error:
    mov dword [0xB8000], 0x4F524F45
    mov dword [0xB8004], 0x4F3A4F52
    mov dword [0xB8008], 0x4F204F20
    mov byte  [0xB800A], al
    hlt

section .bss
stack_bottom:
    resb 16384
stack_top: