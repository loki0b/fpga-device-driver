#include <linux/fs.h>
#include <linux/module.h>
#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/printk.h>
#include "fpga_driver.h"

#define DRIVER_NAME "fpga_char_driver"
#define BASEMINOR 0
#define DEVICE_COUNT 1
#define CLASS_NAME "myclass"
#define DEVICE_NAME "fpga"

static dev_t dev_num;
static struct cdev _cdev;
static struct class* _class;
static struct file_operations fops = {
    .owner = THIS_MODULE,
    .open = open,
    .release = release,
    .read = read,
    .write = write
};

int char_driver_init(void) {
    printk(KERN_INFO "char_driver_init\n");
    
    int ret = alloc_chrdev_region(&dev_num, BASEMINOR, DEVICE_COUNT, DRIVER_NAME);
    if (ret < 0) return ret;
    
    cdev_init(&_cdev, &fops); // Initialize a cdev structure
    ret = cdev_add(&_cdev, dev_num, DEVICE_COUNT); // Add a char device to the system
    if (ret < 0) {
        unregister_chrdev_region(dev_num, DEVICE_COUNT);
        
        return ret;
    }

    _class = class_create(CLASS_NAME);
    if (IS_ERR(_class)) {
        cdev_del(&_cdev);
        unregister_chrdev_region(dev_num, DEVICE_COUNT);

        return PTR_ERR(_class);
    }

    struct device* _device = device_create(_class, NULL, dev_num, NULL, DEVICE_NAME);
    if (IS_ERR(_device)) {
        class_destroy(_class);
        cdev_del(&_cdev);
        unregister_chrdev_region(dev_num, DEVICE_COUNT);
        
        return PTR_ERR(_device);
    }

    return 0;
}

void char_driver_exit(void) {
    printk(KERN_INFO "char_driver_exit\n");
    
    device_destroy(_class, dev_num); // Removes a device
    class_destroy(_class);
    cdev_del(&_cdev);
    unregister_chrdev_region(dev_num, DEVICE_COUNT);
}
