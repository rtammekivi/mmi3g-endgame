#ifndef BCMU_H
#define BCMU_H

#include <stdint.h>

typedef struct {
    uintptr_t regs;
    int irq;
    int ack;
    int retry;
    int prio;
} bcmu_t;

int bcmu_attach(uint32_t base, uint32_t offset, int irq, int ack, int retry, int prio);

extern bcmu_t bcmu;

void *bcmu_thread(void *arg);

#endif
