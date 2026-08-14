# CAPITULO_4/Makefile

 OBJ=floppyA

all: $(OBJ)

floppyA: bootsect kernel
	cat bootsect kernel /dev/zero | dd of=floppyA bs=512 count=2880 iflag=fullblock

bootsect: bootsect.asm
	nasm -f bin -o $@ $^

kernel: kernel.asm
	nasm -f bin -o $@ $^

clean:
	rm -f $(OBJ) bootsect kernel
