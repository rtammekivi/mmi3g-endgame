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
    unsigned char len;
    char data[65];
};

struct FbusPhonet {
    void (*notify)(void *ev, void *ctx);
    int (*write)(const void *data, int len, void *ctx);
    void *ctx;
    char pad0c[0x10 - 0x0c];
    int index;
    int count;
    char pad18;
    unsigned char hasText;
    char pad1a[0x1d - 0x1a];
    unsigned char state;
    char pad1e[0x20 - 0x1e];
    unsigned int mode;
    char pad24[0x27 - 0x24];
    unsigned char phase;
    unsigned char req;
    unsigned char rxlen;
    char pad2a[0x1da - 0x2a];
    char rxtext[0x2dc - 0x1da];
    int rxtextLen;
    char pad2e0[0x324 - 0x2e0];
    char text[0x428 - 0x324];
    int textLen;
    struct FbusPhonetEntry entry[5];
    char pad576[0x578 - 0x576];
    int entries;
};

int FbusPhonet_Write(struct FbusPhonet *p, const void *data, int len) __asm__("FUN_080c33ae");
int FbusPhonet_Notify(struct FbusPhonet *p, void *ev) __asm__("FUN_080c340c");
int FbusPhonet_SetState(struct FbusPhonet *p, unsigned char state) __asm__("FUN_080c35d8");
