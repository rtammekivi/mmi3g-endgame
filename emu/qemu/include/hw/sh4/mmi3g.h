#ifndef HW_SH4_MMI3G_H
#define HW_SH4_MMI3G_H

#include "hw/pci/pci.h"
#include "chardev/char-fe.h"
#include "hw/i2c/i2c.h"

#define TYPE_MMI3G_FPGA "mmi3g-fpga"
#define TYPE_MMI3G_PCI_STUB "mmi3g-pci-stub"
#define TYPE_MMI3G_NV18 "mmi3g-nv18"
#define TYPE_MMI3G_DM642 "mmi3g-dm642"
#define TYPE_MMI3G_OHCI "isp1561-ohci"
#define TYPE_MMI3G_EHCI "isp1561-ehci"
#define TYPE_ADV7180 "adv7180"
#define TYPE_MMI3G_PFLASH "mmi3g-pflash"

typedef struct MMI3GIOC MMI3GIOC;
typedef struct MMI3GFpgaGfx MMI3GFpgaGfx;

MMI3GFpgaGfx *mmi3g_fpga_gfx_init(Object *owner, MemoryRegion *bar,
                                  qemu_irq irq);
void mmi3g_fpga_gfx_reset(MMI3GFpgaGfx *g);

typedef struct MMI3GFpgaI2C MMI3GFpgaI2C;

MMI3GFpgaI2C *mmi3g_fpga_i2c_init(Object *owner, MemoryRegion *bar,
                                  hwaddr base, qemu_irq irq, const char *name);
I2CBus *mmi3g_fpga_i2c_bus(MMI3GFpgaI2C *s);
void mmi3g_fpga_i2c_reset(MMI3GFpgaI2C *s);

MemoryRegion *mmi3g_fpga_bar(PCIDevice *d);
void mmi3g_usb_init(PCIBus *bus, int slot);
MMI3GIOC *mmi3g_ioc_init(Object *owner, MemoryRegion *bar, hwaddr base,
                         qemu_irq irq, CharFrontend *chr, uint16_t variant);
uint16_t mmi3g_ioc_variant(MMI3GIOC *s);
void mmi3g_ioc_reset(MMI3GIOC *s);

typedef struct MMI3GMLB MMI3GMLB;

MMI3GMLB *mmi3g_mlb_init(Object *owner, MemoryRegion *bar, hwaddr base,
                         qemu_irq irq, CharFrontend *chr);
void mmi3g_mlb_reset(MMI3GMLB *s);
void mmi3g_mlb_send(MMI3GMLB *s, uint8_t m, const uint8_t *p, unsigned n);

typedef struct MMI3GInic MMI3GInic;
struct NICConf;

MMI3GInic *mmi3g_inic_new(Object *owner, MMI3GMLB *mlb, struct NICConf *conf);
void mmi3g_inic_reset(MMI3GInic *s);
void mmi3g_inic_mlb_tx(MMI3GInic *s, unsigned mod, const uint8_t *p,
                       unsigned n);
void mmi3g_mlb_set_inic(MMI3GMLB *s, MMI3GInic *inic);

typedef struct MMI3GMostSync MMI3GMostSync;

MMI3GMostSync *mmi3g_ioc_most_sync(MMI3GIOC *s);
void mmi3g_most_sync_set_dir(MMI3GMostSync *s, const char *dir);
void mmi3g_most_sync_tdm(void *opaque, const char *port, const uint8_t *pcm,
                         unsigned bytes, unsigned voices, unsigned rate);

typedef struct MMI3GEide MMI3GEide;

MMI3GEide *mmi3g_eide_init(Object *owner, MemoryRegion *bar, hwaddr base,
                           qemu_irq irq, const uint32_t *modules,
                           DriveInfo *master, DriveInfo *slave);
typedef struct IDEState IDEState;

void mmi3g_dv04_attach(IDEState *s);
bool mmi3g_dv04_data_write(IDEState *s, uint32_t val);
void mmi3g_dv04_command(IDEState *s, uint8_t cmd);
void mmi3g_ioc_send(MMI3GIOC *s, uint8_t ch, const uint8_t *p, unsigned n);
void mmi3g_ioc_queue(MMI3GIOC *s, uint8_t ch, const uint8_t *p, unsigned n);

typedef struct MMI3GIOCVehicle MMI3GIOCVehicle;

MMI3GIOCVehicle *mmi3g_ioc_vehicle_new(MMI3GIOC *ioc);
void mmi3g_ioc_vehicle_reset(MMI3GIOCVehicle *v);
void mmi3g_ioc_vehicle_open(MMI3GIOCVehicle *v, bool open);
void mmi3g_ioc_vehicle_control(MMI3GIOCVehicle *v, const uint8_t *p,
                               unsigned n);
