/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: puts=0x080452ac sleep=0x08045330 sem_wait=0x08045360 sem_post=0x08045390 pthread_create=0x08045090 pthread_attr_init=0x080450c0 sched_getparam=0x0804512c pthread_attr_setschedparam=0x08045d74 pthread_join=0x08045dc8 malloc=0x08045300 memset=0x08045954 sem_init=0x0804569c sem_destroy=0x080452b8 free=0x08045e64 */
extern "C" int puts(const char *s);
extern "C" unsigned int sleep(unsigned int n);
extern "C" int sem_wait(void *s);
extern "C" int sem_post(void *s);
extern "C" int sem_init(void *s, int pshared, unsigned int v);
extern "C" int sem_destroy(void *s);
extern "C" void *malloc(unsigned int n);
extern "C" void free(void *p);
extern "C" void *memset(void *d, int c, unsigned int n);

struct SchedParam {
    int prio;
    int cur;
    int spare[8];
};

struct PthreadAttr {
    int d[19];
};

extern "C" int pthread_attr_init(PthreadAttr *a);
extern "C" int sched_getparam(int pid, SchedParam *p);
extern "C" int pthread_attr_setschedparam(PthreadAttr *a, const SchedParam *p);
extern "C" int pthread_create(int *t, const PthreadAttr *a, void *(*fn)(void *), void *arg);
extern "C" int pthread_join(int t, void **r);

struct DspMsg {
    int x0;
    int x4;
    unsigned short cmd;
    short pad;
    int ctx;
    int a;
    int b;
    int mem;
};

struct DspShmHb {
    char pad[40];
    int hb;
    int stopped;
};

struct DspShm {
    char pad[0x43c];
    DspShmHb w;
};

struct DspCb {
    int (*fn)(void *arg, int ev, int v);
    void *arg;
    int h;
    int x12;
};

struct DspWatch {
    int x0;
    int client;
    int dev;
    int ctx;
    int mem;
    struct DspMemMap *map;
    DspShm *shm;
    int sem[2];
    int x36;
    unsigned int pending;
    int busy;
    DspCb cb[17];
    int slot[17];
    int thread;
};

struct DspMemMap {
    int x0;
    int x4;
    int x8;
    int x12;
    void *buf;
    int x20;
    int x24;
    int x28;
};

extern int dsp_watch_last_hb __asm__("d_08382144");

extern const char s_start_hb[] __asm__("s_082b3da0");
extern const char s_stop_hb[] __asm__("s_082b3dcc");
extern const char s_crash[] __asm__("s_082b3df8");
extern const char s_thread[] __asm__("s_082b3e18");
extern const char s_thread_stop[] __asm__("s_082b3e4c");
extern const char s_alloc[] __asm__("s_082b3e88");
extern const char s_boot[] __asm__("s_082b3eb8");
extern const char s_memmap[] __asm__("s_082b3ed4");
extern const char s_version[] __asm__("s_082b3f00");

void dsp_mem_sync(void *p, int n) __asm__("FUN_08159860");
void dsp_mem_release(int dev, int client, int h) __asm__("FUN_08158240");
int dsp_msg_send(DspWatch *w, int a, DspMsg *m, int b) __asm__("FUN_081596e0");
int dsp_watch_thread_start(DspWatch *w) __asm__("FUN_08145960");
int dsp_watch_thread_stop(DspWatch *w) __asm__("FUN_08145ae0");
void *dsp_watch_thread(void *arg) __asm__("FUN_08145a20");
int dsp_msg_wait(DspWatch *w, int a, int mem, int b) __asm__("FUN_08159640");
void dsp_msg_read(int dev, int client, int n, DspMsg *m) __asm__("FUN_081580e0");
int dsp_client_open(int id) __asm__("FUN_08158f80");
int dsp_mem_alloc(int id, int client) __asm__("FUN_08159000");
int dsp_boot(int client, int id) __asm__("FUN_08158020");
int dsp_mem_map(int id, int client, int a, int addr, int size, DspMemMap *m) __asm__("FUN_08159300");
int dsp_mem_unmap(int id, int client, int a) __asm__("FUN_08159560");
void dsp_mem_free(int id, int client, int mem) __asm__("FUN_08159600");
void dsp_client_close(int id, int client) __asm__("FUN_08159800");

int dsp_watch_alive(DspWatch *w) __asm__("FUN_081456c0");
int dsp_watch_alive(DspWatch *w)
{
    dsp_mem_sync(w->shm, 0x48c);
    int hb = w->shm->w.hb;
    if (hb == dsp_watch_last_hb) {
        sleep(2);
        dsp_mem_sync(w->shm, 0x48c);
        hb = w->shm->w.hb;
        if (hb == dsp_watch_last_hb && w->shm->w.stopped)
            return 0;
    }
    dsp_watch_last_hb = hb;
    return 1;
}

int dsp_watch_release(DspWatch *w) __asm__("FUN_08145740");
int dsp_watch_release(DspWatch *w)
{
    unsigned int pending = w->pending;
    int i = 0;
    sem_wait(w->sem);
    int dev = w->dev;
    int client = w->client;
    int ctx = w->ctx;
    w->busy = 1;
    dsp_mem_release(dev, client, ctx);
    dsp_mem_release(w->dev, w->client, w->mem);
    while (pending) {
        if (pending & (1 << i)) {
            int h = w->cb[i].h;
            dsp_mem_release(w->dev, w->client, h);
            pending &= ~(1 << i);
        }
        i++;
    }
    w->pending = 0;
    sem_post(w->sem);
    return 0;
}

