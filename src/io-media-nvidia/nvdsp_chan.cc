/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: puts=0x080452ac poll=0x08045a14 printf=0x0804503c exit=0x08045c78 sem_wait=0x08045360 sem_post=0x08045390 */
extern "C" int puts(const char *s);
extern "C" void *memset(void *d, int c, unsigned int n);
extern "C" int poll(void *fds, unsigned int n, int timeout);
extern "C" int printf(const char *fmt, ...);
extern "C" void exit(int code) __attribute__((noreturn));
extern "C" int sem_wait(void *s);
extern "C" int sem_post(void *s);
extern const char s_map_fail[] __asm__("s_082b4c24");
extern const char s_timeout[] __asm__("s_082b4c4c");
extern const char s_error[] __asm__("s_082b4c94");
extern const char s_query_fail[] __asm__("s_082b4cd8");
extern const char s_free_fail[] __asm__("s_082b4d00");
extern const char s_memmap_free_fail[] __asm__("s_082b4d20");
extern const char s_send_fail[] __asm__("s_082b4d3c");
extern const char s_recv_fd[] __asm__("s_082b4d64");
extern const char s_recv_id[] __asm__("s_082b4d8c");
extern const char s_recv_ev[] __asm__("s_082b4dbc");

struct nvdsp_ids {
    int client;
    int dev;
};

struct nvdsp_chan {
    int x00;
    int put;
    int get;
    nvdsp_ids ids;
    long long x14;
    int flags;
    int ev1;
    int ev0;
    int size;
    int x2c;
    int x30;
    int pb;
    int base;
    int x3c;
    int x40;
};

struct nvdsp_mem_req {
    nvdsp_ids ids;
    int flags;
    int align;
    int addr;
    int size;
};

struct nvdsp_map_req {
    int a;
    int b;
    int c;
    int d;
    int e;
    int f;
    int g;
    int h;
};

struct nvdsp_quad {
    int a;
    int b;
    int c;
    int d;
};

struct nvdsp_triple {
    int a;
    int b;
    int c;
};

struct nvdsp_pollfd {
    int fd;
    short events;
    short revents;
};

struct nvdsp_timeval {
    long sec;
    long usec;
};

struct nvdsp_ev_query {
    int fd;
    int x04;
    int result;
    int x0c;
    int x10;
    int x14;
    int x18;
    int x1c;
};

struct nvdsp_slot {
    int arg;
    int seq;
    int x08;
    int x0c;
};

struct nvdsp_ev_pool {
    int x00;
    int dev;
    int client;
    char pad0c[16];
    char sem[8];
    unsigned int free;
    unsigned int busy;
    int closing;
    char pad30[8];
    nvdsp_slot slots[16];
};

struct nvdsp_dsp_msg {
    int client;
    int dev;
    unsigned short id;
    unsigned short seq;
    int queue;
    int x10;
    int x14;
    int fd;
};

int nvdsp_call(int cmd, void *p, int n) __asm__("FUN_081570c0");
int nvdsp_call_free(int cmd, void *p) __asm__("FUN_08157640");
int nvdsp_query(int client, int dev, int cmd, void *p) __asm__("FUN_08157ae0");
int nvdsp_mem_free(nvdsp_chan *x, int flags, int size, int *out, int *out2) __asm__("FUN_081595c0");
int nvdsp_event_free(int dev, int client, int ev) __asm__("FUN_08159600");
int nvdsp_rm_ctl(int a, int b, int cmd, nvdsp_dsp_msg *p) __asm__("FUN_081580e0");

int nvdsp_mem_alloc(nvdsp_chan *x, int flags, int size, int *out, int *out2) __asm__("FUN_081592a0");
int nvdsp_mem_alloc(nvdsp_chan *x, int flags, int size, int *out, int *out2)
{
    nvdsp_mem_req q;
    q.ids = x->ids;
    q.flags = flags;
    q.align = 0x1000;
    q.addr = 0;
    q.size = size - 1;
    if (nvdsp_call(3, &q, 24))
        return -1;
    *out = q.addr;
    *out2 = q.addr;
    return 0;
}

void nvdsp_mem_map(int a, int b, int c, int d, int e, nvdsp_map_req *p) __asm__("FUN_08159300");
void nvdsp_mem_map(int a, int b, int c, int d, int e, nvdsp_map_req *p)
{
    if (p)
        memset(p, 0, sizeof *p);
    p->a = b;
    p->c = 0;
    p->b = a;
    p->d = c + 64;
    p->f = d + 0x80000000;
    p->g = e - 1;
    if (nvdsp_call(7, p, 32))
        puts(s_map_fail);
}

