#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/slog.h>

#define SLOGC_PCI 17

struct pci_resv {
    uint32_t r00;
    uint32_t r04;
    uint8_t r08;
    uint8_t r09;
    uint8_t r0a;
    uint8_t r0b;
    uint8_t bus;
    uint8_t r0d;
    uint16_t r0e;
};

struct pci_dev {
    uint8_t r00[10];
    uint8_t hdr_type;
};

struct pci_bus {
    struct pci_bus *child;
    struct pci_bus *parent;
    struct pci_bus *next;
    struct pci_dev *dev;
    uint8_t pri;
    uint8_t bus;
    uint8_t sub;
    uint8_t r13[5];
    uint64_t io_size;
    uint64_t mem_size;
    uint64_t pmem_size;
    uint64_t mem_base;
    uint64_t mem_limit;
    uint64_t io_base;
    uint64_t io_limit;
    uint64_t pmem_base;
    uint64_t pmem_limit;
    char name[8];
    struct pci_resv *resv;
    int r6c;
};

struct pci_bridge {
    struct pci_bridge *next;
    uint8_t pri;
    uint8_t r05;
    uint8_t sec;
    uint8_t sub;
};

extern int pci_slogf(int code, int severity, const char *fmt, ...) __asm__("FUN_08042980");
extern struct pci_bus *find_bus(uint8_t bus) __asm__("FUN_080433c0");

extern int pci_verbose __asm__("d_0805243c");
extern struct pci_bridge *pci_bridges __asm__("d_08052450");
extern struct pci_bus *pci_root __asm__("d_080524d0");
extern uint8_t pci_last_bus __asm__("d_08052468");
extern uint8_t pci_max_bus __asm__("d_08052469");
extern const struct pci_resv pci_resv_default __asm__("d_0804f664");
extern char pci_rsrc_name[] __asm__("d_080524e0");
extern int make_name(unsigned flags, uint8_t bus) __asm__("make_name");
extern uint64_t pci_mem_base __asm__("d_08052498");
extern uint64_t pci_mem_limit __asm__("d_080524a0");
extern uint64_t pci_io_base __asm__("d_080524b8");
extern uint64_t pci_io_limit __asm__("d_080524c0");

struct pci_res {
    uint64_t addr;
    uint64_t size;
    unsigned flags;
};
struct pci_devinfo {
    struct pci_devinfo *next;
    uint32_t r04;
    uint8_t bus;
    uint8_t devfn;
    uint8_t r0a[2];
    uint32_t irq;
    uint16_t vendor;
    uint16_t device;
    uint16_t subvendor;
    uint16_t subdevice;
    uint32_t class;
    uint32_t r1c;
    struct pci_res res[6];
    struct pci_res rom;
    struct pci_res io_window;
    struct pci_res mem_window;
    struct pci_res pmem_window;
    uint32_t r110;
    uint8_t attach;
    uint8_t r115;
    uint8_t r116[2];
    uint8_t revision;
    uint8_t r119;
    uint8_t r11a;
    uint8_t r11b;
    uint8_t r11c;
    uint8_t pm_cap;
    uint16_t pm_ctl;
};

extern const char s_failed[] __asm__("s_0804f870");

struct pci_hw_funcs {
    void *r00;
    int (*init)(const char *opts, void **hdl);
    int (*shutdown)(void *hdl);
    void *r0c;
    int (*read)(void *hdl, uint8_t bus, uint8_t devfn, unsigned offset, unsigned count, void *buf);
    int (*write)(void *hdl, uint8_t bus, uint8_t devfn, unsigned offset, unsigned count, const void *buf);
    void *r18[3];
    int (*xlate)(void *hdl, uint64_t addr, uint64_t *out, unsigned flags);
};

struct pci_hw {
    const struct pci_hw_funcs *funcs;
    void *handle;
    struct pci_hw *next;
};

struct pci_window {
    uint64_t start;
    uint64_t end;
    uint64_t r10[2];
};


extern struct pci_devinfo *pci_devices __asm__("d_080524c8");

struct pci_ocb {
    uint8_t r00[0x18];
    int ndevs;
    int nattach;
    struct pci_devinfo *devs[20];
};

extern struct pci_hw *pci_hw __asm__("d_080525f8");
extern void *pci_hw_handle __asm__("d_080524dc");
extern int pci_nwindows __asm__("d_08052478");
extern struct pci_window *pci_windows __asm__("d_080524d4");
extern uint64_t pci_io_alloc_base __asm__("d_080524a8");
extern uint64_t pci_io_alloc_limit __asm__("d_080524b0");

extern int PCI_read_config8(uint8_t bus, uint8_t devfn, unsigned offset, unsigned count, void *buf)
    __asm__("FUN_08042ac0");
extern int PCI_read_config16(uint8_t bus, uint8_t devfn, unsigned offset, unsigned count, void *buf)
    __asm__("FUN_08042c20");
extern int PCI_read_config32(uint8_t bus, uint8_t devfn, unsigned offset, unsigned count, void *buf)
    __asm__("FUN_08042da0");
extern int PCI_write_config8(uint8_t bus, uint8_t devfn, unsigned offset, unsigned count, const void *buf)
    __asm__("FUN_08042e80");
extern int PCI_write_config16(uint8_t bus, uint8_t devfn, unsigned offset, unsigned count, const void *buf)
    __asm__("FUN_08043020");
extern int PCI_write_config32(uint8_t bus, uint8_t devfn, unsigned offset, unsigned count, const void *buf)
    __asm__("FUN_080431c0");
extern struct pci_bus *alloc_bus(uint8_t pri, uint8_t sec) __asm__("FUN_08043480");
extern int reserve_resource(uint64_t start, uint64_t end, unsigned flags, uint8_t bus) __asm__("reserve_resource");
extern int check_range(uint64_t addr, uint64_t size, unsigned flags, uint8_t bus) __asm__("check_range");
