#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>
#include <sys/select.h>
#include "libpal_bt.h"

void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int size);

#define GET16(p, i) ((unsigned short)(((p)[(i) + 1] << 8) | (p)[i]))

#define HCI_RESET 0x0c03
#define HCI_HOST_NUM_COMPLETED_PACKETS 0x0c35
#define HCI_VENDOR 0xfc00
#define HCI_EVENT_COMMAND_STATUS 0x0f
#define HCI_EVENT_VENDOR 0xff

#define BCCMD_VARID_BUILDID 0x2819
#define BCCMD_VARID_PS 0x7003

#define CHECK_OK 0
#define CHECK_FAILED 18

#define BSS_OK 0
#define BSS_NO_MEMORY 12

#define PACKET_COMMAND 1
#define PACKET_ACL 4
#define PACKET_SCO 8
#define PACKET_LAST 2

#define H4_COMMAND 1
#define H4_ACL 2
#define H4_SCO 3
#define H4_EVENT 4

#define UART_EVENT_READ 1
#define UART_EVENT_WRITE 2
#define UART_EVENT_START 3

#define WAKE_STOP 0x01
#define WAKE_WRITE 0x04
#define WAKE_DELAY 0x80

#define TX_BUFFER_SIZE 0x1000
#define RX_BUFFER_SIZE 0x4000

typedef struct {
    unsigned char code;
    unsigned char *data;
} HciEvent;

typedef struct {
    int status;
    int reserved;
    HciEvent *event;
} HciReply;

typedef struct {
    unsigned short opcode;
    unsigned char length;
    unsigned char *params;
    unsigned char reply;
    int (*check)(HciReply *reply);
    void (*done)(void);
} Command;

typedef struct {
    int type;
    unsigned char count;
    Command *commands;
} CommandList;

typedef struct {
    int type;
    unsigned int step;
    int opcode;
    unsigned char length;
    unsigned char *params;
    unsigned char reply;
} DiagAction;

typedef struct {
    unsigned char *data;
    unsigned int head;
    unsigned int tail;
    unsigned int size;
    unsigned int free;
    StarRec_PAL_Mutex mutex;
    StarRec_PAL_Sema sema;
} Ring;

typedef void (*UartCallback)(unsigned char event);

int transportInit(void (*notify)(int event, int arg));
int transportDeinit(void);
unsigned char getStartupCommandList(CommandList **list);
unsigned char getShutdownCommandList(CommandList **list);
unsigned char getDiagCommandList(CommandList **list);
unsigned int getRadioType(void);
void uartSetSpeed(unsigned short speed);
int uartOpen(UartCallback callback);
int uartClose(void);

int StarRec_PAL_BT_TransportInit(void (*notify)(int event, int arg))
{
    return transportInit(notify);
}

int StarRec_PAL_BT_TransportDeinit(void)
{
    return transportDeinit();
}

int StarRec_PAL_BT_GetStartupCommandList(CommandList **list)
{
    return getStartupCommandList(list);
}

int StarRec_PAL_BT_GetShutdownCommandList(CommandList **list)
{
    return getShutdownCommandList(list);
}

int StarRec_PAL_BT_GetDiagCommandList(CommandList **list)
{
    return getDiagCommandList(list);
}

void StarRec_PAL_BT_RegisterBssFunctions(BssFunctions *functions)
{
    bssCallbacks = functions;
}

void StarRec_PAL_BT_DeregisterBssFunctions(void)
{
    bssCallbacks = NULL;
}

int StarRec_PAL_BT_StopHw(void)
{
    return StarRec_PAL_MutexWait(hciMutex) == 0 ? 0 : -1;
}

int StarRec_PAL_BT_ResumeHw(void)
{
    return StarRec_PAL_MutexSignal(hciMutex) == 0 ? 0 : -1;
}

int StarRec_PAL_BT_Init(void)
{
    return StarRec_PAL_MutexInit(&hciMutex) == 0 ? 0 : -1;
}

int StarRec_PAL_BT_Deinit(void)
{
    return StarRec_PAL_MutexDeInit(&hciMutex) == 0 ? 0 : -1;
}

void bssFatal(void)
{
    if (bssCallbacks != NULL)
        bssCallbacks->fatal();
}

int bssRegisterTransport(void *driver)
{
    if (bssCallbacks != NULL)
        return bssCallbacks->registerTransport(driver);
    return 1;
}

void bssSendDone(TxPacket *packet)
{
    if (bssCallbacks != NULL)
        bssCallbacks->sendDone();
}

void bssReceived(RxPacket *packet, int arg)
{
    if (bssCallbacks != NULL)
        bssCallbacks->received(packet, arg);
}

void bssLock(void)
{
    if (bssCallbacks != NULL)
        bssCallbacks->lock();
}

void bssUnlock(void)
{
    if (bssCallbacks != NULL)
        bssCallbacks->unlock();
}

void bssSet(void *dst, unsigned char value, int size)
{
    if (bssCallbacks != NULL)
        bssCallbacks->set(dst, value, size);
}

void bssCopy(void *dst, void *src, int size)
{
    if (bssCallbacks != NULL)
        bssCallbacks->copy(dst, src, size);
}

void bssTimerStart(Timer *timer, int ms, int arg)
{
    if (bssCallbacks != NULL)
        bssCallbacks->timerStart(timer, ms, arg);
}

void bssTimerStop(Timer *timer, int arg)
{
    if (bssCallbacks != NULL)
        bssCallbacks->timerStop(timer, arg);
}

int bssAlloc(RxPacket **packet, unsigned short handle, unsigned short size, unsigned char type)
{
    if (bssCallbacks != NULL)
        return bssCallbacks->alloc(packet, handle, size, type);
    return 1;
}

void bssEnqueue(void *queue, TxPacket *packet)
{
    if (bssCallbacks != NULL)
        bssCallbacks->enqueue(queue, packet);
}

TxPacket *bssDequeue(void *queue)
{
    if (bssCallbacks != NULL)
        return bssCallbacks->dequeue(queue);
    return NULL;
}

char *bssGetOption(char *buffer, int size, const char *name, char *fallback)
{
    if (bssCallbacks != NULL)
        return bssCallbacks->getOption(buffer, size, name, fallback);
    return fallback;
}

int getFlowControl(void)
{
    return 1;
}

int getSpeedOption(void)
{
    return 0;
}

unsigned int getRadioType(void)
{
    return 15;
}

int getPowerOption(void)
{
    return 0;
}

unsigned char diagSetCommand[] = {
    0xc2, 0x02, 0x00, 0x09, 0x00, 0x05, 0x06, 0x29, 0x48, 0x00, 0x00, 0x11, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00,
};

unsigned char pskeyUartBaudRate[] = {
    0xc2, 0x02, 0x00, 0x09, 0x00, 0x01, 0x00, 0x03, 0x70, 0x00, 0x00, 0xbe, 0x01, 0x01, 0x00, 0x00,
    0x00, 0xd8, 0x01,
};

unsigned char pskeyBdAddr[] = {
    0xc2, 0x02, 0x00, 0x0c, 0x00, 0x01, 0x00, 0x03, 0x70, 0x00, 0x00, 0x01, 0x00, 0x04, 0x00, 0x00,
    0x00, 0x00, 0x00, 0xa5, 0xa5, 0x5b, 0x00, 0x02, 0x00,
};

static const unsigned char pskeyLocalFeatures[] = {
    0xc2, 0x02, 0x00, 0x0c, 0x00, 0x03, 0x00, 0x03, 0x70, 0x00, 0x00, 0xef, 0x00, 0x04, 0x00, 0x00,
    0x00, 0xbf, 0xfe, 0x8f, 0x7e, 0x98, 0x19, 0x00, 0x00,
};

const unsigned char diagGetCommand[] = {
    0xc2, 0x00, 0x00, 0x09, 0x00, 0x06, 0x07, 0x07, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00,
};

const unsigned char pskey212e[] = {
    0xc2, 0x02, 0x00, 0x21, 0x00, 0x00, 0x00, 0x03, 0x70, 0x00, 0x00, 0x2e, 0x21, 0x19, 0x00, 0x00,
    0x00, 0x01, 0x00, 0x3c, 0x9e, 0x17, 0x01, 0x18, 0x01, 0x2b, 0xff, 0x0e, 0xff, 0x00, 0x97, 0x18,
    0x3a, 0x9e, 0x00, 0x84, 0x00, 0xf0, 0x0a, 0x1b, 0x07, 0x16, 0x00, 0xa4, 0x0f, 0x18, 0x00, 0x2b,
    0xff, 0x0e, 0xff, 0x00, 0x9e, 0x18, 0x3f, 0xe2, 0x00, 0x14, 0x01, 0x3c, 0x10, 0x0e, 0xfe, 0xe3,
    0xff, 0x60, 0x8e,
};

const unsigned char pskey2130[] = {
    0xc2, 0x02, 0x00, 0x13, 0x00, 0x00, 0x00, 0x03, 0x70, 0x00, 0x00, 0x30, 0x21, 0x0b, 0x00, 0x00,
    0x00, 0x03, 0x00, 0xf1, 0x6d, 0x27, 0xfe, 0x27, 0xfd, 0x18, 0x02, 0x2b, 0xff, 0x0e, 0xff, 0x00,
    0x6e, 0x18, 0xf4, 0xe2, 0x00, 0x05, 0x40,
};

