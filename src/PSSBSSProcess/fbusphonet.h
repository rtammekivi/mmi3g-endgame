struct FbusPhonetEvent {
    unsigned char type;
    char pad01[3];
    union {
        unsigned char code;
        void *data;
    } u;
    int first;
    int last;
    char pad10[28 - 16];
};

struct FbusPhonetEntry {
    char num[65];
    unsigned char type;
};

struct FbusPhonet {
    void (*notify)(void *ev, void *ctx);
    int (*write)(const void *data, int len, void *ctx);
    void *ctx;
    int ref;
    int index;
    int last;
    unsigned char active;
    unsigned char hasText;
    unsigned char hasNumber;
    unsigned char skip;
    unsigned char numbers;
    unsigned char state;
    char pad1e[0x20 - 0x1e];
    unsigned int mode;
    unsigned char seq;
    unsigned char frame;
    unsigned char msgType;
    unsigned char phase;
    unsigned char req;
    unsigned char byteState;
    unsigned char msgState;
    int segs;
    unsigned int need;
    unsigned int pos;
    unsigned char numType;
    int len;
    int count;
    unsigned char buf[256];
    char pad144[0x1da - 0x144];
    char rxtext[0x2dc - 0x1da];
    int rxtextLen;
    char number[0x324 - 0x2e0];
    char text[0x428 - 0x324];
    int textLen;
    struct FbusPhonetEntry entry[5];
    char pad576[0x578 - 0x576];
    int entries;
};

int FbusPhonet_Write(struct FbusPhonet *p, const void *data, int len) __asm__("FUN_080c33ae");
int FbusPhonet_Notify(struct FbusPhonet *p, void *ev) __asm__("FUN_080c340c");
int FbusPhonet_SetState(struct FbusPhonet *p, unsigned char state) __asm__("FUN_080c35d8");
