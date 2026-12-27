#ifndef DSP_H
#define DSP_H

struct picture {
    unsigned char head[52];
    unsigned plane[3];
};

#define SCHED_ACTIVE 2066
#define SCHED_TIMER 2069

#define hwi_disable ((unsigned (*)(void))0x807d03d0)
#define hwi_restore ((void (*)(unsigned))0x807d03ec)
#define now_ms ((unsigned (*)(void))0x807cf800)
#define timer_stop ((void (*)(void))0x807cf89c)
#define timer_start ((void (*)(unsigned short))0x807cf908)
#define cache_inv ((void (*)(void *, unsigned))0x807c36d8)
#define cache_wb ((void (*)(void *, unsigned))0x807c38c8)
#define pci_submit ((void (*)(unsigned, unsigned, unsigned, unsigned))0x807c6068)
#define pci_complete ((int (*)(void))0x807c6254)
#define sched_run ((int (*)(unsigned *, unsigned))0x8079694c)
#define queue_picture ((int (*)(void *, struct picture *))0x807b46c0)
#define picture_serial() (*(volatile unsigned *)0x8080b88c)
#define pci_control() (*(volatile unsigned *)0x01c00018)

#endif
