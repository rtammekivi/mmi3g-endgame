#include "btprof.h"

struct sdap_uuid {
    unsigned type;
    union {
        short s;
        int l;
        unsigned char b[16];
    } u;
};

struct sdap_attr {
    struct sdap_uuid uuid;
    int f20;
};

struct sdap_list {
    int count;
    struct sdap_attr *items;
};

struct sdap_conn {
    int state;
    char pad4[0x88];
    void (*fn)(void *info, void *ctx);
    void *ctx;
    int handle;
    int f98;
    unsigned f9c;
    char fa0[0x14];
    int fb4;
    int fb8;
    int info;
    char *fc0;
    char *fc4;
    char *fc8;
    char padcc[0x400];
    int f4cc;
    int f4d0;
    int f4d4;
    int f4d8;
    int f4dc[15];
    unsigned short f518;
    int f51c[15];
    unsigned idx;
    struct sdap_list *list;
};

extern int sdap_active __asm__("d_083b6e20");
extern void *sdap_config __asm__("d_083b8cd0");
extern struct sdap_conn sdap_conns[2] __asm__("d_083b8cd4");
extern struct bt_handler sdapctrl_handler __asm__("d_083b6e18");
