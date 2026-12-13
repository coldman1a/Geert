# Geert

Het eigen besturingssysteem van Geert, vanaf nul gebouwd.

Bij het opstarten zie je een rustig opstartscherm zoals op een iMac:
groot **Hallo** in het midden, met daaronder **Geert**. Daarna kan je
meteen typen met een AZERTY-toetsenbord (België).

## Wat zit erin?

- `boot/boot.asm` — bootloader: laadt de kernel van schijf, schakelt
  naar 32-bit protected mode en springt naar de kernel.
- `kernel/kernel.c` — de kernel in C: VGA-tekstscherm, het grote
  Hallo-opstartscherm en toetsenbord-invoer (AZERTY België).
- `kernel/entry.asm` — instappunt van de kernel.
- `kernel/linker.ld` — linkerscript (kernel op adres 0x8000).
- `Makefile` — bouwt alles tot één schijfimage `geert.img`.

## Vereisten

- `nasm` (assembler)
- `gcc` met 32-bit ondersteuning (`gcc -m32`)
- `make`
- `qemu-system-i386` om te testen

Op Debian/Ubuntu:

```sh
sudo apt install nasm gcc make qemu-system-x86
```

## Bouwen

```sh
make
```

Dat maakt `geert.img` (1 MB schijfimage).

## Testen in QEMU

```sh
make run
```

Er opent een QEMU-venster met het Hallo-scherm. Typen kan meteen;
de toetsenbordindeling is AZERTY (België).

## Volgende stappen

- [ ] Shift-toets en hoofdletters op het toetsenbord
- [ ] Een echte shell met commando's (bijv. `help`, `over`, `wis`)
- [ ] Interrupts (IDT) in plaats van polling
- [ ] Timer (PIT) en klok op het scherm
- [ ] Geheugenbeheer
- [ ] Bestanden lezen van schijf
