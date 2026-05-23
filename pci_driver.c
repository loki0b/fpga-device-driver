#include <linux/pci.h>
#include <linux/module.h>

#define VENDOR_ID 0
#define DEVICE_ID 0
#define BAR 0
#define DRIVER_NAME "my_driver"

void __iomem *iomem;

static int probe(struct pci_dev *dev, const struct pci_device_id *id) {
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

static int __init init(void) {
    return pci_register_driver(&_pci_driver);
}

static void __exit _exit(void) {
    pci_unregister_driver(&_pci_driver);
}

MODULE_DESCRIPTION("FPGA PIO Driver");
MODULE_AUTHOR("loki0b");
MODULE_LICENSE("GPL");



module_init(init);
module_exit(_exit);