int nvdsp_block(nvdsp_timeval *tv, int fd) __asm__("FUN_08159380");
int nvdsp_block(nvdsp_timeval *tv, int fd)
{
    nvdsp_pollfd p;
    int r;
    do {
        int t = tv ? tv->usec / 1000 + tv->sec * 1000 : -1;
        p.fd = fd;
        p.events = 0x85;
        p.revents = 0;
        r = poll(&p, 1, t);
        if (r == 0) {
            if (tv)
                break;
            puts(s_timeout);
        } else if (r < 0)
            puts(s_error);
    } while (r <= 0);
    return r;
}

int nvdsp_wait_event(nvdsp_chan *c, int fd, int *out) __asm__("FUN_08159440");
int nvdsp_wait_event(nvdsp_chan *c, int fd, int *out)
{
    int r = nvdsp_block(0, fd);
    if (r > 0) {
        nvdsp_ev_query q = { fd };
        int err = nvdsp_query(c->ids.client, c->ids.dev, 14, &q);
        if (err) {
            printf(s_query_fail, err);
            exit(0);
        }
        if (out)
            *out = q.result;
    }
    return r;
}

int nvdsp_chan_close(nvdsp_chan *c, int arg) __asm__("FUN_081594e0");
int nvdsp_chan_close(nvdsp_chan *c, int arg)
{
    if (nvdsp_mem_free(c, c->flags, c->size, &c->pb, &c->base))
        puts(s_free_fail);
    nvdsp_event_free(c->ids.dev, c->ids.client, c->ev0);
    nvdsp_event_free(c->ids.dev, c->ids.client, c->ev1);
    nvdsp_triple t;
    t.a = c->ids.client;
    t.b = c->ids.dev;
    t.c = arg;
    return nvdsp_call_free(4, &t);
}

int nvdsp_memmap_free(int a, int b, int c) __asm__("FUN_08159560");
int nvdsp_memmap_free(int a, int b, int c)
{
    nvdsp_triple t;
    t.a = b;
    t.b = a;
    t.c = c + 64;
    if (nvdsp_call_free(9, &t)) {
        puts(s_memmap_free_fail);
        return -1;
    }
    return 0;
}

int nvdsp_mem_free(nvdsp_chan *x, int flags, int size, int *out, int *out2)
{
    nvdsp_triple t;
    t.a = x->ids.client;
    t.b = x->ids.dev;
    t.c = flags;
    return nvdsp_call_free(14, &t) ? -1 : 0;
}

int nvdsp_event_free(int dev, int client, int ev)
{
    nvdsp_quad q;
    q.a = client;
    q.b = dev;
    q.c = ev;
    q.d = 0;
    return nvdsp_call_free(13, &q);
}

int nvdsp_slot_wait(nvdsp_ev_pool *e, int slot, int fd, nvdsp_timeval *tv) __asm__("FUN_08159640");
int nvdsp_slot_wait(nvdsp_ev_pool *e, int slot, int fd, nvdsp_timeval *tv)
{
    int err = 0;
    sem_wait(e->sem);
    e->busy |= 1 << slot;
    if (e->closing)
        err = -1;
    sem_post(e->sem);
    if (err < 0)
        return err;
    nvdsp_block(tv, fd);
    sem_wait(e->sem);
    e->busy &= ~(1 << slot);
    sem_post(e->sem);
    return 0;
}

int nvdsp_send_msg(nvdsp_ev_pool *e, int slot, nvdsp_dsp_msg *m, nvdsp_timeval *tv) __asm__("FUN_081596e0");
int nvdsp_send_msg(nvdsp_ev_pool *e, int slot, nvdsp_dsp_msg *m, nvdsp_timeval *tv)
{
    unsigned int wait = m->id & 0x4000;
    unsigned int ev = m->id & 0x3f00;
    unsigned int low = m->id & 0xff;
    m->client = e->client;
    m->dev = e->dev;
    int seq = ++e->slots[slot].seq;
    m->seq = seq;
    nvdsp_rm_ctl(m->client, m->dev, 1, m);
    if (wait) {
        if (nvdsp_slot_wait(e, slot, m->fd, tv) < 0)
            return 2;
        nvdsp_rm_ctl(e->client, e->dev, 2, m);
        unsigned int code = ev | low;
        if (m->id != (code | 0x80)) {
            if (m->id != (code | 0x40)) {
                if (e->closing)
                    return 2;
                puts(s_send_fail);
                printf(s_recv_fd, m->fd, m->queue);
                printf(s_recv_id, m->seq, seq);
                printf(s_recv_ev, m->id, code | 0x80);
            }
            return -1;
        }
    }
    return 0;
}