const unsigned char pskey212f[] = {
    0xc2, 0x02, 0x00, 0x26, 0x00, 0x00, 0x00, 0x03, 0x70, 0x00, 0x00, 0x2f, 0x21, 0x1e, 0x00, 0x00,
    0x00, 0x02, 0x00, 0x42, 0x97, 0x17, 0x06, 0xf0, 0x0e, 0x17, 0x01, 0x18, 0x01, 0x2b, 0xff, 0x0e,
    0xff, 0x00, 0x92, 0x18, 0x09, 0x9e, 0x00, 0x27, 0x03, 0xf0, 0x0b, 0x14, 0x00, 0x3c, 0x08, 0x0e,
    0xfe, 0xe3, 0xff, 0x18, 0x01, 0x2b, 0xff, 0x0e, 0xff, 0x00, 0x97, 0x18, 0x46, 0xe2, 0x00, 0x18,
    0x01, 0x2b, 0xff, 0x0e, 0xff, 0x00, 0x97, 0x18, 0x4f, 0xe2, 0x00, 0x3a, 0xeb,
};

const unsigned char pskey00ac[] = {
    0xc2, 0x02, 0x00, 0x11, 0x00, 0x00, 0x00, 0x03, 0x70, 0x00, 0x00, 0xac, 0x00, 0x09, 0x00, 0x00,
    0x00, 0x00, 0x1a, 0x14, 0x17, 0x00, 0x01, 0x25, 0xe8, 0x14, 0x02, 0x00, 0x01, 0x25, 0xe7, 0xe2,
    0x00, 0x1e, 0x07,
};

const unsigned char pskey2133[] = {
    0xc2, 0x02, 0x00, 0x15, 0x00, 0x00, 0x00, 0x03, 0x70, 0x00, 0x00, 0x33, 0x21, 0x0d, 0x00, 0x00,
    0x00, 0x02, 0x00, 0x61, 0x3b, 0x14, 0x01, 0x18, 0x01, 0x2b, 0xff, 0x0e, 0xff, 0x00, 0xe0, 0x18,
    0x22, 0x9e, 0x00, 0x3c, 0x09, 0x0e, 0xfe, 0xe3, 0xff, 0xea, 0xc6,
};

const unsigned char pskey00b2[] = {
    0xc2, 0x02, 0x00, 0x24, 0x00, 0x00, 0x00, 0x03, 0x70, 0x00, 0x00, 0xb2, 0x00, 0x1c, 0x00, 0x00,
    0x00, 0x13, 0x03, 0x80, 0x02, 0xf0, 0x10, 0x00, 0xf2, 0x15, 0x85, 0x84, 0x01, 0xf0, 0x06, 0x1b,
    0x05, 0x16, 0x60, 0x77, 0x07, 0x84, 0x0a, 0xfc, 0x0d, 0x18, 0x00, 0x2b, 0xfe, 0x00, 0xc2, 0x18,
    0x19, 0x2b, 0xff, 0xe0, 0x08, 0x18, 0x00, 0x2b, 0xfe, 0x00, 0xc2, 0x18, 0xff, 0x2b, 0xff, 0xe0,
    0x02, 0x3c, 0x0c, 0x0e, 0xfe, 0xe3, 0xff, 0x4b, 0x44,
};

const unsigned char pskey2132[] = {
    0xc2, 0x02, 0x00, 0x4a, 0x00, 0x00, 0x00, 0x03, 0x70, 0x00, 0x00, 0x32, 0x21, 0x42, 0x00, 0x00,
    0x00, 0x01, 0x00, 0x1f, 0xf6, 0x00, 0xf9, 0x99, 0xb5, 0xf0, 0x37, 0x0a, 0xfe, 0x3c, 0xff, 0x14,
    0x01, 0x00, 0xf9, 0x25, 0xb5, 0x10, 0x01, 0x00, 0xf8, 0x14, 0x46, 0x18, 0x06, 0x38, 0x06, 0x38,
    0x06, 0x00, 0xfd, 0x38, 0x7a, 0x26, 0x01, 0x22, 0x00, 0x5c, 0x02, 0x2d, 0xe1, 0x15, 0xe1, 0x18,
    0x00, 0x2b, 0xff, 0x0e, 0xff, 0x00, 0xf8, 0x18, 0xdf, 0x9e, 0x00, 0x10, 0x00, 0x00, 0xf9, 0x21,
    0xb5, 0x00, 0xf0, 0x21, 0xff, 0x27, 0xff, 0x10, 0x01, 0x00, 0xf6, 0x14, 0x1f, 0x18, 0x06, 0x38,
    0x06, 0x38, 0x06, 0x00, 0xfd, 0x38, 0x7a, 0x26, 0x01, 0x22, 0x00, 0x17, 0xff, 0x84, 0x00, 0xf4,
    0x09, 0x3c, 0x04, 0x0e, 0xfe, 0x18, 0x00, 0x2b, 0xfe, 0x0e, 0xfe, 0x00, 0x5b, 0x18, 0x9c, 0xe2,
    0x00, 0x3c, 0x04, 0x0e, 0xfe, 0xe3, 0xff, 0x18, 0x00, 0x2b, 0xf1, 0x0e, 0xf1, 0x00, 0xf8, 0x18,
    0x4c, 0xe2, 0x00, 0x5a, 0xb7,
};

const unsigned char pskey2131[] = {
    0xc2, 0x02, 0x00, 0x21, 0x00, 0x00, 0x00, 0x03, 0x70, 0x00, 0x00, 0x31, 0x21, 0x19, 0x00, 0x00,
    0x00, 0x01, 0x00, 0x5c, 0x1e, 0x10, 0x00, 0x21, 0x05, 0x00, 0xf0, 0x19, 0x3d, 0x12, 0x30, 0x00,
    0xf0, 0x19, 0x3c, 0x16, 0x31, 0xf4, 0x03, 0x16, 0x32, 0xf0, 0x02, 0x22, 0x30, 0x00, 0xf0, 0x15,
    0x3c, 0x00, 0xf0, 0x11, 0x3d, 0x18, 0x00, 0x2b, 0xff, 0x0e, 0xff, 0x00, 0x1e, 0x18, 0x60, 0xe2,
    0x00, 0x1e, 0xef,
};

const unsigned char pskey00b4[] = {
    0xc2, 0x02, 0x00, 0x12, 0x00, 0x03, 0x00, 0x03, 0x70, 0x00, 0x00, 0xb4, 0x00, 0x0a, 0x00, 0x00,
    0x00, 0x02, 0x00, 0x64, 0xb2, 0x14, 0x14, 0x18, 0x01, 0x2b, 0xff, 0x0e, 0xff, 0x00, 0xb2, 0x18,
    0x67, 0xe2, 0x00, 0xff, 0x27,
};

const unsigned char pskey00af[] = {
    0xc2, 0x02, 0x00, 0x0f, 0x00, 0x03, 0x00, 0x03, 0x70, 0x00, 0x00, 0xaf, 0x00, 0x07, 0x00, 0x00,
    0x00, 0x15, 0x09, 0x84, 0x01, 0xf2, 0x00, 0x14, 0x02, 0x25, 0x09, 0xe2, 0x00, 0x19, 0xf0,
};

const unsigned char pskey00a7[] = {
    0xc2, 0x02, 0x00, 0x18, 0x00, 0x03, 0x00, 0x03, 0x70, 0x00, 0x00, 0xa7, 0x00, 0x10, 0x00, 0x00,
    0x00, 0x13, 0x05, 0xf6, 0x00, 0x00, 0xff, 0x11, 0x53, 0x00, 0xe7, 0x15, 0xb0, 0xf0, 0x04, 0x00,
    0xff, 0xc0, 0xff, 0xe0, 0x03, 0x00, 0x01, 0xb0, 0x00, 0x00, 0xff, 0x21, 0x53, 0xe2, 0x00, 0x45,
    0xbc,
};

const unsigned char pskey00bb[] = {
    0xc2, 0x02, 0x00, 0x14, 0x00, 0x03, 0x00, 0x03, 0x70, 0x00, 0x00, 0xbb, 0x00, 0x0c, 0x00, 0x00,
    0x00, 0x02, 0x00, 0xc1, 0x0e, 0x18, 0x00, 0x2b, 0xff, 0x0e, 0xff, 0x00, 0x68, 0x18, 0xa7, 0x9e,
    0x00, 0x3c, 0x02, 0x0e, 0xfe, 0xe3, 0xff, 0xd4, 0xea,
};

const unsigned char pskey00b5[] = {
    0xc2, 0x02, 0x00, 0x1b, 0x00, 0x03, 0x00, 0x03, 0x70, 0x00, 0x00, 0xb5, 0x00, 0x13, 0x00, 0x00,
    0x00, 0x01, 0x00, 0xc6, 0xf4, 0x0a, 0xfe, 0x2b, 0xff, 0x3c, 0xfb, 0x84, 0x37, 0xe4, 0x03, 0x10,
    0x00, 0xe0, 0x02, 0x10, 0x01, 0x00, 0xe7, 0x21, 0xb0, 0x18, 0x00, 0x2b, 0xff, 0x0e, 0xff, 0x00,
    0xf5, 0x18, 0xc9, 0xe2, 0x00, 0xb9, 0x86,
};

