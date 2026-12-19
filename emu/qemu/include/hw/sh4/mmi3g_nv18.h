#ifndef HW_SH4_MMI3G_NV18_H
#define HW_SH4_MMI3G_NV18_H

#include "system/memory.h"

#define NV18_NR_CHANNELS 32

typedef struct MMI3GNV18 MMI3GNV18;
typedef struct NV18Gr NV18Gr;
typedef struct NV18Disp NV18Disp;

uint32_t nv18_reg(MMI3GNV18 *s, hwaddr addr);
uint8_t nv18_crtc(MMI3GNV18 *s, unsigned head, uint8_t index);
MemoryRegion *nv18_vram(MMI3GNV18 *s);
uint32_t nv18_obj_inst(MMI3GNV18 *s, unsigned chid, uint32_t handle);
bool nv18_dma_addr(MMI3GNV18 *s, uint32_t inst, uint32_t off,
                   uint64_t *addr, bool *vram);
uint32_t nv18_inst_class(MMI3GNV18 *s, uint32_t inst);
bool nv18_dma_rw(MMI3GNV18 *s, uint32_t inst, uint32_t off, void *buf,
                 uint32_t len, bool write);

NV18Gr *nv18_gr_new(MMI3GNV18 *s);
void nv18_gr_method(NV18Gr *g, unsigned chid, uint32_t class,
                    uint32_t mthd, uint32_t val);

NV18Disp *nv18_disp_new(MMI3GNV18 *s, DeviceState *dev);

#endif
