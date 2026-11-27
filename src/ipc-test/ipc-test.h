#ifndef IPC_TEST_H
#define IPC_TEST_H

#include "qnx.h"

#define DCMD_IPC_GET_PRIORITY 0x40010501
#define DCMD_IPC_SET_PRIORITY 0x80010502
#define DCMD_IPC_ON 0x0503
#define DCMD_IPC_OFF 0x0504

struct config {
    char name[100];
    unsigned char channel;
    unsigned char prio;
    int onoff;
    unsigned int delay;
    int mode;
    unsigned char verbose;
    unsigned int interval;
    unsigned int count;
    unsigned char data[256];
    unsigned int length;
};

extern struct config cfg;

void init_cfg(void);
void print_cfg(void);
void parse_args(int argc, char *argv[]);
void init_channels(void);
void run_script(char *file);
int close_all(void);

#endif
