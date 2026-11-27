#include "pss.h"

extern void *bt_handle __asm__("d_083b6694");

int StarRec_PAL_BT_Init(void) __asm__("FUN_08046c34");
void StarRec_PAL_BT_Deinit(void) __asm__("FUN_08047b14");
int StarRec_PAL_getCurrentTime(void) __asm__("FUN_080490bc");
int StarRec_PAL_rand(void) __asm__("FUN_0804798c");
int StarRec_PAL_BT_StopHw(void) __asm__("FUN_08046828");
int StarRec_PAL_BT_ResumeHw(void) __asm__("FUN_08049068");
int StarRec_PAL_memcmp(const void *a, const void *b, int n) __asm__("FUN_080492ec");
void *StarRec_PAL_memcpy(void *d, const void *s, int n) __asm__("FUN_08048e38");
void *StarRec_PAL_memset(void *d, int c, int n) __asm__("FUN_08047174");
void *bt_stackOpen(void) __asm__("FUN_081e9920");
void bt_stackClose(void) __asm__("FUN_081e9968");

struct bt_service {
    int (*enable)(const char *name);
    int (*disable)(void);
    void (*reset)(void);
    const char *name;
    int f16;
    int def;
    int value;
};

struct bt_profile {
    const char *name;
    const char *path;
    void *io;
    int def;
    int value;
};

extern void *bt_config __asm__("d_083b67b0");
extern struct bt_service bt_services[18] __asm__("d_083b67b4");
extern struct bt_profile bt_profiles[] __asm__("d_083b66ac");

int ConfigMgr_GetNumValueElems(void *cfg, const char *section, const char *key, unsigned *n) __asm__("FUN_080468ec");
int ConfigMgr_GetValueStringElem(void *cfg, const char *section, const char *key, unsigned i, const char **s, int *len) __asm__("FUN_08048070");

struct bt_named {
    int used;
    char name[20];
};

struct bt_handler {
    void (*fn)(void *arg, void *ctx);
    void *ctx;
};

struct bt_handlers {
    int pad[2];
    struct bt_handler e[3];
};

extern struct bt_named bt_named[7] __asm__("d_083b8798");
extern struct bt_handlers bt_handlers __asm__("d_083b8840");
extern int bt_state __asm__("d_083b871c");

struct bt_named *bt_findNamed(const char *name) __asm__("FUN_081d5df0");

struct bt_entry {
    int id;
    void (*f4)(int id);
    int f8;
    unsigned f12;
    unsigned char b16[20];
    void *f36;
    int len;
    union {
        unsigned char *list;
        unsigned mode;
    };
    union {
        struct {
            int f48;
            int pad52[5];
        };
        struct {
            unsigned char b48;
            unsigned char name[21];
            unsigned char b70;
        };
    };
    void (*callback)(void *ev, void *ctx);
    void *ctx;
};

extern struct bt_entry bt_entries[] __asm__("d_083b8860");
void bt_resetEntry(int id) __asm__("FUN_081d5fac");
int bt_hciCommand(int opcode, unsigned char len, unsigned char *data, unsigned char b) __asm__("FUN_082029ac");
void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
void bt_itoa(unsigned short v, int base, char *buf) __asm__("FUN_081fa9c4");

extern unsigned bt_step __asm__("d_083b69b0");
extern unsigned char *bt_stepList __asm__("d_083b69b4");
extern int bt_stepIdx __asm__("d_083b69ac");
extern unsigned char *bt_stepCur __asm__("d_083b69b8");
extern int bt_stepRetries __asm__("d_083b69bc");

void bt_stepBegin(void) __asm__("FUN_081e07ec");
unsigned char *bt_stepDefault(void) __asm__("FUN_081e0840");
int bt_stepSend(unsigned char *cur, unsigned char *data, int len) __asm__("FUN_0820270c");