const unsigned char pskey00b6[] = {
    0xc2, 0x02, 0x00, 0x1b, 0x00, 0x03, 0x00, 0x03, 0x70, 0x00, 0x00, 0xb6, 0x00, 0x13, 0x00, 0x00,
    0x00, 0x01, 0x00, 0xbf, 0x23, 0x00, 0xe7, 0x15, 0xb0, 0xf0, 0x04, 0x00, 0xff, 0xc0, 0xff, 0xe0,
    0x03, 0x00, 0x01, 0xb0, 0x00, 0x21, 0xe7, 0x15, 0xe5, 0x18, 0x00, 0x2b, 0xff, 0x0e, 0xff, 0x00,
    0x24, 0x18, 0xd7, 0xe2, 0x00, 0x30, 0x7d,
};

const unsigned char pskey00ba[] = {
    0xc2, 0x02, 0x00, 0x4f, 0x00, 0x03, 0x00, 0x03, 0x70, 0x00, 0x00, 0xba, 0x00, 0x47, 0x00, 0x00,
    0x00, 0x01, 0x00, 0xf3, 0x03, 0x14, 0x14, 0x00, 0xde, 0x25, 0xbc, 0x00, 0xe0, 0x15, 0x6b, 0x00,
    0xa0, 0x54, 0xdd, 0x00, 0xde, 0x25, 0xbd, 0x00, 0xde, 0x19, 0xbd, 0x00, 0xa0, 0x38, 0x13, 0x14,
    0x08, 0x26, 0x00, 0x14, 0x01, 0x00, 0xfe, 0x25, 0x8c, 0x00, 0x04, 0x14, 0x3e, 0x00, 0xfe, 0x25,
    0x8d, 0x00, 0xfe, 0x15, 0x8e, 0x34, 0x37, 0x00, 0xfe, 0x25, 0x8e, 0x18, 0x00, 0x2b, 0xff, 0x0e,
    0xff, 0x00, 0x04, 0x18, 0xf9, 0xe2, 0x00, 0x2b, 0xff, 0x84, 0x00, 0xec, 0x11, 0x11, 0x98, 0x00,
    0x40, 0xc0, 0x00, 0x21, 0xe9, 0x10, 0x00, 0x25, 0x90, 0x15, 0x98, 0x00, 0x40, 0xc4, 0x00, 0xd5,
    0xe9, 0xf0, 0x05, 0x30, 0x01, 0x00, 0x40, 0x80, 0x01, 0xfc, 0xf8, 0xe3, 0xff, 0x08, 0x00, 0x00,
    0x00, 0xe3, 0xff, 0x14, 0x01, 0x00, 0xfe, 0x25, 0x8c, 0x00, 0x04, 0x14, 0xf3, 0x00, 0xfe, 0x25,
    0x8d, 0x00, 0xfe, 0x15, 0x8e, 0x54, 0x37, 0x00, 0xfe, 0x25, 0x8e, 0xe3, 0xff, 0x9c, 0x32,
};

const unsigned char pskey0097[] = {
    0xc2, 0x02, 0x00, 0x2f, 0x00, 0x03, 0x00, 0x03, 0x70, 0x00, 0x00, 0x97, 0x00, 0x27, 0x00, 0x00,
    0x00, 0x5c, 0x04, 0x2b, 0x03, 0x0a, 0x02, 0x14, 0x00, 0x27, 0x00, 0x00, 0x21, 0x34, 0xb4, 0x18,
    0x00, 0x2b, 0x01, 0x0e, 0x01, 0x00, 0xf1, 0x18, 0x40, 0x9e, 0x00, 0x84, 0x00, 0xf4, 0x10, 0x25,
    0xf2, 0x19, 0xf2, 0x16, 0x01, 0x12, 0x00, 0x1b, 0x00, 0x3b, 0x00, 0x3b, 0x00, 0x00, 0xfd, 0x38,
    0x7a, 0x22, 0x00, 0x26, 0x01, 0x15, 0xf2, 0x00, 0xa0, 0x54, 0xfe, 0x26, 0x02, 0x17, 0x00, 0x34,
    0x01, 0x27, 0x00, 0x84, 0x08, 0xfc, 0xe3, 0x0e, 0x02, 0x3c, 0x04, 0xe3, 0xff, 0x03, 0xfe,
};

const unsigned char pskey00b7[] = {
    0xc2, 0x02, 0x00, 0x29, 0x00, 0x03, 0x00, 0x03, 0x70, 0x00, 0x00, 0xb7, 0x00, 0x21, 0x00, 0x00,
    0x00, 0x01, 0x00, 0xe3, 0x2a, 0x11, 0x95, 0xc0, 0xfd, 0x15, 0x95, 0x21, 0x95, 0x11, 0x97, 0x00,
    0x40, 0xb0, 0x00, 0x21, 0x97, 0x11, 0x61, 0xb0, 0x04, 0x21, 0x61, 0x00, 0xff, 0x11, 0x52, 0xb0,
    0x01, 0x00, 0xff, 0x21, 0x52, 0x25, 0x95, 0x14, 0x00, 0x18, 0x00, 0x2b, 0xff, 0x0e, 0xff, 0x00,
    0x59, 0x18, 0x86, 0x9e, 0x00, 0x18, 0x00, 0x2b, 0xff, 0x0e, 0xff, 0x00, 0x2b, 0x18, 0xe7, 0xe2,
    0x00, 0xab, 0xc1,
};

const unsigned char pskey00b9[] = {
    0xc2, 0x02, 0x00, 0x29, 0x00, 0x03, 0x00, 0x03, 0x70, 0x00, 0x00, 0xb9, 0x00, 0x21, 0x00, 0x00,
    0x00, 0x02, 0x00, 0xbf, 0xb6, 0x17, 0x01, 0x00, 0xb8, 0x84, 0xe1, 0xf4, 0x07, 0x00, 0xb8, 0x84,
    0xf1, 0xf4, 0x04, 0x00, 0xb8, 0x84, 0x17, 0xf0, 0x12, 0x00, 0xe3, 0x19, 0xb5, 0xf4, 0x06, 0x12,
    0x14, 0xb2, 0x15, 0xf0, 0x0c, 0x1a, 0x00, 0xf0, 0xfc, 0x3c, 0xfc, 0x14, 0x00, 0x27, 0x03, 0x18,
    0x01, 0x2b, 0xff, 0x0e, 0xff, 0x00, 0x44, 0x18, 0x78, 0xe2, 0x00, 0x3c, 0x04, 0x0e, 0xfe, 0xe3,
    0xff, 0xd3, 0x8c,
};

const unsigned char pskey00b8[] = {
    0xc2, 0x02, 0x00, 0x38, 0x00, 0x03, 0x00, 0x03, 0x70, 0x00, 0x00, 0xb8, 0x00, 0x30, 0x00, 0x00,
    0x00, 0x02, 0x00, 0x16, 0x84, 0x1b, 0x03, 0x16, 0x42, 0xf4, 0x22, 0x16, 0x43, 0x84, 0x06, 0xf0,
    0x1f, 0x15, 0x90, 0xc4, 0x08, 0xf0, 0x16, 0x11, 0x95, 0x15, 0x95, 0xc4, 0xfd, 0x25, 0x95, 0x15,
    0x90, 0xb4, 0x08, 0x25, 0x90, 0x15, 0x97, 0xb4, 0x01, 0x25, 0x97, 0x00, 0xff, 0x15, 0x6f, 0xc4,
    0xfd, 0x00, 0xff, 0x25, 0x6f, 0x00, 0xff, 0x15, 0x53, 0xb4, 0x20, 0x00, 0xff, 0x25, 0x53, 0x21,
    0x95, 0x18, 0x01, 0x2b, 0xff, 0x0e, 0xff, 0x00, 0x84, 0x18, 0x12, 0xe2, 0x00, 0x13, 0x01, 0x30,
    0x3f, 0x21, 0xe7, 0x18, 0x01, 0x2b, 0xff, 0x0e, 0xff, 0x00, 0x84, 0x18, 0x19, 0xe2, 0x00, 0x46,
    0x5d,
};

static const unsigned char warmResetCommand[] = {
    0xc2, 0x02, 0x00, 0x09, 0x00, 0x04, 0x00, 0x02, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00,
};

static const unsigned char pskey002d[] = {
    0xc2, 0x02, 0x00, 0x09, 0x00, 0x01, 0x00, 0x03, 0x70, 0x00, 0x00, 0x2d, 0x00, 0x01, 0x00, 0x00,
    0x00, 0x03, 0x00,
};

static const unsigned char pskey0021[] = {
    0xc2, 0x02, 0x00, 0x09, 0x00, 0x01, 0x00, 0x03, 0x70, 0x00, 0x00, 0x21, 0x00, 0x01, 0x00, 0x00,
    0x00, 0x03, 0x00,
};

