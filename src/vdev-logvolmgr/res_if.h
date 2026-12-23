#ifndef RES_IF_H
#define RES_IF_H

#include "res_base.h"

int res_if_quick_check(const char *name, const char *owner) __asm__("FUN_08057180");
int res_if_replace_package_on_storage_dev_with_package_by_name(const char *owner, const char *name, const char *target, const char *old,
    int flags) __asm__("FUN_08057240");
int res_if_install_package_to_storage_dev_by_name(const char *owner, const char *name, const char *target, int flags)
    __asm__("FUN_08057880");
int res_if_initialize_storagedev(const char *name) __asm__("FUN_08057c00");
int res_if_create_storage_device(const char *name, const res_storagedev_args_t *args) __asm__("FUN_08057d20");
int res_if_mount_storage_device(const char *name) __asm__("FUN_08057e60");
int res_if_discard_orphans(const char *owner) __asm__("FUN_08057f20");
int res_if_remove_file_definition(const char *owner, const char *name) __asm__("FUN_08058100");
int res_if_remove_package(const char *owner, const char *name) __asm__("FUN_08058220");
int res_if_show_resources(const char *owner) __asm__("FUN_08058440");
int res_if_show_package(const char *owner, const char *name) __asm__("FUN_08058660");
int res_install_package_to_filedb(res_object_t *package, res_object_t *filedb) __asm__("FUN_08058e40");
int res_if_destroy_storage_device(const char *name) __asm__("FUN_08058e80");
int res_if_unmount_storage_device(const char *name) __asm__("FUN_08058f40");
int res_get_locked_storagedev(const char *name, res_object_t **result) __asm__("FUN_08058fa0");
int res_if_solidify_file_positions(const char *ini, const char *path, int remove) __asm__("FUN_08059040");
int res_if_thorough_check(const char *name, const char *owner) __asm__("FUN_08059340");
int res_if_replicate_acios_db(const char *path, int remove) __asm__("FUN_08059400");
int res_if_update_acios_db(const char *name, int remove) __asm__("FUN_08059620");
int res_if_activate_package(const char *owner, const char *name, const char *path) __asm__("FUN_08059a00");
int res_if_declare_status(const char *name, int bad) __asm__("FUN_08059e00");
int res_if_set_key(const char *option, const char *key) __asm__("FUN_08059ec0");
int res_if_update_symlinks(const char *name) __asm__("FUN_08059f60");
int res_if_deactivate_package(const char *owner, const char *name, const char *path) __asm__("FUN_08059fa0");
int res_if_set_flags(unsigned int flags, char enable) __asm__("FUN_0805a2a0");
int res_delete_package_by_name(const char *name, const char *owner) __asm__("FUN_0805a2e0");
int res_delete_file_definition_by_name(const char *name, const char *owner) __asm__("FUN_0805a360");

#endif
