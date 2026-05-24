#ifndef FPGA_DRIVER
#define FPGA_DRIVER

#include <linux/fs.h>

extern void __iomem* iomem;
extern unsigned int asm_ioread32(void __iomem* iomem, unsigned int offset);
extern void asm_iowrite32(unsigned int data, void __iomem* iomem, unsigned int offset);

int char_driver_init(void);
void char_driver_exit(void);
int open(struct inode* inode, struct file* file);
int release(struct inode* inode, struct file* file);
ssize_t read(struct file* file, char __user *user_buffer, size_t size, loff_t *offset);
ssize_t write(struct file* file, const char __user *user_buffer, size_t size, loff_t *offset);

#endif
