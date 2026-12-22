#ifndef CHANNEL_H
#define CHANNEL_H

#include <sys/iofunc.h>
#include "list.h"
#include "queue.h"

typedef struct ipc_msg {
    unsigned char channel;
    unsigned char type;
    unsigned char data[0x100 - 2];
    unsigned len;
} ipc_msg_t;

typedef struct channel {
    char f0[0x74];
    unsigned id;
    int pulseCode;
    int f7c;
    queue_t *rxQueue;
    queue_t *txQueue;
    int f88;
    list_t *clients;
    unsigned char f90;
    unsigned char rxOn;
    unsigned char txOn;
    char f93[0xf8 - 0x93];
    int resmgrId;
    unsigned char trace;
    char ffd[0x168 - 0xfd];
} channel_t;

int commIsOn(void) __asm__("FUN_08048aa0");
void commOn(void) __asm__("FUN_080489e0");
void commOff(void) __asm__("FUN_08049160");
void channelLock(void) __asm__("FUN_08048ac0");
void channelUnlock(void) __asm__("FUN_08048ae0");
channel_t *channelGet(unsigned id) __asm__("FUN_08048b00");
void channelSetClients(channel_t *ch, unsigned char count) __asm__("FUN_08048f60");
void handlerWake(unsigned char data) __asm__("FUN_08046fc0");

#endif
