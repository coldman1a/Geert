# Geert - Makefile
# Bouwen:  make
# Testen:  make run        (opent QEMU)
#          make run-headless (screenshot naar geert.ppm)

NASM   := nasm
CC     := gcc
LD     := ld
OBJCOPY := objcopy
QEMU   := qemu-system-i386

CFLAGS := -m32 -ffreestanding -fno-pie -fno-stack-protector -fno-asynchronous-unwind-tables -fno-unwind-tables -nostdlib -Wall -Wextra -O2

all: geert.img

boot.bin: boot/boot.asm
	$(NASM) -f bin $< -o $@

kernel/entry.o: kernel/entry.asm
	$(NASM) -f elf32 $< -o $@

kernel/kernel.o: kernel/kernel.c
	$(CC) $(CFLAGS) -c $< -o $@

kernel.elf: kernel/entry.o kernel/kernel.o kernel/linker.ld
	$(LD) -m elf_i386 -T kernel/linker.ld -o $@ kernel/entry.o kernel/kernel.o

kernel.bin: kernel.elf
	$(OBJCOPY) -O binary $< $@

# Schijfimage: sector 0 = bootloader, daarna de kernel
geert.img: boot.bin kernel.bin
	@test $$(wc -c < kernel.bin) -le 491520 || { echo "Coldcore is groter dan 480 KiB"; exit 1; }
	cat boot.bin kernel.bin > $@
	truncate -s 1M $@

run: geert.img
	$(QEMU) -drive format=raw,file=geert.img \
		-netdev user,id=net0 -device rtl8139,netdev=net0

run-headless: geert.img
	$(QEMU) -drive format=raw,file=geert.img -display none \
		-monitor unix:/tmp/geert-monitor,server,nowait &
	sleep 2
	echo "screendump geert.ppm" | socat - UNIX-CONNECT:/tmp/geert-monitor || true
	echo "quit" | socat - UNIX-CONNECT:/tmp/geert-monitor || true

clean:
	rm -f boot.bin kernel.bin kernel.elf geert.img geert.ppm kernel/*.o

.PHONY: all run run-headless clean
