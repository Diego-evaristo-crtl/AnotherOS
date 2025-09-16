# Cross compiler configuration, change this if needed. TARGET should stay the same
TARGET=i686-elf
CROSS_PATH=~/opt/cross/bin
CC = $(CROSS_PATH)/$(TARGET)-gcc
AS = $(CROSS_PATH)/$(TARGET)-as

# Directory with source files and header files
SRC = src
INCLUDE = include

CRTBEGIN_OBJ=$(shell $(CC) $(CFLAGS) --print-file-name=crtbegin.o)
CRTEND_OBJ=$(shell $(CC) $(CFLAGS) --print-file-name=crtend.o)

# Object files
OBJS = boot.o gdts.o gdt.o math.o tty.o serial.o kernel.o

LINK_ALL = crti.o $(CRTBEGIN_OBJ) $(OBJS) crtn.o $(CRTEND_OBJ)

# Script used to do final linking
LD_SCRIPT = $(SRC)/misc/linker.ld

# Flags to be used when compiling C and assembly code
ASFLAGS = -warn
CFLAGS = -std=gnu99 -pedantic -Wall -Werror -Wextra -Wconversion -ffreestanding \
	-O2 -I$(INCLUDE)

# Creates the actual kernel
kernel.bin : $(LINK_ALL) $(LD_SCRIPT)
	$(CC) $(CFLAGS) -nostdlib -T$(LD_SCRIPT) $(LINK_ALL) -o kernel.bin

# Makes crti.o and crtn.o
crti.o : $(SRC)/libk/crti.s
	$(AS) $(ASFLAGS) $(SRC)/libk/crti.s -o crti.o
crtn.o : $(SRC)/libk/crtn.s
	$(AS) $(ASFLAGS) $(SRC)/libk/crtn.s -o crtn.o

# boot.o Is the file that creates the stack, sets multiboot, etc
boot.o : $(SRC)/kernel/boot.s
	$(AS) $(ASFLAGS) $(SRC)/kernel/boot.s -o boot.o

# Defines __load_gdt() assembly routine
gdts.o : $(SRC)/kernel/gdt.s
	$(AS) $(ASFLSGS) $(SRC)/kernel/gdt.s -o gdts.o

# Defines init_gdt() C routine
gdt.o : $(SRC)/kernel/gdt.c
	$(CC) $(CFLAGS) -c $(SRC)/kernel/gdt.c -o gdt.o

# Math functions to be used by other pieces of code
math.o : $(SRC)/libk/math.c $(INCLUDE)/math.h
	$(CC) $(CFLAGS) -c $(SRC)/libk/math.c -o math.o

# tty.o Deals with the terminal IO
tty.o : $(SRC)/drivers/tty.c $(INCLUDE)/tty.h math.o $(INCLUDE)/math.h
	$(CC) $(CFLAGS) -c $(SRC)/drivers/tty.c -o tty.o

# Serial-port operations (OUT, IN, etc)
serial.o : $(SRC)/drivers/serial.c $(INCLUDE)/serial.h math.o $(INCLUDE)/kdef.h
	$(CC) $(CFLAGS) -c $(SRC)/drivers/serial.c -o serial.o

# Builds the kernel, this file contains kmain(), which is called by boot.o
kernel.o : $(SRC)/kernel/kernel.c $(INCLUDE)/tty.h tty.o boot.o $(INCLUDE)/kdef.h
	$(CC) $(CFLAGS) -c $(SRC)/kernel/kernel.c -o kernel.o

.PHONY : clean iso
# Creates kernel.iso
iso : kernel.bin
	$(SRC)/misc/iso.sh

# Cleans all files produced during building
clean :
	-@rm $(OBJS)	2>/dev/null	|| true
	-@rm crt{i,n}.o	2>/dev/null	|| true
	-@rm kernel.bin	2>/dev/null	|| true
	-@rm -rf iso	2>/dev/null	|| true
