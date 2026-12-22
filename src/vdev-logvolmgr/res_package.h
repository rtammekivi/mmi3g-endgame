#ifndef RES_PACKAGE_H
#define RES_PACKAGE_H

#include "res_base.h"

int res_package_if_ctl(res_object_t *obj, int cmd, void *arg) __asm__("FUN_0805a580");
int res_package_if_mount(res_object_t *obj, int arg) __asm__("FUN_0805c000");
int res_package_if_dismount(res_object_t *obj) __asm__("FUN_0805c240");
res_object_t *res_package_create(const char *name, const res_child_args_t *args) __asm__("FUN_0805c2e0");
int res_package_init(res_create_t create) __asm__("FUN_0805c400");

#endif
