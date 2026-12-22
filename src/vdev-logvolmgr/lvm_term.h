#ifndef LVM_TERM_H
#define LVM_TERM_H

int lvm_term_set_tty(int fd) __asm__("FUN_0805dfc0");
int lvm_term_main(void) __asm__("FUN_0805e000");
void *lvm_term_recv_thread(void *arg) __asm__("FUN_0805e1a0");
void *lvm_term_send_thread(void *arg) __asm__("FUN_0805e300");
int lvm_term_run(void) __asm__("FUN_0805e360");

#endif
