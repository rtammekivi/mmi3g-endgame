#include "btos.h"

struct bt_io_config {
    void (*callback)(unsigned *event);
    void **ctx;
};

void history_event(unsigned *event) __asm__("FUN_081d7484");
void *bt_ioOpen(const char *path, struct bt_io_config *config) __asm__("FUN_081d8018");
int bt_ioClose(void *io) __asm__("FUN_081d8098");
int bt_profileDisable(struct bt_service *p) __asm__("FUN_081d7550");
int bt_historyClose(struct bt_profile *h) __asm__("FUN_081d75fc");
int StarRec_PAL_BT_Query_Diag(void) __asm__("FUN_080477e8");
void StarRec_PAL_BT_Set_Diag_init(int v) __asm__("FUN_08047890");
int bt_profileEnable(struct bt_service *p, int force) __asm__("FUN_081d7500");
int bt_historyOpen(struct bt_profile *h, int force) __asm__("FUN_081d7598");
int bt_start(int arg) __asm__("FUN_081d7664");

struct bt_ioh {
    int f0;
    void *handler;
    int f8;
};

struct bt_ioh *h_alloc(void) __asm__("FUN_081d8190");
void h_free(struct bt_ioh *h) __asm__("FUN_081d81f8");