static const unsigned char pskey0017[] = {
    0xc2, 0x02, 0x00, 0x09, 0x00, 0x01, 0x00, 0x03, 0x70, 0x00, 0x00, 0x17, 0x00, 0x01, 0x00, 0x00,
    0x00, 0x03, 0x00,
};

const unsigned char pskey001e[] = {
    0xc2, 0x02, 0x00, 0x2b, 0x00, 0x01, 0x00, 0x03, 0x70, 0x00, 0x00, 0x1e, 0x00, 0x23, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3f, 0x00, 0x40, 0x00, 0xe5, 0x00, 0x06, 0x00, 0x00, 0x00,
    0x3f, 0x00, 0x46, 0x00, 0xea, 0x00, 0x0d, 0x00, 0x00, 0x00, 0x3f, 0x00, 0x4d, 0x00, 0xef, 0x00,
    0x14, 0x00, 0x00, 0x00, 0x3f, 0x00, 0x54, 0x00, 0xf3, 0x00, 0x1d, 0x00, 0x00, 0x00, 0x3f, 0x00,
    0x5d, 0x00, 0xf8, 0x00, 0x26, 0x00, 0x00, 0x00, 0x3f, 0x00, 0x66, 0x00, 0xfd, 0x00, 0x32, 0x00,
    0x00, 0x00, 0x3f, 0x00, 0x74, 0x00, 0x04,
};

const unsigned char pskey0031[] = {
    0xc2, 0x02, 0x00, 0x30, 0x00, 0x01, 0x00, 0x03, 0x70, 0x00, 0x00, 0x31, 0x00, 0x28, 0x00, 0x00,
    0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x3f, 0x00, 0x46, 0x00, 0xe7, 0x00, 0x07, 0x00, 0x00, 0x00,
    0x3f, 0x00, 0x48, 0x00, 0xeb, 0x00, 0x0d, 0x00, 0x00, 0x00, 0x3f, 0x00, 0x4b, 0x00, 0xef, 0x00,
    0x15, 0x00, 0x00, 0x00, 0x3f, 0x00, 0x4d, 0x00, 0xf3, 0x00, 0x1c, 0x00, 0x00, 0x00, 0x3f, 0x00,
    0x51, 0x00, 0xf7, 0x00, 0x23, 0x00, 0x00, 0x00, 0x3f, 0x00, 0x56, 0x00, 0xfb, 0x00, 0x2b, 0x00,
    0x00, 0x00, 0x3f, 0x00, 0x5c, 0x00, 0xff, 0x00, 0x33, 0x00, 0x00, 0x00, 0x3f, 0x00, 0x61, 0x00,
    0x03,
};

const unsigned char pskey01c9[] = {
    0xc2, 0x02, 0x00, 0x09, 0x00, 0x01, 0x00, 0x03, 0x70, 0x00, 0x00, 0xc9, 0x01, 0x01, 0x00, 0x00,
    0x00, 0x01, 0x00,
};

static const unsigned char pskey022b[] = {
    0xc2, 0x02, 0x00, 0x09, 0x00, 0x98, 0x76, 0x03, 0x70, 0x00, 0x00, 0x2b, 0x02, 0x01, 0x00, 0x00,
    0x00, 0x00, 0x03,
};

static const unsigned char pskey01b6[] = {
    0xc2, 0x02, 0x00, 0x09, 0x00, 0x00, 0x00, 0x03, 0x70, 0x00, 0x00, 0xb6, 0x01, 0x01, 0x00, 0x00,
    0x00, 0x60, 0x00,
};

static const unsigned char pskey01b3[] = {
    0xc2, 0x02, 0x00, 0x0a, 0x00, 0x01, 0x00, 0x03, 0x70, 0x00, 0x00, 0xb3, 0x01, 0x02, 0x00, 0x00,
    0x00, 0x00, 0x08, 0x04, 0x00,
};

const unsigned char pskey0191[] = {
    0xc2, 0x02, 0x00, 0x12, 0x00, 0x01, 0x00, 0x03, 0x70, 0x00, 0x00, 0x91, 0x01, 0x0a, 0x00, 0x00,
    0x00, 0xd8, 0x01, 0x06, 0x00, 0xfa, 0x00, 0x14, 0x00, 0x04, 0x00, 0x00, 0x00, 0x04, 0x00, 0x1e,
    0x00, 0x64, 0x00, 0x0a, 0x00,
};

static const unsigned char buildIdCommand[] = {
    0xc2, 0x00, 0x00, 0x09, 0x00, 0x01, 0x00, 0x19, 0x28, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00,
};

static const unsigned char pskeyAnaFreq[] = {
    0xc2, 0x02, 0x00, 0x09, 0x00, 0x02, 0x00, 0x03, 0x70, 0x00, 0x00, 0xfe, 0x01, 0x01, 0x00, 0x00,
    0x00, 0x90, 0x65,
};

static const unsigned char resetParams[] = {
    0x00,
};

static DiagAction diagAction;
static int diagLast;
static int (*diagStep)(DiagAction *action);
static int diagUnused[2];

static int diagReadStep(DiagAction *action)
{
    int ret = 0;
    int i = 1;

    if (action->type == 0)
        action->step = 0;
    for (; i > 0; i--) {
        switch (action->step) {
        case 0:
            action->type = 1;
            action->step++;
            action->opcode = HCI_VENDOR;
            action->length = sizeof(diagSetCommand);
            action->params = diagSetCommand;
            action->reply = HCI_EVENT_VENDOR;
            break;
        case 2:
            action->type = 3;
            action->length = 10;
            action->step++;
            break;
        case 3:
            action->type = 1;
            action->step++;
            action->opcode = HCI_VENDOR;
            action->length = sizeof(diagGetCommand);
            action->params = (unsigned char *)diagGetCommand;
            action->reply = HCI_EVENT_VENDOR;
            break;
        case 1:
        case 4:
            action->type = 2;
            action->step++;
            break;
        case 5:
            action->type = 0;
            if (action->params[15] > 95) {
                if (action->params[15] > 159)
                    return 2;
                return 3;
            }
            return 1;
        }
    }
    return ret;
}

int StarRec_PAL_BT_Query_Diag(int mode)
{
    diagLast = 0;
    diagStep = NULL;
    if (mode == 1) {
        diagStep = diagReadStep;
        return 2;
    }
    return 0;
}

void StarRec_PAL_BT_Set_Diag_init(int value)
{
}

int StarRec_PAL_BT_get_next_action(DiagAction **action)
{
    register int ret asm("r6");
    DiagAction *next = &diagAction;
    int (*step)(DiagAction *action) = diagStep;
    int last;

    *action = next;
    ret = -1;
    if (step != NULL) {
        last = diagLast;
        if (last != 0 && next->type != 0) {
            ret = 0;
        } else {
            next->type = last;
            ret = step(next);
        }
    }
    diagLast = diagAction.type;
    return ret;
}

static int checkReset(HciReply *reply)
{
    unsigned char *data = reply->event->data;
    int ret = 1;

    if (GET16(data, 1) == HCI_RESET && reply->status == 0)
        ret = 0;
    return ret;
}

static int checkAnaFreq(HciReply *reply)
{
    HciEvent *event = reply->event;
    unsigned char *data = event->data;

    if (event->code == HCI_EVENT_VENDOR && GET16(data, 17) == 0x6590 && GET16(data, 11) == 0x01fe)
        return CHECK_OK;
    return CHECK_FAILED;
}

int checkHostInterface(HciReply *reply)
{
    HciEvent *event = reply->event;
    unsigned char *data = event->data;

    if (event->code == HCI_EVENT_VENDOR && GET16(data, 17) == 0x01d8 && GET16(data, 11) == 0x0191)
        return CHECK_OK;
    return CHECK_FAILED;
}

int checkUartBaudRate(HciReply *reply)
{
    HciEvent *event = reply->event;
    unsigned char *data = event->data;

    if (event->code == HCI_EVENT_VENDOR && GET16(data, 11) == 0x01be)
        return CHECK_OK;
    return CHECK_FAILED;
}

static int checkPskey0031(HciReply *reply)
{
    HciEvent *event = reply->event;
    unsigned char *data = event->data;

    if (event->code == HCI_EVENT_VENDOR && (short)GET16(data, 9) == 0 && GET16(data, 11) == 0x0031)
        return CHECK_OK;
    return CHECK_FAILED;
}

int checkPskey001e(HciReply *reply)
{
    HciEvent *event = reply->event;
    unsigned char *data = event->data;

    if (event->code == HCI_EVENT_VENDOR && (short)GET16(data, 9) == 0 && GET16(data, 11) == 0x001e)
        return CHECK_OK;
    return CHECK_FAILED;
}

static int checkPskey0017(HciReply *reply)
{
    HciEvent *event = reply->event;
    unsigned char *data = event->data;

    if (event->code == HCI_EVENT_VENDOR && (short)GET16(data, 9) == 0 && GET16(data, 11) == 0x0017)
        return CHECK_OK;
    return CHECK_FAILED;
}

static int checkPskey0021(HciReply *reply)
{
    HciEvent *event = reply->event;
    unsigned char *data = event->data;

    if (event->code == HCI_EVENT_VENDOR && (short)GET16(data, 9) == 0 && GET16(data, 11) == 0x0021)
        return CHECK_OK;
    return CHECK_FAILED;
}

