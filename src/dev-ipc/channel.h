#ifndef CHANNEL_H
#define CHANNEL_H

struct channel;
struct client;
#define IOFUNC_ATTR_T struct channel
#define IOFUNC_OCB_T struct client
#include <sys/iofunc.h>
#include <sys/dispatch.h>
#include "list.h"
#include "queue.h"
#include "strbuf.h"

#define DEBUG_CHANNEL 0xff
#define READERS 20
#define MESSAGES 16

enum {
    MODE_WAIT = 0,
    MODE_NOWAIT = 2
};

enum {
    REPLY_NONE = 0,
    REPLY_SENT = 2
};

typedef struct ipc_msg {
    unsigned char len;
    unsigned char channel;
    unsigned char data[0xfe];
    int reply;
    int rcvid;
} ipc_msg_t;

typedef struct client {
    iofunc_ocb_t hdr;
    int reader;
    int rcvid;
    int nbytes;
    strbuf_t text;
    unsigned char mode;
} client_t;

typedef struct channel {
    iofunc_attr_t attr;
    iofunc_notify_t notify[3];
    unsigned char priority;
    unsigned id;
    int pulseCode;
    int clientsCode;
    queue_t *rxQueue;
    queue_t *txQueue;
    int txReader;
    list_t *clients;
    unsigned char clientCount;
    unsigned char rxOn;
    unsigned char txOn;
    char name[100];
    int resmgrId;
    unsigned char trace;
    char dump[100];
} channel_t;

extern channel_t *channels __asm__("d_08052114");
extern dispatch_t *dispatch __asm__("d_0805211c");
extern channel_t debugChannel __asm__("d_080521b0");
extern int channelCoid __asm__("d_08052318");
extern iofunc_mount_t channelMount __asm__("d_08051d9c");

int commIsOn(void) __asm__("FUN_08048aa0");
void commOn(void) __asm__("FUN_080489e0");
void commOff(void) __asm__("FUN_08049160");
int channelCreate(void) __asm__("FUN_08048500");
void channelDestroy(void) __asm__("FUN_08048760");
void channelLock(void) __asm__("FUN_08048ac0");
void channelUnlock(void) __asm__("FUN_08048ae0");
channel_t *channelGet(unsigned id) __asm__("FUN_08048b00");
void channelSetClients(channel_t *ch, unsigned char count) __asm__("FUN_08048f60");
void handlerWake(unsigned char data) __asm__("FUN_08046fc0");

int channelNotify(channel_t *ch) __asm__("FUN_08048f20");
void channelReply(int reply, int rcvid, int status) __asm__("FUN_080492c0");
int channelFlagWatchdog(unsigned char which) __asm__("FUN_08049440");
void channelCommand(const char *name, const char *args, void *data) __asm__("FUN_08048b60");
int resmgrRun(void) __asm__("FUN_08049640");

#endif
