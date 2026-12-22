#ifndef VDEV_LOGVOLMGR_H
#define VDEV_LOGVOLMGR_H

#include "res_callback.h"

#define LVM_IDENT_SIZE 0x100

typedef struct lvm_utility {
    int id;
    const char *tools[3];
    const char *path;
} lvm_utility_t;

typedef int (*res_create_t)(int cmd, int flags, res_cb_create_t *arg);

extern const char lvm_ident_text[] __asm__("s_0806b12c");
extern lvm_utility_t lvm_utilities[] __asm__("d_0806e4a8");
extern int lvm_signals[] __asm__("d_0806e4cc");
extern int lvm_running __asm__("d_0807093c");

int res_filedb_init(res_create_t create) __asm__("FUN_08051260");
int res_filedef_init(res_create_t create) __asm__("FUN_08054c20");
int res_package_init(res_create_t create) __asm__("FUN_0805c400");
int res_storagedev_init(res_create_t create) __asm__("FUN_0805df80");

int lvm_check_utilities_present(void) __asm__("FUN_08064060");
void lvm_exit(int status) __asm__("FUN_08064100");
void lvm_on_signal(int signo) __asm__("FUN_08064180");
int main(int argc, char **argv) __asm__("FUN_08064200");

#endif