static int checkPskey002d(HciReply *reply)
{
    HciEvent *event = reply->event;
    unsigned char *data = event->data;

    if (event->code == HCI_EVENT_VENDOR && (short)GET16(data, 9) == 0 && GET16(data, 11) == 0x002d)
        return CHECK_OK;
    return CHECK_FAILED;
}

static int checkBdAddr(HciReply *reply)
{
    HciEvent *event = reply->event;
    unsigned char *data = event->data;

    if (event->code == HCI_EVENT_VENDOR && GET16(data, 11) == 0x0001)
        return CHECK_OK;
    return CHECK_FAILED;
}

static int checkPskey01b3(HciReply *reply)
{
    HciEvent *event = reply->event;
    unsigned char *data = event->data;

    if (event->code == HCI_EVENT_VENDOR && GET16(data, 11) == 0x01b3)
        return CHECK_OK;
    return CHECK_FAILED;
}

int checkPskey01c9(HciReply *reply)
{
    HciEvent *event = reply->event;
    unsigned char *data = event->data;

    if (event->code == HCI_EVENT_VENDOR && GET16(data, 17) == 1 && GET16(data, 11) == 0x01c9)
        return CHECK_OK;
    return CHECK_FAILED;
}

static int checkPskey01b6(HciReply *reply)
{
    HciEvent *event = reply->event;
    unsigned char *data = event->data;

    if (event->code == HCI_EVENT_VENDOR && GET16(data, 11) == 0x01b6)
        return CHECK_OK;
    return CHECK_FAILED;
}

static int checkNothing(HciReply *reply)
{
    return CHECK_OK;
}

static int checkWarmReset(HciReply *reply)
{
    HciEvent *event = reply->event;
    unsigned char *data = event->data;

    if (event->code == HCI_EVENT_COMMAND_STATUS && (short)GET16(data, 2) == 0)
        return CHECK_OK;
    return CHECK_FAILED;
}

static int uartSpeed;

static void applyUartSpeed(void)
{
    uartSetSpeed(uartSpeed);
}

static int checkPsSet(HciReply *reply)
{
    HciEvent *event = reply->event;
    unsigned char *data = event->data;

    if (event->code == HCI_EVENT_VENDOR && GET16(data, 7) == BCCMD_VARID_PS && (short)GET16(data, 9) == 0)
        return CHECK_OK;
    return CHECK_FAILED;
}

static int checkLocalFeatures(HciReply *reply)
{
    HciEvent *event = reply->event;
    unsigned char *data = event->data;

    if (event->code == HCI_EVENT_VENDOR && (short)GET16(data, 9) == 0 && GET16(data, 11) == 0x00ef)
        return CHECK_OK;
    return CHECK_FAILED;
}

int checkBuildId(HciReply *reply);

int buildId = 0;
static CommandList diagList = { 0 };
static CommandList shutdownList = { 0 };
static int uartSpeed = 0;
static CommandList startupList = { 0 };

static Command shutdownCommands[] = {
    { HCI_RESET, 0, (unsigned char *)resetParams, 1, checkReset, NULL },
};

static Command startupCommands[] = {
    { HCI_RESET, 0, NULL, 1, checkReset, NULL },
    { HCI_VENDOR, sizeof(buildIdCommand), (unsigned char *)buildIdCommand, 1, checkBuildId, NULL },
    { HCI_VENDOR, sizeof(pskeyAnaFreq), (unsigned char *)pskeyAnaFreq, 1, checkAnaFreq, NULL },
    { HCI_VENDOR, sizeof(pskey0191), (unsigned char *)pskey0191, 1, checkHostInterface, NULL },
    { HCI_VENDOR, sizeof(pskeyBdAddr), pskeyBdAddr, 1, checkBdAddr, NULL },
    { HCI_VENDOR, sizeof(pskey01b3), (unsigned char *)pskey01b3, 1, checkPskey01b3, NULL },
    { HCI_VENDOR, sizeof(pskey01c9), (unsigned char *)pskey01c9, 1, checkPskey01c9, NULL },
    { HCI_VENDOR, sizeof(pskey01b6), (unsigned char *)pskey01b6, 1, checkPskey01b6, NULL },
    { HCI_VENDOR, sizeof(pskey022b), (unsigned char *)pskey022b, 1, checkNothing, NULL },
    { HCI_VENDOR, sizeof(pskey0031), (unsigned char *)pskey0031, 1, checkPskey0031, NULL },
    { HCI_VENDOR, sizeof(pskey0017), (unsigned char *)pskey0017, 1, checkPskey0017, NULL },
    { HCI_VENDOR, sizeof(pskey0021), (unsigned char *)pskey0021, 1, checkPskey0021, NULL },
    { HCI_VENDOR, sizeof(pskey002d), (unsigned char *)pskey002d, 1, checkPskey002d, NULL },
    { HCI_VENDOR, sizeof(pskeyLocalFeatures), (unsigned char *)pskeyLocalFeatures, 1, checkLocalFeatures, NULL },
    { HCI_VENDOR, sizeof(pskey00b8), (unsigned char *)pskey00b8, 1, checkPsSet, NULL },
    { HCI_VENDOR, sizeof(pskey00b9), (unsigned char *)pskey00b9, 1, checkPsSet, NULL },
    { HCI_VENDOR, sizeof(pskey00b7), (unsigned char *)pskey00b7, 1, checkPsSet, NULL },
    { HCI_VENDOR, sizeof(pskey0097), (unsigned char *)pskey0097, 1, checkPsSet, NULL },
    { HCI_VENDOR, sizeof(pskey00ba), (unsigned char *)pskey00ba, 1, checkPsSet, NULL },
    { HCI_VENDOR, sizeof(pskey00b6), (unsigned char *)pskey00b6, 1, checkPsSet, NULL },
    { HCI_VENDOR, sizeof(pskey00b5), (unsigned char *)pskey00b5, 1, checkPsSet, NULL },
    { HCI_VENDOR, sizeof(pskey00bb), (unsigned char *)pskey00bb, 1, checkPsSet, NULL },
    { HCI_VENDOR, sizeof(pskey00a7), (unsigned char *)pskey00a7, 1, checkPsSet, NULL },
    { HCI_VENDOR, sizeof(pskey00af), (unsigned char *)pskey00af, 1, checkPsSet, NULL },
    { HCI_VENDOR, sizeof(pskey00b4), (unsigned char *)pskey00b4, 1, checkPsSet, NULL },
    { HCI_VENDOR, sizeof(warmResetCommand), (unsigned char *)warmResetCommand, 1, checkWarmReset, applyUartSpeed },
};

unsigned char getShutdownCommandList(CommandList **list)
{
    *list = &shutdownList;
    shutdownList.type = 3;
    shutdownList.count = sizeof(shutdownCommands) / sizeof(shutdownCommands[0]);
    shutdownList.commands = shutdownCommands;
    return shutdownList.count;
}

unsigned char getDiagCommandList(CommandList **list)
{
    *list = &diagList;
    diagList.type = 4;
    diagList.count = 0;
    diagList.commands = NULL;
    return diagList.count;
}

int readBdAddr(unsigned char *addr)
{
    unsigned char text[12];
    unsigned char value[8];
    FILE *file;
    unsigned char i = 0;
    int valid;

    file = fopen("/HBpersistence/bdaddr.txt", "r");
    if (file == NULL)
        return 1;
    fread(text, 1, sizeof(text), file);
    fclose(file);
    for (; i < sizeof(text); i++)
        ;
    valid = 1;
    for (i = 0; i < sizeof(text); i++) {
        if (text[i] >= '0' && text[i] <= '9') {
            text[i] -= '0';
        } else if (text[i] >= 'A' && text[i] <= 'F') {
            text[i] -= 'A' - 10;
        } else if (text[i] >= 'a' && text[i] <= 'f') {
            text[i] -= 'a' - 10;
        } else {
            valid = 0;
            break;
        }
    }
    if (valid == 1) {
        value[0] = (text[6] << 4) + text[7];
        value[1] = 0;
        value[2] = (text[10] << 4) + text[11];
        value[3] = (text[8] << 4) + text[9];
        value[4] = (text[4] << 4) + text[5];
        value[5] = 0;
        value[6] = (text[2] << 4) + text[3];
        value[7] = (text[0] << 4) + text[1];
        StarRec_PAL_memcpy(addr, value, sizeof(value));
        return 0;
    }
    return 1;
}

static inline int setUartBaudRate(int speed)
{
    if (speed == 1800) {
        pskeyUartBaudRate[17] = 0x7e;
        pskeyUartBaudRate[18] = 0x1d;
        return speed;
    }
    pskeyUartBaudRate[17] = 0xd8;
    pskeyUartBaudRate[18] = 0x01;
    return 115;
}

unsigned char getStartupCommandList(CommandList **list)
{
    char buffer[40];
    char *text;
    int speed;
    char c;

    *list = &startupList;
    startupList.type = 2;
    startupList.count = sizeof(startupCommands) / sizeof(startupCommands[0]);
    startupList.commands = startupCommands;
    readBdAddr(pskeyBdAddr + 17);
    text = bssGetOption(buffer, sizeof(buffer), "UART_BAUDRATE", "115");
    speed = 0;
    while ((c = *text++) != 0) {
        if (c >= '0' && c <= '9')
            speed = speed * 10 + c - '0';
    }
    uartSpeed = setUartBaudRate(speed);
    return startupList.count;
}

