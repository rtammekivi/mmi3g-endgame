/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9B08044c14D1Ev=0x08046fdc _ZdlPv=0x08045790 */

extern "C" {
int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);
void *malloc(unsigned int n);
void free(void *p);
}

struct B08044c14 {
    char m0[16];
    int m16;
    ~B08044c14();
};

struct T08044c14 {
    char m0;
    int m4;
    int m8;
    B08044c14 m12;
    int read(char *out, int n) __asm__("FUN_08049df0");
};

extern char mutex08044c14[] __asm__("d_080518f0");
extern char pending08044c14[] __asm__("d_080518b0");
extern char clients08044c14[] __asm__("d_080518cc");
int clientIndex08044c14(void *map, const int *key) __asm__("FUN_08044944");
void *clientAt08044c14(void *map, int i) __asm__("FUN_080445e0");
T08044c14 *pop08044c14(void *q) __asm__("FUN_0804430c");
int pendingAdd08044c14(void *map, const int *key, void *const *ocb) __asm__("FUN_08044bd8");
void readReply08044c14(void *ocb, char *buf, int len) __asm__("FUN_08042ca0");
void hbLog08044c14(int module, int level, const char *fmt, ...) __asm__("FUN_08046300");
void readOther08044c14(int pid, void *ocb) __asm__("FUN_08044c14");

void readOther08044c14(int pid, void *ocb)
{
    pthread_mutex_lock(mutex08044c14);
    int i = clientIndex08044c14(clients08044c14, &pid);
    if (i != -1) {
        T08044c14 *t = pop08044c14(clientAt08044c14(clients08044c14, i));
        if (t) {
            B08044c14 *b = &t->m12;
            int n = b->m16 + 5;
            char *buf = (char *)malloc(n);
            if (t->read(buf, n))
                readReply08044c14(ocb, buf, n);
            else
                free(buf);
            delete t;
        } else {
            pendingAdd08044c14(pending08044c14, &pid, &ocb);
        }
    } else {
        hbLog08044c14(0, 4, "Unknown PID trying to read: %d", pid);
        readReply08044c14(ocb, 0, 0);
    }
    pthread_mutex_unlock(mutex08044c14);
}
