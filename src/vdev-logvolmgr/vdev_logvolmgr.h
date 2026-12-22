#ifndef VDEV_LOGVOLMGR_H
#define VDEV_LOGVOLMGR_H

#define LVM_IDENT_SIZE 0x100

typedef struct lvm_utility {
    int id;
    const char *tools[3];
    const char *path;
} lvm_utility_t;

extern const char lvm_ident_text[] __asm__("s_0806b12c");
extern lvm_utility_t lvm_utilities[] __asm__("d_0806e4a8");
extern int lvm_signals[] __asm__("d_0806e4cc");
extern int lvm_running __asm__("d_0807093c");

int lvm_check_utilities_present(void) __asm__("FUN_08064060");
void lvm_exit(int status) __asm__("FUN_08064100");
void lvm_on_signal(int signo) __asm__("FUN_08064180");
int main(int argc, char **argv) __asm__("FUN_08064200");

#endif