void setUartCommand(Command *command, int variant)
{
    int i;

    for (i = 0; i <= 25; i++, command++) {
        if (command->params == pskeyUartBaudRate || command->params == pskey0191) {
            if (variant == 2) {
                command->opcode = HCI_VENDOR;
                command->length = sizeof(pskey0191);
                command->params = (unsigned char *)pskey0191;
                command->reply = 1;
                command->check = checkHostInterface;
            } else if (variant == 4) {
                command->opcode = HCI_VENDOR;
                command->length = sizeof(pskeyUartBaudRate);
                command->params = pskeyUartBaudRate;
                command->reply = 1;
                command->check = checkUartBaudRate;
            }
            return;
        }
    }
}

void setPatchCommand(Command *command, const unsigned char *params, unsigned char length)
{
    command->opcode = HCI_VENDOR;
    command->length = length;
    command->params = (unsigned char *)params;
    command->reply = 1;
    command->check = checkPsSet;
}

void setNoPatchCommand(Command *command, const unsigned char *params, unsigned char length)
{
    command->opcode = HCI_VENDOR;
    command->length = length;
    command->params = (unsigned char *)params;
    command->reply = 1;
    command->check = checkPskey01c9;
}

unsigned int getBuildId(void)
{
    return buildId;
}

static inline void selectPatches(Command *commands, int build)
{
    int i;

    for (i = 0; i <= 25; i++) {
        if (build > 3163) {
            if (commands[i].params == pskey00b8)
                setPatchCommand(&commands[i], pskey2132, sizeof(pskey2132));
            if (commands[i].params == pskey00b9)
                setPatchCommand(&commands[i], pskey00b2, sizeof(pskey00b2));
            if (commands[i].params == pskey00b7)
                setPatchCommand(&commands[i], pskey2133, sizeof(pskey2133));
            if (commands[i].params == pskey0097)
                setPatchCommand(&commands[i], pskey00ac, sizeof(pskey00ac));
            if (commands[i].params == pskey00ba)
                setPatchCommand(&commands[i], pskey212f, sizeof(pskey212f));
            if (commands[i].params == pskey00b6)
                setPatchCommand(&commands[i], pskey2130, sizeof(pskey2130));
            if (commands[i].params == pskey00b5)
                setPatchCommand(&commands[i], pskey212e, sizeof(pskey212e));
            if (commands[i].params == pskey00bb)
                setPatchCommand(&commands[i], pskey2131, sizeof(pskey2131));
            if (commands[i].params == pskey00a7)
                setPatchCommand(&commands[i], pskey2131, sizeof(pskey2131));
            if (commands[i].params == pskey00af)
                setPatchCommand(&commands[i], pskey2131, sizeof(pskey2131));
            if (commands[i].params == pskey00b4)
                setPatchCommand(&commands[i], pskey2131, sizeof(pskey2131));
        } else {
            if (commands[i].params == pskey00b8)
                setNoPatchCommand(&commands[i], pskey01c9, sizeof(pskey01c9));
            if (commands[i].params == pskey00b9)
                setNoPatchCommand(&commands[i], pskey01c9, sizeof(pskey01c9));
            if (commands[i].params == pskey00b7)
                setNoPatchCommand(&commands[i], pskey01c9, sizeof(pskey01c9));
            if (commands[i].params == pskey0097)
                setNoPatchCommand(&commands[i], pskey01c9, sizeof(pskey01c9));
            if (commands[i].params == pskey00ba)
                setNoPatchCommand(&commands[i], pskey01c9, sizeof(pskey01c9));
            if (commands[i].params == pskey00b6)
                setNoPatchCommand(&commands[i], pskey01c9, sizeof(pskey01c9));
            if (commands[i].params == pskey00b5)
                setNoPatchCommand(&commands[i], pskey01c9, sizeof(pskey01c9));
            if (commands[i].params == pskey00bb)
                setNoPatchCommand(&commands[i], pskey01c9, sizeof(pskey01c9));
            if (commands[i].params == pskey00a7)
                setNoPatchCommand(&commands[i], pskey01c9, sizeof(pskey01c9));
            if (commands[i].params == pskey00af)
                setNoPatchCommand(&commands[i], pskey01c9, sizeof(pskey01c9));
            if (commands[i].params == pskey00b4)
                setNoPatchCommand(&commands[i], pskey01c9, sizeof(pskey01c9));
        }
    }
}

void selectCommands(Command *commands)
{
    unsigned int build = getBuildId();
    int i;

    if (build < 1528) {
        setUartCommand(commands, 2);
        for (i = 0; i <= 25; i++) {
            if (commands[i].params == pskey0031) {
                commands[i].opcode = HCI_VENDOR;
                commands[i].length = sizeof(pskey001e);
                commands[i].params = (unsigned char *)pskey001e;
                commands[i].reply = 1;
                commands[i].check = checkPskey001e;
            }
        }
    } else {
        setUartCommand(commands, 4);
    }
    if (build < 1528 || build > 3163)
        selectPatches(commands, build);
}

int checkBuildId(HciReply *reply)
{
    HciEvent *event = reply->event;
    unsigned char *data = event->data;

    if (event->code == HCI_EVENT_VENDOR && GET16(data, 7) == BCCMD_VARID_BUILDID) {
        buildId = GET16(data, 11);
        selectCommands(startupList.commands);
        return CHECK_OK;
    }
    return CHECK_FAILED;
}

int h4Init(void (*notify)(int event, int arg));
int h4Deinit(void);

int transportInit(void (*notify)(int event, int arg))
{
    int ret = 0;

    switch (getRadioType()) {
    case 3:
    case 7:
    case 8:
    case 10:
        break;
    default:
        ret = h4Init(notify);
        break;
    }
    return ret;
}

int transportDeinit(void)
{
    int ret = 0;

    switch (getRadioType()) {
    case 3:
    case 7:
    case 8:
    case 10:
        break;
    default:
        ret = h4Deinit();
        break;
    }
    return ret;
}

char *uartEventThreadName = "BT_UART_EVENT_THREAD";
int uartReadPending = 0;
static int uartWriting = 0;
static int wakePipe[2] = { 0, 0 };
static int uartFd = -1;
static Ring *rxRing = NULL;
static int stopPipe[2] = { 0, 0 };
static char hexDigits[16] = "0123456789ABCDEF";

static void *threadArg;
static StarRec_PAL_Thread eventThread;
static StarRec_PAL_Thread writeThread;
static unsigned char txBuffer[TX_BUFFER_SIZE];
static int txCount;
static int txOffset;
static struct termios savedOptions;
static UartCallback uartCallback;

static void wakeWriteThread(unsigned char reason)
{
    write(wakePipe[1], &reason, 1);
}

static int uartFlush(void)
{
    unsigned char *data = txBuffer + txOffset;
    int count = txCount;
    int written;

    if (!count)
        return -1;
    written = write(uartFd, data, count);
    if (written < 0)
        return count;
    txCount = txCount - written;
    txOffset = txOffset + written;
    if (txCount == 0)
        txOffset = 0;
    count -= written;
    return count;
}

void stopWriteThread(void)
{
    uartWriting = 0;
    wakeWriteThread(WAKE_STOP);
}

static int uartWrite(const unsigned char *data, unsigned short length)
{
    int remaining = length;
    int total = 0;
    int pending = 0;
    int count;
    int chunk;

    do {
        if (remaining > 0) {
            chunk = remaining;
            if (chunk > TX_BUFFER_SIZE - txCount)
                chunk = TX_BUFFER_SIZE - txCount;
            StarRec_PAL_memcpy(txBuffer + txCount, data, chunk);
            remaining -= chunk;
            total += chunk;
            data += chunk;
            txCount += chunk;
            if (remaining == 0)
                break;
        }
        count = uartFlush();
        if (count > 0)
            wakeWriteThread(WAKE_DELAY | WAKE_WRITE);
        pending = count;
    } while (count == 0);
    return (unsigned short)(total + (length == 0 && pending > 0));
}

void uartTrace(void)
{
}

void uartSetSpeed(unsigned short speed)
{
    char text[20];
    struct termios options;
    speed_t baud = 115200;

    tcdrain(uartFd);
    StarRec_PAL_msleep(50);
    switch (speed) {
    case 9:
        baud = 9600;
        break;
    case 38:
        baud = 38400;
        break;
    case 57:
        baud = 57600;
        break;
    case 115:
        baud = 115200;
        break;
    case 1800:
        baud = 1843200;
        break;
    case 3000:
        baud = 3000000;
        break;
    }
    if (tcgetattr(uartFd, &options) >= 0) {
        cfsetospeed(&options, baud);
        cfsetispeed(&options, baud);
        tcsetattr(uartFd, TCSADRAIN, &options);
    }
}

void uartWakeChip(void)
{
    if (getRadioType() == 15) {
        unsigned char command[4] = { 0x01, 0x05, 0x10, 0x00 };

        uartWrite(command, sizeof(command));
        uartWrite(command, 0);
        StarRec_PAL_msleep(1000);
    }
}

