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

struct sdp_list2 {
    unsigned short count;
    unsigned *items;
};

struct sdp_ref {
    struct sdap_uuid *u;
};

struct sdp_val {
    int f0;
    union {
        struct sdap_uuid *uuid;
        struct sdp_ref *ref;
    } p;
};

struct sdp_item {
    unsigned short type;
    unsigned short pad[3];
    struct sdp_val *val;
};

struct sdp_list {
    unsigned count;
    struct sdp_item *items[1];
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
    unsigned fb8;
    int info;
    char *fc0;
    char *fc4;
    char *fc8;
    char padcc[0x400];
    int f4cc;
    struct sdp_list2 *f4d0;
    unsigned f4d4;
    unsigned f4d8;
    struct sdp_ref *f4dc[15];
    unsigned short f518;
    struct sdap_uuid *f51c[15];
    unsigned idx;
    struct sdap_list *list;
};

extern int sdap_active __asm__("d_083b6e20");
extern void *sdap_config __asm__("d_083b8cd0");
extern struct sdap_conn sdap_conns[2] __asm__("d_083b8cd4");
extern struct bt_handler sdapctrl_handler __asm__("d_083b6e18");
