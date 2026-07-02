#include <linux/printk.h>
#include <linux/uaccess.h>
#include <linux/io.h>
#include "fpga_driver.h"

int open(struct inode* inode, struct file* file) {
    printk(KERN_INFO "fpga_open");

    return 0;
}

int release(struct inode* inode, struct file* file) {
    printk(KERN_INFO "fpga_release");

    return 0;
}

ssize_t read(struct file* file, char __user *user_buffer, size_t size, loff_t *offset) {
    u32 data = 0x00000000;
    size_t bytes_to_read = sizeof(data);

    if (size < bytes_to_read) return -EINVAL;
    
    // asm implementation
    data = asm_ioread32((u8 __iomem *)iomem, (unsigned int)*offset);
    //data = ioread32((u8 __iomem *)iomem + *offset);

    if (copy_to_user(user_buffer, &data, bytes_to_read)) return -EFAULT;

    printk(KERN_INFO "fpga_read:\tdata=0x%08x\toffset=0x%llX\tiomem=%p\n", data, *offset, iomem);

    *offset += bytes_to_read;

    return bytes_to_read;
}

ssize_t write(struct file* file, const char __user *user_buffer, size_t size, loff_t *offset) {
    u32 data = 0x00000000;
    size_t bytes_to_write = sizeof(data);

    if (size < bytes_to_write) return -EINVAL;
    
    if (copy_from_user(&data, user_buffer, bytes_to_write)) return -EFAULT;
    
    // asm implementation
    asm_iowrite32((unsigned int)data, (u8 __iomem *)iomem, (unsigned int)*offset);
    printk(KERN_INFO "fpga_write:\tdata=0x%08x\toffset=0x%llX\tiomem=%p\n", data, *offset, iomem);
    // Cast iomem to help the compiler properly calculate the offset
    //iowrite32(data, ((u8 __iomem *)iomem + *offset));

    *offset += bytes_to_write;

    return bytes_to_write;
}
