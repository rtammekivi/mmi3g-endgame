/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: malloc=0x08045300 memset=0x08045954 sprintf=0x08045aec getpid=0x08045210 shm_open=0x08045144 mmap=0x08045438 */
extern "C" {
void *malloc(unsigned int n);
void *memset(void *d, int c, unsigned int n);
int sprintf(char *buf, const char *fmt, ...);
int getpid(void);
int shm_open(const char *name, int flags, int mode);
void *mmap(void *addr, unsigned int len, int prot, int flags, int fd, long off);
}

struct ShmEntry {
    int fd;
    char *map;
    int ref;
    int x12;
    int x16;
    int x20;
    int *conn;
};

struct ShmMsg {
    int pid;
    int a;
    int b;
    int c;
    int d;
    int e;
    int f;
    int g;
    int h;
    int i;
};

extern int shm_pid __asm__("d_08382148");
extern ShmEntry **shm_tab[] __asm__("d_0838214c");

extern const char s_ipc_name[] __asm__("s_082b4380");
extern const char s_mem_name[] __asm__("s_082b439c");

int ipc_open(int **out, const char *name) __asm__("FUN_08147a80");
int ipc_send(int *c, int cmd, void *msg, int len, void *reply, int rlen) __asm__("FUN_08147b00");
int shm_release(int a, int b) __asm__("FUN_08147580");

int shm_attach(int a, int b, int *x, int *y, int *z) __asm__("FUN_08147320");
int shm_attach(int a, int b, int *x, int *y, int *z)
{
    char name[64];
    ShmMsg m;
    int reply[4];
    int err = 0;
    ShmEntry ***pt;
    ShmEntry **t;
    ShmEntry **pe;
    ShmEntry *e;
    if (shm_pid == 0)
        shm_pid = getpid();
    pt = &shm_tab[a];
    t = *pt;
    if (!t) {
        t = (ShmEntry **)malloc(60);
        if (!t) {
            err = 0x80000000;
            goto out;
        }
        memset(t, 0, 60);
        *pt = t;
    }
    pe = &t[b];
    e = *pe;
    if (!e) {
        e = (ShmEntry *)malloc(28);
        if (!e) {
            err = 0x80000000;
            goto out;
        }
        __builtin_memset(e, 0, sizeof(ShmEntry));
        *pe = e;
    }
    if (e->ref == 0) {
        sprintf(name, s_ipc_name, a, b);
        err = ipc_open(&e->conn, name);
        if (err == (int)0x80000000)
            goto out;
        m.pid = shm_pid;
        m.a = a;
        m.b = b;
        err = ipc_send(e->conn, 0, &m, 40, reply, 16);
        if (reply[0] == 0)
            err = 0x80000000;
        if (err == (int)0x80000000)
            goto out;
        e->x12 = reply[1];
        e->x16 = reply[2];
        e->x20 = reply[3];
        sprintf(name, s_mem_name, a, b, reply[0]);
        e->fd = shm_open(name, 2, 0666);
        if (!e->fd) {
            err = 0x80000000;
            goto out;
        }
        e->map = (char *)mmap(0, 0x1000, 0x300, 1, e->fd, 0);
        if (!e->map) {
            err = 0x80000000;
            goto out;
        }
    }
    e->ref++;
    *x = e->x12;
    *y = e->x16;
    if (z)
        *z = e->x20;
out:
    if (err)
        shm_release(a, b);
    return err;
}
