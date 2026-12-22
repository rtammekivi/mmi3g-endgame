#ifndef RES_FILEDB_H
#define RES_FILEDB_H

#include "res_base.h"

int res_filedb_cleanup(res_filedb_t *db, unsigned int flags) __asm__("FUN_0804ea80");
res_object_t *res_filedb_find(res_filedb_t *db, const char *name) __asm__("FUN_0804f040");
int res_filedb_add(res_filedb_t *db, res_object_t *obj) __asm__("FUN_0804f0e0");
int res_filedb_remove(res_filedb_t *db, res_object_t *obj) __asm__("FUN_0804f140");
int res_filedb_load_filedef(res_filedb_t *db, const char *path) __asm__("FUN_0804f180");
int res_filedb_search_and_load_filedef(res_filedb_t *db, const char *dir) __asm__("FUN_0804f280");
int res_filedb_if_ctl(res_object_t *obj, int cmd, void *arg) __asm__("FUN_0804f4c0");
int res_filedb_if_mount(res_object_t *obj, int arg) __asm__("FUN_08050a00");
int res_filedb_if_dismount(res_object_t *obj) __asm__("FUN_08050fe0");
res_object_t *res_filedb_create(const char *name, const res_child_args_t *args) __asm__("FUN_080510e0");
int res_filedb_init(res_create_t create) __asm__("FUN_08051260");

#endif
