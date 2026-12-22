#ifndef RES_STORAGEDEV_H
#define RES_STORAGEDEV_H

#include "res_base.h"

int res_storagedev_init_config_nfm(res_storagedev_t *dev, const char *path) __asm__("FUN_0805c420");
int res_storagedev_if_dismount(res_object_t *obj) __asm__("FUN_0805c5e0");
int res_storagedev_if_ctl(res_object_t *obj, int cmd, void *arg) __asm__("FUN_0805c780");
int res_storagedev_if_mount(res_object_t *obj, int arg) __asm__("FUN_0805d440");
void res_storagedev_free(void *p) __asm__("FUN_0805c760");
res_object_t *res_storagedev_create(const char *name, const res_storagedev_args_t *args) __asm__("FUN_0805de00");
int res_storagedev_init(res_create_t create) __asm__("FUN_0805df80");

#endif