int isHexDigit(char c)
{
    int i;

    for (i = 0; i <= 15; i++) {
        if (hexDigits[i] == c)
            return 1;
    }
    return 0;
}

static inline int hexValue(char c)
{
    int i;

    for (i = 0; i <= 15; i++) {
        if (hexDigits[i] == c)
            return i;
    }
    return 0;
}

int parseHex(char *text)
{
    int value = 0;
    int valid = isHexDigit(*text);

    while (valid) {
        value = (value << 4) + hexValue(*text++);
        valid = isHexDigit(*text);
    }
    return value;
}

static int eventThreadExecute(void *arg)
{
    fd_set readFds;
    struct timeval tv;
    struct timeval *timeout;
    int fd;
    int n;

    uartCallback(UART_EVENT_START);
    for (;;) {
        /* uartReadPending is 0 after a fatal receive error or without packet buffers: then only
           stopPipe is watched, with a 2 ms timeout to look at uartReadPending again. */
        fd = uartFd;
        tv.tv_sec = 0;
        tv.tv_usec = 2000;
        timeout = &tv;
        FD_ZERO(&readFds);
        FD_SET(stopPipe[0], &readFds);
        if (uartReadPending == 1) {
            timeout = NULL;
            FD_SET(fd, &readFds);
        }
        n = select((fd >= stopPipe[0] ? fd : stopPipe[0]) + 1, &readFds, NULL, NULL, timeout);
        if (n == -1) {
            if (errno == EBADF) /* uartClose has closed uartFd */
                break;
        } else if (n != 0) {
            if (FD_ISSET(stopPipe[0], &readFds))
                break;
            /* only two descriptors: it was uartFd, so it was in the set (uartReadPending was 1) */
            bssLock();
            uartReadPending = 0;
            uartCallback(UART_EVENT_READ);
            bssUnlock();
        }
    }
    close(stopPipe[0]);
    stopPipe[0] = 0;
    return 0;
}

static int writeThreadExecute(void *arg)
{
    char text[40];
    unsigned char reason;
    fd_set readFds;
    fd_set writeFds;
    unsigned int flags = 0;
    register int state asm("r11");
    int running = 1;
    register int writing asm("r9");
    int more;

    do {
        read(wakePipe[0], &reason, 1);
        flags |= reason;
        if (flags & WAKE_STOP)
            break;
        if ((unsigned char)flags & WAKE_DELAY) {
            StarRec_PAL_msleep(1);
            flags &= (unsigned char)~WAKE_DELAY;
        }
        state = flags;
        do {
            FD_ZERO(&readFds);
            FD_ZERO(&writeFds);
            writing = state & WAKE_WRITE;
            FD_SET(wakePipe[0], &readFds);
            if (writing)
                FD_SET(uartFd, &writeFds);
            if (select((uartFd >= wakePipe[0] ? uartFd : wakePipe[0]) + 1, &readFds, writing ? &writeFds : NULL, NULL,
                       NULL) != -1) {
                if (FD_ISSET(wakePipe[0], &readFds))
                    break;
                if (!writing)
                    break;
                if (FD_ISSET(uartFd, &writeFds)) {
                    bssLock();
                    if (uartFlush() > 0) {
                        more = 1;
                    } else {
                        uartCallback(UART_EVENT_WRITE);
                        more = 0;
                    }
                    if (more) {
                        bssUnlock();
                        StarRec_PAL_msleep(1);
                    } else {
                        state &= (unsigned char)~WAKE_WRITE;
                        bssUnlock();
                    }
                }
            }
        } while (writing);
        flags = (unsigned char)state;
    } while (running);
    close(wakePipe[0]);
    wakePipe[0] = 0;
    return 0;
}

static inline int uartResetChip(int zero)
{
    char text[40];
    int value = zero;
    int result;
    int fd;

    errno = zero;
    fd = open(bssGetOption(text, sizeof(text), "UART_RESET_DEV", "/dev/sysregs/BtReset"), O_RDWR);
    if (fd >= 0) {
        value = parseHex(bssGetOption(text, sizeof(text), "UART_RESET_ACTIVE", "00"));
        write(fd, &value, 1);
        StarRec_PAL_msleep(10);
        value = parseHex(bssGetOption(text, sizeof(text), "UART_RESET_INACTIVE", "01"));
        write(fd, &value, 1);
        StarRec_PAL_msleep(500);
        close(fd);
        result = 0;
    } else {
        result = 1;
    }
    return result;
}

static inline int uartOpenDevice(void)
{
    char text[40];
    int result;

    uartFd = open(bssGetOption(text, sizeof(text), "UART_DEV", "/dev/serfpga1"), O_RDWR | O_NONBLOCK | O_NOCTTY);
    if (uartFd >= 0) {
        tcflush(uartFd, TCIOFLUSH);
        result = 0;
    } else {
        result = 1;
    }
    return result;
}

int uartOpen(UartCallback callback)
{
    struct termios options;
    int ret = 0;
    register int result asm("r10");
    register unsigned int size asm("r11");
    register int pz asm("r2");
    register int busy asm("r13");

    asm ("" : "=r" (busy));
    txCount = txOffset = 0;
    pz = 0;
    uartCallback = callback;
    wakePipe[0] = pz;
    wakePipe[1] = pz;
    stopPipe[0] = pz;
    stopPipe[1] = pz;
    result = 0;
    rxRing = internStarRec_PAL_malloc(sizeof(Ring));
    if (rxRing == NULL) {
        result = 2;
    } else {
        size = RX_BUFFER_SIZE;
        rxRing->data = internStarRec_PAL_malloc(size);
        if (rxRing->data == NULL) {
            internStarRec_PAL_free(rxRing);
            result = 2;
        } else {
            rxRing->head = result;
            rxRing->tail = result;
            rxRing->size = size;
            rxRing->free = size;
            StarRec_PAL_MutexInit(&rxRing->mutex);
            StarRec_PAL_SemaInit(&rxRing->sema, 0);
        }
    }
    if (result != 0)
        return 1;
    if (uartResetChip(result) != 0)
        return 1;
    if (StarRec_PAL_ThreadInit(&eventThread, "eventThreadExecute", 3) != 0)
        return 1;
    if (StarRec_PAL_ThreadInit(&writeThread, "writeThreadExecute", 3) != 0)
        return 1;
    if (uartOpenDevice() != 0)
        return 1;
    tcgetattr(uartFd, &options);
    cfsetospeed(&options, 115200);
    cfsetispeed(&options, 115200);
    tcsetattr(uartFd, TCSADRAIN, &options);
    if (wakePipe[0] == 0 && wakePipe[1] == 0)
        ret = pipe(wakePipe);
    if (stopPipe[0] == 0 && stopPipe[1] == 0)
        ret = pipe(stopPipe);
    if (ret == -1)
        return 1;
    uartWakeChip();
    tcflush(uartFd, TCIOFLUSH);
    if (StarRec_PAL_ThreadCreate(writeThread, writeThreadExecute, threadArg) != 0)
        return 1;
    if (StarRec_PAL_ThreadCreate(eventThread, eventThreadExecute, threadArg) != 0)
        return 1;
    asm volatile ("" : : "r" (busy));
    uartReadPending = 1;
    return 2;
}

static inline unsigned int ringFree(Ring *ring)
{
    unsigned int count;

    StarRec_PAL_MutexWait(ring->mutex);
    count = ring->free;
    StarRec_PAL_MutexSignal(ring->mutex);
    return count;
}

static inline void ringPut(Ring *ring, unsigned char *data, unsigned int count)
{
    unsigned int space;

    if (count == 0)
        return;
    StarRec_PAL_MutexWait(ring->mutex);
    if (count <= ring->free) {
        if (ring->tail < ring->head) {
            StarRec_PAL_memcpy(ring->data + ring->tail, data, count);
        } else {
            space = ring->size - ring->tail;
            if (space >= count) {
                StarRec_PAL_memcpy(ring->data + ring->tail, data, count);
            } else {
                StarRec_PAL_memcpy(ring->data + ring->tail, data, space);
                StarRec_PAL_memcpy(ring->data, data + space, count - space);
            }
        }
        ring->tail = (ring->tail + count) % ring->size;
        ring->free -= count;
        if (ring->free + count == ring->size)
            StarRec_PAL_SemaSignal(ring->sema);
    }
    StarRec_PAL_MutexSignal(ring->mutex);
}

static inline unsigned int ringMin(unsigned int a, unsigned int b)
{
    if (a > b)
        a = b;
    return a;
}

static inline void ringGet(Ring *ring, unsigned char *data, unsigned int length, unsigned int *count)
{
    unsigned int space;
    unsigned int used;

    StarRec_PAL_MutexWait(ring->mutex);
    used = ring->size - ring->free;
    used = ringMin(used, length);
    *count = used;
    if (used != 0) {
        space = ring->size - ring->head;
        if (space > used) {
            StarRec_PAL_memcpy(data, ring->data + ring->head, used);
        } else {
            StarRec_PAL_memcpy(data, ring->data + ring->head, space);
            data += space;
            space = *count - space;
            StarRec_PAL_memcpy(data, ring->data, space);
        }
        ring->head = (ring->head + *count) % ring->size;
        ring->free += *count;
    }
    StarRec_PAL_MutexSignal(ring->mutex);
}