uint8_t mmi3g_ioc_vehicle_terminal(MMI3GIOCVehicle *v);
void mmi3g_ioc_vehicle_set_ami(MMI3GIOCVehicle *v, uint8_t code);
void mmi3g_ioc_set_ami(MMI3GIOC *s, uint8_t code);
bool mmi3g_car_set_model(const char *name);
uint8_t mmi3g_ioc_ami(MMI3GIOC *s);
uint8_t mmi3g_ioc_vehicle_ami(MMI3GIOCVehicle *v);

typedef struct MMI3GAux MMI3GAux;

MMI3GAux *mmi3g_aux_new(MMI3GIOC *ioc, const uint32_t *top, const char *in);
void mmi3g_aux_reset(MMI3GAux *a);
bool mmi3g_ioc_vehicle_fblock(MMI3GIOCVehicle *v, uint16_t *fkt, uint8_t op,
                              const uint8_t *p, unsigned len, uint8_t *r,
                              unsigned *n);

typedef struct MMI3GIOCSwdl MMI3GIOCSwdl;

MMI3GIOCSwdl *mmi3g_ioc_swdl_new(MMI3GIOC *ioc);
void mmi3g_ioc_swdl_reset(MMI3GIOCSwdl *s);
void mmi3g_ioc_swdl_open(MMI3GIOCSwdl *s, uint8_t ch, uint8_t clients);
void mmi3g_ioc_swdl_rx(MMI3GIOCSwdl *s, uint8_t ch, const uint8_t *p,
                       unsigned n);
void mmi3g_ioc_swdl_onoff(MMI3GIOCSwdl *s, const uint8_t *p, unsigned n,
                          uint8_t *st);
bool mmi3g_ioc_swdl_presctrl(MMI3GIOCSwdl *s, const uint8_t *p, uint8_t *r);
bool mmi3g_ioc_swdl_fblock(MMI3GIOCSwdl *s, uint16_t fkt, uint8_t op,
                           uint8_t *r, unsigned *n);
void mmi3g_ioc_swdl_control(MMI3GIOCSwdl *s, const uint8_t *p, unsigned n);

typedef struct MMI3GPciDma MMI3GPciDma;

MMI3GPciDma *mmi3g_pcidma_init(Object *owner, MemoryRegion *bar, hwaddr base,
                               PCIDevice *pci, qemu_irq irq);
void mmi3g_pcidma_reset(MMI3GPciDma *s);
void mmi3g_sdc_init(Object *owner, MemoryRegion *bar, hwaddr base,
                    qemu_irq irq, int index);

Chardev *mmi3g_gps_init(const char *pos);
void mmi3g_gps_pins(bool reset, bool rom);
typedef struct MMI3GFPGAUart MMI3GFPGAUart;

MMI3GFPGAUart *mmi3g_fpga_uart_init(Object *owner, MemoryRegion *bar,
                                    hwaddr base, qemu_irq irq,
                                    qemu_irq tx_irq, Chardev *chr,
                                    unsigned index, bool wide,
                                    unsigned fifo_log2);
void mmi3g_fpga_uart_reset(MMI3GFPGAUart *u);
void mmi3g_fpga_uart_rts_flow(MMI3GFPGAUart *u);
DeviceState *mmi3g_pflash_register(hwaddr base, const char *name, hwaddr size,
                                   BlockBackend *blk, uint32_t sector_len,
                                   int nb_mappings, int width,
                                   uint16_t id0, uint16_t id1,
                                   uint16_t id2, uint16_t id3,
                                   uint16_t unlock_addr0,
                                   uint16_t unlock_addr1, int be);
Chardev *mmi3g_ipod_init(const char *audio_dir, const char *audio_in);

typedef struct MMI3GAudio MMI3GAudio;

MMI3GAudio *mmi3g_audio_init(Object *owner, MemoryRegion *bar,
                             qemu_irq fab_irq, qemu_irq facb_irq,
                             const char *dir, const char *in);
void mmi3g_audio_reset(MMI3GAudio *a);
void mmi3g_audio_set_tdm(MMI3GAudio *a,
                         void (*fn)(void *, const char *, const uint8_t *,
                                    unsigned, unsigned, unsigned),
                         void *opaque);

#define MMI3G_NV18_I2C_PORTS 3

typedef struct MMI3GNV18I2C MMI3GNV18I2C;

MMI3GNV18I2C *mmi3g_nv18_i2c_init(DeviceState *owner);
I2CBus *mmi3g_nv18_i2c_bus(MMI3GNV18I2C *s, int port);
bool mmi3g_nv18_i2c_read(MMI3GNV18I2C *s, uint8_t index, uint8_t *v);
bool mmi3g_nv18_i2c_write(MMI3GNV18I2C *s, uint8_t index, uint8_t v);
const char *adv7180_camera(DeviceState *dev);

#endif
