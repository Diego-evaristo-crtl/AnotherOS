# Cross compiler configuration, change this if needed. TARGET should stay the same
TARGET=elf-i386
CROSS_PATH=~/opt/cross/bin
CC = $(CROSS_PATH)/$(TARGET)-gcc
AS = $(CROSS_PATH)/$(TAGRET)-as

# Directory with source files and header files
SRC = src
INCLUDE = include

# Object files
OBJS = boot.o kernel.o

# Script used to do final linking
LD_SCRIPT = $(SRC)/misc/linker.ld

# Flags to be used when compiling C and assembly code
ASFLAGS = -warn
CFLAGS = -std=gnu99 -pedantic -Wall -Werror -Wextra -Wconverion -ffreestanding \
	-O2 -I$(INCLUDE)

# Creates the actual kernel
kernel.bin : $(OBJS)
	$(CC) $(CFLAGS) -nostdlib -T$(LD_SCRIPT) $(OBJS) -o kernel.bin

# boot.o Is the file that creates the stack, sets multiboot, etc
boot.o : $(SRC)/kernel/boot.s
	$(AS) $(ASFLAGS) -c $(SRC)/kernel/boot.s -o boot.o

# Builds the kernel, this file contains kmain(), which is called by boot.o
kernel.o : $(SRC)/kernel/kernel.c boot.o
	$(CC) $(CFLAGS) -c $(SRC)/kernel/kernel.c -o kernel.o

.PHONY : clean iso
# Creates kernel.iso
iso : kernel.bin
	$(SRC)/misc/iso.sh

# Cleans all files produced during building
clean :
	-@rm $(OBJS)	2>/dev/null	|| true
	-@rm kernel.bin	2>/dev/null	|| true
	-@rm kernel.iso	2>/dev/null	|| true
