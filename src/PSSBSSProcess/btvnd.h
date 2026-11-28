#ifndef BTVND_H
#define BTVND_H

struct btvnd_buf {
    int f0;
    unsigned char *data;
};

struct btvnd_cmd {
    int status;
    int f4;
    struct btvnd_buf *buf;
};

struct btvnd_step {
    unsigned short op;
    unsigned char len;
    unsigned char *data;
    unsigned char ev;
    int (*check)(struct btvnd_cmd *c, int status);
    void (*done)(struct btvnd_cmd *c, int status);
};

struct btvnd_cfg {
    int type;
    unsigned char nsteps;
    struct btvnd_step *steps;
};

struct btvnd_seq {
    struct btvnd_cfg *cfg;
    struct btvnd_step *cur;
    int step;
};

extern void (*btvnd_cb)() __asm__("d_083d372c");
extern unsigned char btvnd_state __asm__("d_083d3730");
extern unsigned short btvnd_op __asm__("d_083d3732");
extern struct btvnd_seq btvnd_seq __asm__("d_083b7468");
extern unsigned char bt_coreUp __asm__("d_083d9068");

int getRadioType(void);
int btvnd_seqLoad(struct btvnd_seq *s) __asm__("FUN_08213af8");
void btvnd_notify(unsigned char ev) __asm__("FUN_08212be0");
int btvnd_start(void (*cb)()) __asm__("FUN_08212c58");

#endif
