#include "btdev.h"
struct dynbuf;

extern int hist_busy __asm__("d_083b6eac");
extern int db_open __asm__("d_083b6ea4");
extern void *db_thread __asm__("d_083b6eb4");
extern void *db_mutex __asm__("d_083b6ea0");
extern void *db_sema __asm__("d_083b6e98");
extern struct dynbuf *db_buf __asm__("d_083b6e9c");

int StarRec_PAL_MutexInit(void **m) __asm__("FUN_08048380");
int StarRec_PAL_MutexWait(void *m) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *m) __asm__("FUN_08048b7c");
int StarRec_PAL_MutexDeInit(void **m) __asm__("FUN_08046924");
int StarRec_PAL_SemaInit(void **s, int n) __asm__("FUN_08047120");
int StarRec_PAL_SemaSignal(void *s) __asm__("FUN_08047e24");
int StarRec_PAL_SemaDeInit(void **s) __asm__("FUN_080480a8");
int StarRec_PAL_ThreadInit(void **t, const char *name, int prio) __asm__("FUN_08048770");
int StarRec_PAL_ThreadCreate(void *t, void (*fn)(void *), void *arg) __asm__("FUN_08048984");
int StarRec_PAL_ThreadWait(void *t, int ms) __asm__("FUN_080472fc");
int StarRec_PAL_ThreadDeInit(void **t) __asm__("FUN_08046a58");

void dynbuf_free(struct dynbuf *b) __asm__("FUN_081e12c4");
void db_stopThread(void) __asm__("FUN_081e1cf8");
int db_deinit(void) __asm__("FUN_081e1d9c");
void bt_devClearAll(void) __asm__("FUN_081e0ba4");
void hist_clear(void) __asm__("FUN_081e0fa8");
void db_threadMain(void *arg) __asm__("FUN_081e2398");
