#include "pss.h"

struct btlink_chan {
    int state;
    int f4;
    unsigned char handle;
    unsigned char pad9[3];
    int f12;
    unsigned char addr[6];
    unsigned char pad22[2];
    int f24;
    long f28;
    unsigned f32;
    unsigned short f36;
    unsigned short pad38;
    int f40;
    int f44;
    void (*callback)(void *ev, void *ctx);
    void *ctx;
    struct btlink_dev *dev;
};

struct btlink_msg {
    int type;
    union {
        int i;
        unsigned short s;
    } arg;
    unsigned flags;
};

struct btlink_hci_event {
    unsigned char type;
    unsigned char pad1[3];
    int arg;
    unsigned char handle;
    unsigned char pad9[3];
    int status;
    unsigned char reason;
    unsigned char pad17[3];
    union {
        unsigned char *ptr;
        int i;
        unsigned short mask;
        unsigned char mode;
        char name[45];
        struct {
            char name[45];
            unsigned char len;
        } str;
        struct {
            unsigned short f0;
            unsigned short f2;
            unsigned short f4;
        } w;
    } u;
};

extern struct btlink_chan btlink_chans[] __asm__("d_083b866c");

void btlink_chanEvent(struct btlink_chan *c, struct btlink_msg *ev) __asm__("FUN_081d4fc0");
void btlink_chanData(struct btlink_chan *c, unsigned len, void *data) __asm__("FUN_081d4ff2");
void btlink_dispatch(unsigned type, void *in) __asm__("FUN_081d4f54");
int bt_respond(int handle, int reason) __asm__("FUN_081e8858");
void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");

struct btlink_entry {
    int used;
    unsigned char addr[6];
    unsigned char f10;
    unsigned char pad;
};

extern struct btlink_entry btlink_entries[] __asm__("d_083b86e4");

int btlink_addrcmp(const void *a, int alen, const void *b, int blen) __asm__("FUN_081d5c4c");
void bt_send(int c) __asm__("FUN_081e862c");

extern unsigned short btlink_mtu __asm__("d_083b6690");
extern int btlink_arg __asm__("d_083b8668");

struct btlink_listener {
    int used;
    void (*callback)(void *ev, void *ctx);
    void *ctx;
    int pad;
};

extern struct btlink_listener btlink_listeners[] __asm__("d_083b86fc");

struct bt_addr {
    unsigned char b[6];
};

struct bt_addr bt_str2addr(const char *s) __asm__("FUN_081e981c");
struct btlink_entry *btlink_findByAddr(const void *addr) __asm__("FUN_081d501c");
int bt_disconnect(int handle) __asm__("FUN_081e87b0");
int btlink_connect(struct btlink_chan *c, const char *addr) __asm__("FUN_081d5450");
int bt_state(void) __asm__("FUN_081e83c0");
void bt_closeDevice(void *dev) __asm__("FUN_081d81f8");

struct btlink_dev {
    int f0;
    void *chan;
};
int bt_sendData(int handle, void *data, int len) __asm__("FUN_081e859c");
int bt_connect(unsigned char *handle, struct bt_addr *addr, int a) __asm__("FUN_081e9144");
int bt_command4(int handle) __asm__("FUN_081e84f0");
int bt_command5(int handle) __asm__("FUN_081e8558");
void btlink_send(unsigned char c) __asm__("FUN_081d4f3c");

struct btlink_ctl {
    unsigned cmd;
    int arg;
    void *ptr;
};

struct btlink_cb {
    void (*callback)(void *ev, void *ctx);
    void *ctx;
};

struct btlink_dev *bt_openDevice(void *a, struct btlink_cb *cb) __asm__("FUN_081d8190");
void *bt_alloc(int size) __asm__("FUN_081d81d0");
void bt_free(void *p) __asm__("FUN_081d81e4");
char *bt_addr2str(const void *addr, char *buf) __asm__("FUN_081e98cc");

struct btlink_dumpctx {
    int line;
    int i;
};

int btlink_dump(struct btlink_dumpctx **pctx, char *buf) __asm__("FUN_081d5810");

struct btlink_readctx {
    int line;
    int left;
    char *p;
    char buf[80];
    struct btlink_dumpctx *dump;
};

int btlink_read(struct btlink_readctx **pctx, char *out, int n) __asm__("FUN_081d595c");
