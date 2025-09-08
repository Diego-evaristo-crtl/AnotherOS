TARGET=elf-i386
CROSS_PATH=~/opt/cross/bin

CC = $(CROSS_PATH)/$(TARGET)-gcc
AS = $(CROSS_PATH)/$(TAGRET)-as

SRC = src
INCLUDE = include

ASFLAGS = -warn
CFLAGS = -std=gnu99 -pedantic -Wall -Werror -Wextra -Wconverion -ffreestanding \
	-O2 -I$(INCLUDE)
