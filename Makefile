obj-m += fpga_driver.o
fpga_driver-objs := pci_driver.o char_driver.o file_operations.o

KVERSION=$(shell uname -r)
COMMAND=make -C /lib/modules/$(KVERSION)/build M=$(PWD)

all:
	$(COMMAND) modules

clean:
	$(COMMAND) clean
