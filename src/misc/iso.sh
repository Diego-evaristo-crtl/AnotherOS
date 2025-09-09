#!/bin/bash

# This is a script file for building and checking the iso image, We assume you
# alredy have an kernel.bin at the cwd, if you don't, please run make

# TODO: auto-call make if there are files missing

if grub-file --is-x86-multiboot ./kernel.bin; then
	echo kernel.bin passed multiboot check
else
	echo kernel.bin did not pass multiboot check
	# TODO: prompt and ask wether to re-build to try and fix this
fi

# Building the iso file (might be better to before for this)
if [ -e kernel.iso ]; then
	rm -rf kernel.iso
fi

# Building grub config file
mkdir --parents ./iso/boot/grub
echo 'menuentry "kernel.bin" {' 	>./iso/boot/grub/grub.cfg
echo '	multiboot /boot/kernel.bin' 	>>./iso/boot/grub/grub.cfg
echo '}'				>>./iso/boot/grub/grub.cfg

# Copying the kernel and making it an .iso
cp kernel.bin ./iso/boot
grub-mkrescue -o kernel.bin kernel.iso
