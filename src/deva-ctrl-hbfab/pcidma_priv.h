#ifndef PCIDMA_PRIV_H
#define PCIDMA_PRIV_H

#include <sys/slog.h>
#include "pcidma.h"

typedef struct pcidma_ops {
    int useCpuBaseAddr;
    void (*release)(pcidma_chan_t *ch);
    int (*check)(pcidma_chan_t *ch, int flags, int set);
    int (*start)(pcidma_chan_t *ch, int flags, uint32_t src, uint32_t dst, uint32_t len, pcidma_next_t next,
                 void *arg, const struct sigevent *event);
    void (*reset)(pcidma_chan_t *ch, int reinit);
    int (*status)(pcidma_chan_t *ch);
    void (*dump)(pcidma_chan_t *ch);
    const struct sigevent *(*isr)(void *area, int id);
    int isr_size;
} pcidma_ops_t;

struct pcidma_chan {
    int chan;
    int irq;
    int iid;
    const pcidma_ops_t *ops;
    int refcount;
};

typedef struct {
    int opcode;
    int severity;
    int verbose;
} pcidma_conf_t;

extern pcidma_conf_t _pcidma_conf;

#define PCIDMA_LOG(sev, args...) \
    do { \
        if (_pcidma_conf.verbose >= (sev)) \
            slogf(_pcidma_conf.opcode, _pcidma_conf.severity | (sev), args); \
    } while (0)

const pcidma_hw_t *_pcidma_setup_7751(void);
const pcidma_hw_t *_pcidma_setup_7780(void);
const pcidma_hw_t *_pcidma_setup_7785(void);
const pcidma_hw_t *_pcidma_setup_fpga(int vendor, int device, int bar, uint32_t offset);
char *_pcidma_format_bitfield(uint32_t value, const char *fmt, char *buf, int size);

#endif
