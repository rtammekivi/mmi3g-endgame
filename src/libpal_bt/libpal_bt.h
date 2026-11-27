#include "pal.h"

typedef struct ListNode {
    struct ListNode *next;
    struct ListNode *prev;
} ListNode;

typedef struct {
    ListNode node;
    unsigned char header[4];
    unsigned char segments;
    struct {
        unsigned char *data;
        unsigned short length;
    } segment[3];
    unsigned char flags;
} TxPacket;

typedef struct {
    ListNode node;
    int reserved;
    unsigned char *data;
    unsigned char flags;
} RxPacket;

typedef struct {
    ListNode node;
    int active;
    void (*expired)(void);
    int reserved[2];
} Timer;

typedef struct {
    ListNode txQueue;
    ListNode rxQueue;
    void (*send)(TxPacket *packet);
    void (*resume)(void);
    void (*setSpeed)(unsigned short speed);
    void (*notify)(int event, int arg);
    unsigned short rxLength;
    unsigned short rxReserved;
    unsigned char rxType;
    unsigned char *rxData;
    unsigned char rxHeader[4];
    unsigned char rxHeaderLength;
    RxPacket *rxPacket;
    unsigned char rxState;
    TxPacket *txPacket;
    unsigned char txState;
    unsigned char *txData;
    unsigned short txLength;
    unsigned char txType;
    unsigned char txSegment;
    Timer timer;
    unsigned char waiting;
} Transport;

typedef struct {
    void *reserved;
    int (*registerTransport)(void *driver);
    void (*fatal)(void);
    void (*sendDone)(void);
    void (*received)(RxPacket *packet, int arg);
    void (*timerStop)(Timer *timer, int arg);
    void (*timerStart)(Timer *timer, int ms, int arg);
    int (*alloc)(RxPacket **packet, unsigned short handle, unsigned short size, unsigned char type);
    void (*enqueue)(void *queue, TxPacket *packet);
    TxPacket *(*dequeue)(void *queue);
    void (*lock)(void);
    void (*unlock)(void);
    void (*copy)(void *dst, void *src, int size);
    void (*set)(void *dst, unsigned char value, int size);
    char *(*getOption)(char *buffer, int size, const char *name, char *fallback);
} BssFunctions;

extern StarRec_PAL_Mutex hciMutex;
extern BssFunctions *bssCallbacks;
extern Transport transport;