int dsp_watch_start_hb(DspWatch *w, int period) __asm__("FUN_081457e0");
int dsp_watch_start_hb(DspWatch *w, int period)
{
    DspMsg m;
    m.cmd = 0xd700;
    m.mem = w->mem;
    m.a = period;
    if (dsp_msg_send(w, 0, &m, 0) < 0) {
        puts(s_start_hb);
        return -1;
    }
    dsp_watch_thread_start(w);
    return 0;
}

int dsp_watch_hb(DspWatch *w, int *hb) __asm__("FUN_08145840");
int dsp_watch_hb(DspWatch *w, int *hb)
{
    dsp_mem_sync(w->shm, 0x48c);
    *hb = w->shm->w.hb;
    return 0;
}

struct DspShmStop {
    char pad[0x454];
    int id;
};

int dsp_watch_stop_hb(DspWatch *w) __asm__("FUN_08145880");
int dsp_watch_stop_hb(DspWatch *w)
{
    DspMsg m;
    m.ctx = ((DspShmStop *)w->shm)->id;
    m.cmd = 0xd701;
    m.mem = w->ctx;
    if (dsp_msg_send(w, 0, &m, 0) < 0) {
        puts(s_stop_hb);
        return -1;
    }
    dsp_watch_thread_stop(w);
    return 0;
}

int dsp_watch_crash(DspWatch *w) __asm__("FUN_08145900");
int dsp_watch_crash(DspWatch *w)
{
    DspMsg m;
    m.cmd = 0x80fd;
    m.mem = w->ctx;
    if (dsp_msg_send(w, 0, &m, 0) < 0) {
        puts(s_crash);
        return -1;
    }
    return 0;
}

int dsp_watch_thread_start(DspWatch *w)
{
    SchedParam sp;
    PthreadAttr attr;
    int *t = &w->thread;
    pthread_attr_init(&attr);
    if (sched_getparam(0, &sp) != 0)
        return -1;
    sp.prio = 0;
    if (pthread_attr_setschedparam(&attr, &sp) != 0)
        return -1;
    if (pthread_create(t, &attr, dsp_watch_thread, w) != 0) {
        puts(s_thread);
        return -1;
    }
    return 0;
}

void *dsp_watch_thread(void *arg)
{
    DspWatch *w = (DspWatch *)arg;
    DspMsg m;
    int mem = w->mem;
    m.x0 = w->dev;
    m.x4 = w->client;
    m.mem = mem;
    for (;;) {
        if (dsp_msg_wait(w, 0, mem, 0) < 0)
            return (void *)-1;
        dsp_msg_read(w->dev, w->client, 2, &m);
        if (m.cmd == 0x1701)
            return 0;
        if (m.cmd == 0x17fe) {
            unsigned int idx = m.ctx;
            unsigned int v = m.a;
            int ev = (v >> 29) & 3;
            int lo = v & 0xff;
            if (idx > 16)
                continue;
            if (idx == 0)
                continue;
            DspCb *c = &w->cb[w->slot[idx]];
            c->fn(c->arg, ev, lo);
        }
    }
}

int dsp_watch_thread_stop(DspWatch *w)
{
    if (pthread_join(w->thread, 0) != 0) {
        puts(s_thread_stop);
        return -1;
    }
    return 0;
}

int dsp_watch_create(DspWatch **pw) __asm__("FUN_08145b20");
int dsp_watch_create(DspWatch **pw)
{
    DspMemMap map;
    *pw = (DspWatch *)malloc(sizeof(DspWatch));
    if (*pw == 0)
        return -1;
    memset(*pw, 0, sizeof(DspWatch));
    sem_init((*pw)->sem, 0, 1);
    int id = 0xddddeeee;
    (*pw)->x36 = -2;
    (*pw)->pending = 0;
    (*pw)->busy = 0;
    int client = dsp_client_open(id);
    if (client == 0) {
        puts(s_alloc);
        return -1;
    }
    int ctx = dsp_mem_alloc(id, client);
    int mem = dsp_mem_alloc(id, client);
    if (dsp_boot(client, id) != 0) {
        puts(s_boot);
        return -1;
    }
    (*pw)->ctx = ctx;
    (*pw)->mem = mem;
    (*pw)->client = id;
    (*pw)->dev = client;
    dsp_mem_map(id, client, 0, 0x80000078, 4, &map);
    int addr = *(int *)map.buf;
    dsp_mem_unmap(id, client, 0);
    (*pw)->map = (DspMemMap *)malloc(sizeof(DspMemMap));
    if ((*pw)->map == 0) {
        puts(s_memmap);
        return -1;
    }
    dsp_mem_map(id, client, 0, addr, 0x48c, (*pw)->map);
    (*pw)->shm = (DspShm *)(*pw)->map->buf;
    dsp_watch_start_hb(*pw, 2000);
    return 0;
}

int dsp_watch_destroy(DspWatch **pw) __asm__("FUN_08145ca0");
int dsp_watch_destroy(DspWatch **pw)
{
    DspWatch *w = *pw;
    int dev = w->dev;
    int client = w->client;
    int ctx = w->ctx;
    int mem = w->mem;
    dsp_watch_stop_hb(w);
    dsp_mem_unmap(client, dev, 0);
    dsp_mem_free(client, dev, mem);
    dsp_mem_free(client, dev, ctx);
    dsp_client_close(client, dev);
    sem_destroy((*pw)->sem);
    free(*pw);
    *pw = 0;
    return 0;
}

int dsp_watch_version(DspWatch *w, int *ver) __asm__("FUN_08145d40");
int dsp_watch_version(DspWatch *w, int *ver)
{
    DspMsg m;
    *ver = 0;
    m.cmd = 0xc026;
    m.mem = w->ctx;
    if (dsp_msg_send(w, 0, &m, 0) < 0) {
        puts(s_version);
        return -1;
    }
    *ver = m.a;
    return 0;
}
