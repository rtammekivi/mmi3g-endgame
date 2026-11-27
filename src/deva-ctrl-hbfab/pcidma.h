#ifndef PCIDMA_H
#define PCIDMA_H

#include <stdint.h>
#include <sys/siginfo.h>

#define PCIDMA_OPT_POLL 0x80000000

typedef struct pcidma_chan pcidma_chan_t;
typedef uint32_t (*pcidma_next_t)(void *arg, uint32_t *src, uint32_t *dst);

typedef struct pcidma_hw {
    const char *name;
    uint32_t nchan;
    pcidma_chan_t *(*alloc)(unsigned chan, unsigned opts);
    void (*fini)(void);
} pcidma_hw_t;

typedef struct {
    uint32_t version;
    const pcidma_hw_t *hw[2];
    uint32_t reserved;
} pcidma_module_info_t;

int pciDma_init(int opcode, unsigned flags);
int pciDma_init_fpga(int opcode, unsigned flags, int vendor, int device, int bar, uint32_t offset);
void pciDma_fini(void);
const pcidma_module_info_t *pciDma_moduleInfo(void);
pcidma_chan_t *pciDma_alloc(unsigned chan);
pcidma_chan_t *pciDma_alloc_opts(unsigned chan, unsigned opts);
void pciDma_release(pcidma_chan_t *ch);
int pciDma_checkFlags(pcidma_chan_t *ch, int flags);
int pciDma_useCpuBaseAddr(pcidma_chan_t *ch);
int pciDma_start(pcidma_chan_t *ch, int flags, uint32_t src, uint32_t dst, uint32_t len,
                 const struct sigevent *event);
int pciDma_startChain(pcidma_chan_t *ch, int flags, pcidma_next_t next, void *arg, const struct sigevent *event);
int pciDma_status(pcidma_chan_t *ch);
void pciDma_abort(pcidma_chan_t *ch);
void pciDma_reinit(pcidma_chan_t *ch);
int pciDma_await(pcidma_chan_t *ch, unsigned timeout);
int pciDma_transfer(pcidma_chan_t *ch, int flags, uint32_t src, uint32_t dst, uint32_t len);
int pciDma_transferChain(pcidma_chan_t *ch, int flags, pcidma_next_t next, void *arg);
void pciDma_dumpState(pcidma_chan_t *ch, const char *tag);

#endif
