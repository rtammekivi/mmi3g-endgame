#include "btprof.h"

struct bt_cod {
    unsigned char major;
    unsigned char minor;
    unsigned short service;
};

struct bt_device_entry {
    char addr[0x14];
    void *f14;
    char name[0xfc];
    unsigned state;
    int conns;
    struct bt_cod cod;
    int f120;
    int f124;
    int f128;
    int f12c;
    unsigned n1;
    unsigned *list1;
    unsigned n2;
    unsigned short *list2;
};

extern struct bt_device_entry bt_devs[40] __asm__("d_083b97f4");
extern unsigned bt_devCount __asm__("d_083b6e8c");
extern struct bt_handler bt_devHandler __asm__("d_083b6e90");
extern unsigned bt_devIter __asm__("d_083b6eb0");

void bt_devNotify(void *arg) __asm__("FUN_081e0754");
unsigned bt_devFind(const char *addr) __asm__("FUN_081e08f4");
int db_save(void) __asm__("FUN_081e1358");


int bt_devAdd(const char *addr, void *info, const char *name, unsigned state, struct bt_cod cod, int flag, int replace) __asm__("FUN_081e19ac");
extern const char bt_emptyName[] __asm__("d_08386934");
