#ifndef RES_FILEDEF_H
#define RES_FILEDEF_H

#include "res_base.h"

int res_filedef_remove(res_filedef_t *def) __asm__("FUN_08051280");
int res_filedef_check_unclean(res_filedef_t *def) __asm__("FUN_08051480");
int res_filedef_check_chunk(int fd, off64_t offset, const void *digest, long long size) __asm__("FUN_08051540");
char *res_filedef_alloc_filename(res_filedef_t *def, const char *name) __asm__("FUN_08051840");
int res_filedef_check_authentication(res_filedef_t *def, const char *path) __asm__("FUN_08051980");
int res_filedef_check_partial_integrity(res_filedef_t *def, char mode, int amount, int count, char **digests) __asm__("FUN_08051d20");
int res_filedef_check_three_chunks(res_filedef_t *def, int kbytes, int count, char **digests) __asm__("FUN_08051fa0");
int res_filedef_check_integrity(res_filedef_t *def, int checks) __asm__("FUN_08052120");
int res_filedef_if_ctl(res_object_t *obj, int cmd, void *arg) __asm__("FUN_080531e0");
int res_filedef_instantiate(res_filedef_t *def) __asm__("FUN_080543e0");
int res_filedef_if_mount(res_object_t *obj, int arg) __asm__("FUN_08054660");
int res_filedef_if_dismount(res_object_t *obj) __asm__("FUN_08054a00");
res_object_t *res_filedef_create(const char *name, const res_child_args_t *args) __asm__("FUN_08054ac0");
int res_filedef_init(res_create_t create) __asm__("FUN_08054c20");

#endif
