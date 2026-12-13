; Geert - bootloader
; Laadt de kernel van schijf (LBA 1..) naar 0x8000, schakelt naar
; protected mode (32-bit) en springt naar de kernel.
[org 0x7c00]
[bits 16]

KERNEL_ADDR   equ 0x8000
KERNEL_SECTORS equ 64          ; max 32 KiB kernel

start:
    cli
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7c00
    sti
    mov [boot_drive], dl

    ; Kernel laden met BIOS LBA-extensies (int 13h, AH=42h)
    mov si, dap
    mov ah, 0x42
    mov dl, [boot_drive]
    int 0x13
    jc disk_error

    ; A20 aanzetten (fast A20)
    in al, 0x92
    or al, 2
    out 0x92, al

    cli
    lgdt [gdt_descriptor]
    mov eax, cr0
    or eax, 1
    mov cr0, eax
    jmp 0x08:protected_mode

disk_error:
    mov si, error_msg
.print:
    lodsb
    test al, al
    jz .hang
    mov ah, 0x0e
    int 0x10
    jmp .print
.hang:
    hlt
    jmp .hang

[bits 32]
protected_mode:
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax
    mov esp, 0x90000
    jmp KERNEL_ADDR

[bits 16]
boot_drive: db 0
error_msg:  db "Geert: schijffout bij laden kernel", 0

align 4
dap:
    db 16               ; grootte van het pakket
    db 0
    dw KERNEL_SECTORS   ; aantal sectoren
    dw KERNEL_ADDR      ; offset
    dw 0                ; segment
    dq 1                ; start-LBA (sector na de bootloader)

align 8
gdt_start:
    dq 0x0000000000000000   ; null
    dq 0x00cf9a000000ffff   ; code, ring 0
    dq 0x00cf92000000ffff   ; data, ring 0
gdt_end:
gdt_descriptor:
    dw gdt_end - gdt_start - 1
    dd gdt_start

times 510 - ($ - $$) db 0
dw 0xaa55