unsigned short uartRead(unsigned char *data, unsigned short length)
{
    unsigned char buffer[RX_BUFFER_SIZE];
    unsigned int count;

    uartReadPending = 1;
    count = read(uartFd, buffer, ringFree(rxRing));
    if (count == -1)
        count = 0;
    ringPut(rxRing, buffer, count);
    ringGet(rxRing, data, length, &count);
    return count;
}

static inline void ringClear(Ring *ring)
{
    StarRec_PAL_MutexWait(ring->mutex);
    ring->free = ring->size;
    ring->head = 0;
    ring->tail = 0;
    StarRec_PAL_SemaSignal(ring->sema);
    StarRec_PAL_MutexSignal(ring->mutex);
}

int uartClose(void)
{
    char reason;
    int status;
    int ret;

    stopWriteThread();
    wakeWriteThread(WAKE_STOP);
    close(wakePipe[1]);
    wakePipe[1] = 0;
    write(stopPipe[1], &reason, 1);
    close(stopPipe[1]);
    stopPipe[1] = 0;
    close(uartFd);
    if (StarRec_PAL_ThreadWait(eventThread, (int)&status) != 0)
        return 1;
    ret = StarRec_PAL_ThreadWait(writeThread, (int)&status);
    if (ret != 0)
        return 1;
    ringClear(rxRing);
    StarRec_PAL_ThreadDeInit(&eventThread);
    StarRec_PAL_ThreadDeInit(&writeThread);
    StarRec_PAL_SemaDeInit(&rxRing->sema);
    StarRec_PAL_MutexDeInit(&rxRing->mutex);
    internStarRec_PAL_free(rxRing->data);
    internStarRec_PAL_free(rxRing);
    rxRing = NULL;
    return 0;
}

static void h4Send(TxPacket *packet);
static void h4Resume(void);
static void h4SetSpeed(unsigned short speed);
static void h4Timeout(void);
static void h4UartEvent(unsigned char event);

static inline void listInit(ListNode *list)
{
    list->next = list;
    list->prev = list;
}

int h4Init(void (*notify)(int event, int arg))
{
    bssSet(&transport, 0, sizeof(transport));
    listInit(&transport.txQueue);
    listInit(&transport.rxQueue);
    transport.rxLength = 1;
    transport.rxType = 0;
    transport.rxData = &transport.rxType;
    transport.rxState = 1;
    transport.txState = 1;
    transport.notify = notify;
    transport.timer.expired = h4Timeout;
    transport.timer.active = 0;
    transport.waiting = 0;
    transport.send = h4Send;
    transport.resume = h4Resume;
    transport.setSpeed = h4SetSpeed;
    bssRegisterTransport(&transport.send);
    return uartOpen(h4UartEvent);
}

int h4Deinit(void)
{
    if (transport.timer.active == 1)
        bssTimerStop(&transport.timer, 1);
    return uartClose();
}

static void h4SetSpeed(unsigned short speed)
{
    uartSetSpeed(speed);
}

static void h4Timeout(void)
{
    if (transport.waiting) {
        bssFatal();
        transport.waiting = 0;
        transport.timer.active = 0;
    }
}

static void h4Transmit(void)
{
    int written = 0;
    int length = 0;

    do {
        switch (transport.txState) {
        case 1:
            if (transport.txQueue.next == &transport.txQueue) {
                transport.txPacket = NULL;
                if (uartWrite(transport.txData, 0) != 0)
                    transport.txState = 6;
                return;
            }
            transport.txPacket = bssDequeue(&transport);
            transport.txState = 2;
            transport.txData = &transport.txType;
            transport.txLength = 1;
            if (transport.txPacket->flags & PACKET_COMMAND)
                transport.txType = H4_COMMAND;
            else if (transport.txPacket->flags & PACKET_ACL)
                transport.txType = H4_ACL;
            else if (transport.txPacket->flags & PACKET_SCO)
                transport.txType = H4_SCO;
            break;
        case 2:
            if (transport.txLength == 0) {
                transport.txState = 3;
                transport.txData = transport.txPacket->header;
                if (transport.txType == H4_COMMAND || transport.txType == H4_SCO)
                    transport.txLength = 3;
                else
                    transport.txLength = 4;
            }
            break;
        case 3:
            if (transport.txLength != 0)
                break;
            transport.txState = 4;
            transport.txSegment = 0;
        case 4:
            if (transport.txLength == 0) {
                if (transport.txSegment < transport.txPacket->segments) {
                    transport.txData = transport.txPacket->segment[transport.txSegment].data;
                    transport.txLength = transport.txPacket->segment[transport.txSegment].length;
                    transport.txSegment++;
                } else {
                    bssSendDone(transport.txPacket);
                    transport.txState = 1;
                    continue;
                }
            }
            break;
        case 6:
            transport.txState = 1;
            continue;
        }
        if (transport.txState != 1) {
            length = transport.txLength;
            written = uartWrite(transport.txData, length);
            if (written < 0)
                bssFatal();
            transport.txLength -= written;
            transport.txData += written;
        }
    } while (written == length);
}

static void h4Send(TxPacket *packet)
{
    if ((packet->flags & PACKET_COMMAND) && GET16(packet->header, 0) != HCI_HOST_NUM_COMPLETED_PACKETS) {
        bssLock();
        transport.waiting = 1;
        transport.timer.active = 1;
        bssUnlock();
        bssTimerStart(&transport.timer, 10000, 1);
    }
    bssLock();
    bssEnqueue(&transport, packet);
    if (transport.txState == 1)
        h4Transmit();
    bssUnlock();
}

static void h4Receive(void)
{
    int more = 0;
    int ret;
    int size;

    do {
        if (transport.rxState != 4) {
            more = uartRead(transport.rxData, transport.rxLength);
            transport.rxData += more;
            if (transport.rxLength != more) {
                transport.rxLength -= more;
                return;
            }
        }
        switch (transport.rxState) {
        case 1:
            if (transport.rxType == H4_EVENT)
                transport.rxHeaderLength = 2;
            else if (transport.rxType == H4_SCO)
                transport.rxHeaderLength = 3;
            else if (transport.rxType == H4_ACL)
                transport.rxHeaderLength = 4;
            else
                bssFatal();
            transport.rxData = transport.rxHeader;
            transport.rxLength = transport.rxHeaderLength;
            transport.rxState = 3;
            break;
        case 3:
            transport.rxState = 4;
        case 4:
            switch (transport.rxType) {
            case H4_ACL:
                size = (transport.rxHeader[3] << 8 | transport.rxHeader[2]) + transport.rxHeaderLength;
                ret = bssAlloc(&transport.rxPacket, GET16(transport.rxHeader, 0), size, PACKET_ACL);
                if (ret == BSS_OK) {
                    transport.rxData = transport.rxPacket->data;
                    transport.rxLength = GET16(&transport.rxHeader[2], 0);
                    break;
                }
                if (ret == BSS_NO_MEMORY) {
                    usleep(0);
                    return;
                }
                bssFatal();
                return;
            case H4_SCO:
                size = (unsigned short)(transport.rxHeader[2] + transport.rxHeaderLength);
                ret = bssAlloc(&transport.rxPacket, GET16(transport.rxHeader, 0), size, PACKET_SCO);
                if (ret == BSS_OK) {
                    transport.rxData = transport.rxPacket->data;
                    transport.rxLength = transport.rxHeader[2];
                    break;
                }
                if (ret == BSS_NO_MEMORY) {
                    usleep(0);
                    return;
                }
                bssFatal();
                return;
            case H4_EVENT:
                ret = bssAlloc(&transport.rxPacket, 0, transport.rxHeader[1] + transport.rxHeaderLength,
                               PACKET_LAST);
                if (ret == BSS_OK) {
                    transport.rxData = transport.rxPacket->data;
                    transport.rxLength = transport.rxHeader[1];
                    break;
                }
                if (ret == BSS_NO_MEMORY) {
                    usleep(0);
                    return;
                }
                bssFatal();
                return;
            default:
                bssFatal();
                return;
            }
            more = 1;
            bssCopy(transport.rxData, transport.rxHeader, transport.rxHeaderLength);
            transport.rxData += transport.rxHeaderLength;
            transport.rxState = 5;
            break;
        case 5:
            if (transport.rxPacket->flags & PACKET_LAST)
                transport.waiting = 0;
            bssReceived(transport.rxPacket, 0);
            transport.rxType = 0;
            transport.rxData = &transport.rxType;
            transport.rxLength = 1;
            transport.rxState = 1;
            break;
        }
    } while (more);
}

static void h4UartEvent(unsigned char event)
{
    switch (event) {
    case UART_EVENT_WRITE:
        h4Transmit();
        break;
    case UART_EVENT_READ:
        h4Receive();
        break;
    case 3:
        transport.notify(1, 0);
        break;
    case 4:
        transport.notify(2, 0);
        break;
    }
}

static void h4Resume(void)
{
    if (transport.rxState == 4)
        h4Receive();
}
