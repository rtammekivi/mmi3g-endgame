/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: malloc=0x08045300 free=0x08045e64 memcpy=0x0804524c close=0x08045e10 munmap=0x08045108 sem_wait=0x08045360 name_attach=0x08045ab0 name_detach=0x080450f0 name_open=0x0804542c name_close=0x080458f4 MsgReceive=0x08045b28 MsgReply=0x08045d98 MsgSend=0x08045054 ConnectAttach=0x08045858 ConnectDetach=0x08045594 */
extern "C" {
void *malloc(unsigned int n);
void free(void *p);
void *memcpy(void *d, const void *s, unsigned int n);
int close(int fd);
int munmap(void *p, unsigned int n);
int sem_wait(void *s);
struct name_attach_t {
    int dpp;
    int chid;
    int mntid;
};
name_attach_t *name_attach(void *dpp, const char *path, unsigned flags);
int name_detach(name_attach_t *a, unsigned flags);
int name_open(const char *name, int flags);
int name_close(int coid);
int MsgReceive(int chid, void *msg, int bytes, void *info);
int MsgReply(int rcvid, int status, const void *msg, int bytes);
int MsgSend(int coid, const void *smsg, int sbytes, void *rmsg, int rbytes);
int ConnectAttach(unsigned nd, int pid, int chid, unsigned index, int flags);
int ConnectDetach(int coid);
}

struct IpcMsg {
    int hdr[4];
    int cmd;
    char data[0x400];
};

struct IpcServer {
    int run;
    int chid;
    name_attach_t *attach;
    int x12;
};

struct ShmEntry {
    int fd;
    char *map;
    int ref;
    int x12;
    int x16;
    int x20;
    int *conn;
};

struct IpcSem {
    int x0;
    int x4;
    int x8;
    int sem[4];
};

typedef int (*IpcHandler)(int cmd, void *in, int inlen, void *out, int outlen, void *arg);

extern int shm_pid __asm__("d_08382148");
extern void **shm_tab[] __asm__("d_0838214c");

int ipc_send(int *c, int cmd, void *msg, int len, void *reply, int rlen) __asm__("FUN_08147b00");
int ipc_close(int *c) __asm__("FUN_08147c00");

struct ShmMsg {
    int pid;
    int a;
    int b;
    int c;
    void *d;
    int e;
    int f;
    int g;
    union { int h; void **hp; };
    int i;
};

int shm_get(int a, int b, int c, void *d, void **out) __asm__("FUN_081476c0");
int shm_get(int a, int b, int c, void *d, void **out)
{
    ShmMsg m;
    int reply[4];
    m.pid = shm_pid;
    m.a = a;
    m.b = b;
    m.c = c;
    m.d = d;
    void **t = shm_tab[a];
    __asm__("" : "+r"(d) : "r"(t));
    int r = ipc_send(((ShmEntry *)t[b])->conn, 1, &m, 40, reply, 16);
    if (reply[0] == 0)
        r = 0x80000000;
    void **t2 = shm_tab[a];
    __asm__("" : "+r"(r) : "r"(t2));
    *out = ((ShmEntry *)t2[b])->map + c * 80;
    return r;
}

int shm_put(int a, int b, int c) __asm__("FUN_08147760");
int shm_put(int a, int b, int c)
{
    ShmMsg m;
    int reply[4];
    m.pid = shm_pid;
    m.a = a;
    m.b = b;
    m.c = c;
    void **t = shm_tab[a];
    __asm__("" : "+r"(c) : "r"(t));
    int r = ipc_send(((ShmEntry *)t[b])->conn, 3, &m, 40, reply, 16);
    if (reply[0] == 0)
        r = 0x80000000;
    return r;
}

int shm_cmd(int a, int b, int c, void *d, int h, int e, int f, int g, int i, int *out) __asm__("FUN_081477c0");
int shm_cmd(int a, int b, int c, void *d, int h, int e, int f, int g, int i, int *out)
{
    ShmMsg m;
    int reply[4];
    m.pid = shm_pid;
    m.a = a;
    m.b = b;
    m.c = c;
    m.d = d;
    m.h = h;
    m.e = e;
    m.f = f;
    *(void **)&m.g = (void *)g;
    *(void **)&m.i = (void *)i;
    void **t = shm_tab[a];
    __asm__("" : "+r"(c) : "r"(t));
    int r = ipc_send(((ShmEntry *)t[b])->conn, 2, &m, 40, reply, 16);
    if (reply[0] == 0)
        r = 0x80000000;
    *out = reply[0];
    return r;
}
