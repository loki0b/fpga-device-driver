#include <linux/pci.h>
#include <linux/module.h>
#include <linux/printk.h>
#include "fpga_driver.h"

#define DRIVER_NAME "fpga_pci_driver"
#define VENDOR_ID 0x00001172
#define DEVICE_ID 0x00000004
#define BAR 0

void __iomem *iomem; // FPGA peripherals base addr

static int probe(struct pci_dev *dev, const struct pci_device_id *id) {
    printk(KERN_INFO "pci_driver_probe\n");

    int ret = pci_enable_device(dev); // Initialize a device before it's used by a driver
    if (ret < 0) return ret;
    
    // Reserve PCI/IO and memory resource.
    // Using bar0
    ret = pci_request_region(dev, 0, DRIVER_NAME);
    if (ret < 0) { // Disable device if and error occurs
        pci_disable_device(dev);
        return ret;
    }
    
    // Create a virtual mapping cookie for a PCI BAR
    // Using bar0 and all memory space available
    iomem = pci_iomap(dev, BAR, 0);
    if (iomem == NULL) { // Undo all complete steps if error
        pci_release_region(dev, BAR); // Release PCI bar
        pci_disable_device(dev);
        return -ENOMEM;
    }

    return 0;
}

// Undo everything the probe function does
static void remove(struct pci_dev *dev) {
    printk(KERN_INFO "pci_driver_remove\n");

    pci_iounmap(dev, iomem);
    pci_release_region(dev, BAR);
    pci_disable_device(dev);
}

static struct pci_device_id id_table[] = {{PCI_DEVICE(VENDOR_ID, DEVICE_ID)}, {0, }};
MODULE_DEVICE_TABLE(pci, id_table);

static struct pci_driver _pci_driver = {
    .name = DRIVER_NAME,
    .id_table = id_table,
    .probe = probe,
    .remove = remove
};

static int __init pci_driver_init(void) {
    printk(KERN_INFO "pci_driver_init\n");

    int ret = char_driver_init();
    if (ret < 0) return ret;

    ret = pci_register_driver(&_pci_driver);
    if (ret < 0) char_driver_exit();

    return ret;
}

static void __exit pci_driver_exit(void) {
    printk(KERN_INFO "pci_driver_exit\n");
    pci_unregister_driver(&_pci_driver);
    char_driver_exit();
}

MODULE_DESCRIPTION("FPGA PIO Driver");
MODULE_AUTHOR("loki0b");
MODULE_LICENSE("GPL");



module_init(pci_driver_init);
module_exit(pci_driver_exit);
