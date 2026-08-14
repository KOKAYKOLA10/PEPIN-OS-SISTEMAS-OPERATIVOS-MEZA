# CAPITULO_5/Makefile

OBJ=floppyA
all: $(OBJ)
floppyA: bootsect kernel
	cat bootsect kernel /dev/zero | dd of=floppyA bs=512 count=2880 iflag=fullblock
kernel: kernel.o screen.o
	ld -m elf_i386 --oformat binary -Ttext 1000 kernel.o screen.o -o kernel
kernel.o: kernel.asm
	nasm -f elf -o $@ $^
bootsect: bootsect.asm
	nasm -f bin -o $@ $^
%.o: %.c
	$(CC) -m32 -ffreestanding -fno-pie -fno-stack-protector -c $< -o $@
clean:
	rm -f $(OBJ) *.o bootsect kernel
