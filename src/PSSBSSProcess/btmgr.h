#include "dlist.h"

struct btmgr_event {
    int type;
    int f4;
    int f8;
    int fc;
};

struct btmgr_dev {
    char pad0[0x3c];
    unsigned char addr[6];
    unsigned char b42;
    unsigned char b43;
    char pad44[0xf0 - 0x44];
    int owner;
    int state;
};

struct btmgr_module {
    int (*start)(const char *name);
    int (*stop)(void);
    void (*reset)(void);
    const char *name;
    int enabled;
    int started;
    int f18;
};

struct btmgr_nameReq {
    char pad0[0x14];
    struct {
        char pad0[8];
        void (*cb)(void *ev);
        unsigned char addr[6];
        char pad12[2];
        unsigned char psr;
        unsigned char psm;
        unsigned short clkoff;
    } q;
    char pad2c[0x3c - 0x2c];
};

struct btmgr_sec {
    struct dl dl;
    void (*cb)(void *ev);
    int f8;
    unsigned char flags;
};

struct btmgr {
    union {
        char pad0[0x70];
        struct {
            struct dl reg;
            void (*regCb)(void *ev);
            int regMask;
            struct dl cmd;
            void (*cmdCb)(void *r);
            char pad1c[4];
            struct btmgr_sec sec[3];
        };
    };
    struct btmgr_module *modules;
    int nlisteners;
    void (*listener[5])(struct btmgr_event *ev, void *ctx);
    void *listenerCtx[5];
    void *inquiryCb;
    unsigned char inquiryCount;
    char pada5[3];
    struct btmgr_nameReq nameReq;
    void *nameCb;
    unsigned char nameFlag;
    char pade9[3];
    int scanMode;
    unsigned short connectable;
    unsigned short discoverable;
    unsigned char localAddr[6];
    unsigned char localF;
    char padfb;
    int supervisionTimeout;
    char pad100[0x1f0 - 0x100];
    unsigned char ndevs;
    char pad1f1[3];
    struct btmgr_dev dev[7];
    int state;
    int busy;
};

extern struct btmgr btmgr __asm__("d_083c0cec");
extern struct btmgr_module btmgr_modules[] __asm__("d_083b6ef8");
extern int btmgr_pending __asm__("d_083c15b0");

void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int n) __asm__("FUN_08048e38");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int btlink_addrcmp(const void *a, int alen, const void *b, int blen) __asm__("FUN_081d5c4c");
int btmgr_devAdd(const struct btmgr_dev *info, int owner) __asm__("FUN_08201074");
struct btmgr_dev *btmgr_devFind(const unsigned char *addr, int *owner, int **state) __asm__("FUN_082010f0");

struct btmgr_link {
    char pad0[0x2c];
    int status;
    char pad30;
    unsigned char b31;
    char pad32[2];
    int f34;
};

struct btmgr_hciEvent {
    unsigned char type;
    char pad1[7];
    struct btmgr_link *link;
};
int btmgr_isDiscoverable(void) __asm__("FUN_08202bac");
