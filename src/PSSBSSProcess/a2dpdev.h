#include "btprof.h"

struct a2dp_slot {
    void *active;
    void *fn;
    void *ctx;
};

struct a2dp_cfg {
    void *fn;
    int type;
    void *ctx;
};

struct a2dp_ref {
    int type;
    int idx;
};

struct a2dp_item {
    int f0;
    char data[1];
};

extern int a2dp_srcActive __asm__("d_083b6c6c");
extern int a2dp_sinkActive __asm__("d_083b6c68");
extern int a2dp_count[2] __asm__("d_083b6c70");
extern void *a2dp_srcList __asm__("d_083b8b60");
extern void *a2dp_sinkList __asm__("d_083b8b64");
extern void *a2dp_srcItems __asm__("d_083b8b68");
extern void *a2dp_sinkItems __asm__("d_083b8b6c");
extern struct a2dp_slot *a2dp_srcStreams __asm__("d_083b8b70");
extern struct a2dp_slot *a2dp_sinkStreams __asm__("d_083b8b74");

int StarRec_LL_getFirst(void *list, void *item) __asm__("FUN_080480fc");
int StarRec_LL_getNext(void *list, void *item) __asm__("FUN_08047e5c");
int StarRec_LL_deInit(void *list) __asm__("FUN_08046be0");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *internStarRec_PAL_calloc(int n, int size) __asm__("FUN_08046d14");
int a2dp_cmpSeid(const char *a, const char *b) __asm__("FUN_081d9348");
