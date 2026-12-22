#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <sys/rsrcdbmgr.h>
#include "device.h"
#include "pcidma.h"

int register_dma_channels(int opcode, unsigned flags, int vendor, int device, uint32_t offset)
{
    int ret;
    unsigned i;
    const pcidma_module_info_t *info;
    rsrc_alloc_t alloc;
    uint32_t n;

    ret = -1;
    if (offset != 0)
        ret = pciDma_init_fpga(opcode, flags, vendor, device, 0, offset);
    if (ret != 0) {
        ret = pciDma_init(opcode, flags);
        if (ret != 0)
            return ret;
    }
    info = pciDma_moduleInfo();
    for (i = 0; ret == 0 && info->hw[i] != NULL && info->hw[i]->name != NULL; i++) {
        if ((n = info->hw[i]->nchan) != 0) {
            memset(&alloc, 0, sizeof(alloc));
            alloc.start = (uint64_t)i * 256;
            alloc.end = alloc.start + n - 1;
            alloc.flags = RSRCDBMGR_DMA_CHANNEL | RSRCDBMGR_FLAG_NOREMOVE;
            ret = rsrcdbmgr_create(&alloc, 1);
        }
    }
    pciDma_fini();
    return ret;
}
