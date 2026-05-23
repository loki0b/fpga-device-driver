#ifndef FPGA_DRIVER
#define FPGA_DRIVER

#include <linux/fs.h>

extern void __iomem* iomem;

int char_driver_init(void);
void char_driver_exit(void);

#endif
