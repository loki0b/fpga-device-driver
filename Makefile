obj-m += fpga_driver.o
fpga_driver-objs := pci_driver.o char_driver.o file_operations.o asm_ioread32.o asm_iowrite32.o

KVERSION=$(shell uname -r)
COMMAND=make -C /lib/modules/$(KVERSION)/build M=$(PWD)

$(obj)/%.o: $(src)/%.asm
	nasm -f elf64 $< -o $@
	@echo "cmd_$@ := nasm -f elf64 $< -o $@" > $(@D)/.$(@F).cmd

all:
	$(COMMAND) modules

clean:
	$(COMMAND) clean
