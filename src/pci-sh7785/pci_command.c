#include <stdint.h>
#include <stddef.h>
#include <hw/pci.h>

extern int PCI_read_config16(uint8_t bus, uint8_t devfn, unsigned offset, unsigned count, void *buf)
    __asm__("FUN_08042c20");
extern int PCI_write_config16(uint8_t bus, uint8_t devfn, unsigned offset, unsigned count, const void *buf)
    __asm__("FUN_08043020");
extern int pci_no_enable __asm__("d_08052440");

void pci_enable_command(uint8_t bus, uint8_t devfn, uint16_t bits)
{
    uint16_t cmd;

    if (pci_no_enable)
        return;
    PCI_read_config16(bus, devfn, offsetof(struct _pci_config_regs, Command), 1, &cmd);
    cmd |= bits;
    PCI_write_config16(bus, devfn, offsetof(struct _pci_config_regs, Command), 1, &cmd);
}

uint16_t pci_disable_decode(uint8_t bus, uint8_t devfn)
{
    uint16_t cmd, old;

    PCI_read_config16(bus, devfn, offsetof(struct _pci_config_regs, Command), 1, &cmd);
    old = cmd;
    if (!pci_no_enable) {
        cmd &= ~(PCI_COMMAND_IO_ENABLE | PCI_COMMAND_MEM_ENABLE);
        PCI_write_config16(bus, devfn, offsetof(struct _pci_config_regs, Command), 1, &cmd);
    }
    return old;
}
