/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
extern "C" {
void *malloc(unsigned int n);
void free(void *p);
int *__get_errno_ptr() __attribute__((__const__));
void *memcpy(void *dst, const void *src, unsigned int n);
void *memset(void *dst, int c, unsigned int n);
int memcmp(const void *a, const void *b, unsigned int n);
int atomic_add_value(volatile unsigned int *p, unsigned int v);
int atomic_sub_value(volatile unsigned int *p, unsigned int v);
struct pthread_mutex_t {
    int count;
    unsigned int owner;
};
struct sched_param {
    int sched_priority;
    int sched_curpriority;
    int reserved[8];
};
struct pthread_attr_t {
    int flags;
    unsigned stacksize;
    void *stackaddr;
    void (*exitfunc)(void *status);
    int policy;
    sched_param param;
    unsigned guardsize;
    unsigned prealloc;
    int spare[2];
};
int pthread_attr_init(pthread_attr_t *attr);
int pthread_attr_destroy(pthread_attr_t *attr);
int pthread_attr_getschedparam(const pthread_attr_t *attr, sched_param *param);
int pthread_attr_setschedparam(pthread_attr_t *attr, const sched_param *param);
int pthread_attr_setinheritsched(pthread_attr_t *attr, int inherit);
int pthread_attr_setschedpolicy(pthread_attr_t *attr, int policy);
int pthread_attr_setstacksize(pthread_attr_t *attr, unsigned size);
int pthread_create(int *tid, const pthread_attr_t *attr, void *(*entry)(void *), void *arg);
int pthread_mutex_lock(pthread_mutex_t *mutex);
int pthread_mutex_unlock(pthread_mutex_t *mutex);
}

struct HBAllocNode {
    HBAllocNode *m_prev;
    HBAllocNode *m_next;
};

struct HBSemaphoreData {
    int m_0[8];
};

extern const HBSemaphoreData semaphoreInit __asm__("d_080775d0");

struct HBSemaphore {
    HBSemaphoreData m_data;
    void create(int count, int a, int max) __asm__("FUN_08056d08");
    void post() __asm__("FUN_08057000");
    void destroy() __asm__("FUN_08056e10");
};

struct HBAllocHooks {
    unsigned int m_flags;
    unsigned int m_used;
    int m_header;
    int m_trailer;
    void *(*m_alloc)(void *p, unsigned int n, HBAllocHooks *hooks);
    void *(*m_free)(void *p, HBAllocHooks *hooks);
    unsigned int m_headMagic;
    unsigned int m_tailMagic;
    int m_check;
    int m_fill;
    pthread_mutex_t m_mutex;
    HBAllocNode *m_head;
    HBAllocNode *m_tail;
    int m_thread;
    int m_running;
    HBSemaphore m_sem;
};

extern HBAllocHooks s_allocHooksData __asm__("d_0807f62c");
unsigned int hbAllocFlags() __asm__("FUN_08058700");
void *hbAllocGuard(void *p, unsigned int n, HBAllocHooks *hooks) __asm__("FUN_08054880");
void *hbFreeGuard(void *p, HBAllocHooks *hooks) __asm__("FUN_080548ac");
void *hbAllocSized(void *p, unsigned int n, HBAllocHooks *hooks) __asm__("FUN_080548f8");
void *hbFreeSized(void *p, HBAllocHooks *hooks) __asm__("FUN_08054948");
void *hbAllocTracked(void *p, unsigned int n, HBAllocHooks *hooks) __asm__("FUN_080549c0");
void *hbFreeTracked(void *p, HBAllocHooks *hooks) __asm__("FUN_08054a30");

extern HBAllocHooks *s_allocHooks __asm__("d_0807f68c");
HBAllocHooks *hbAllocHooks() __asm__("FUN_08054c38");
void *hbAlloc(unsigned int n) __asm__("FUN_08054d14");

void hbAllocCorrupt(int code, const char *text) __asm__("FUN_08058d20") __attribute__((noreturn));
extern const char msgAllocCorrupt[] __asm__("s_08077044");
extern const char msgAllocUnlinked[] __asm__("s_08077064");

void *hbAllocSized(void *p, unsigned int n, HBAllocHooks *hooks)
{
    unsigned int *q = (unsigned int *)p;
    if (p) {
        *(unsigned int *)p = n;
        q++;
        *q = hooks->m_headMagic;
        q++;
        memcpy((char *)q + n, &hooks->m_tailMagic, 4);
        atomic_add_value(&hooks->m_used, n);
    }
    return q;
}

void *hbFreeSized(void *p, HBAllocHooks *hooks)
{
    unsigned int *q = (unsigned int *)p;
    if (q) {
        q--;
        unsigned int magic = *q;
        q--;
        unsigned int n = *q;
        if (magic != hooks->m_headMagic || memcmp((char *)p + n, &hooks->m_tailMagic, 4) != 0)
            hbAllocCorrupt(0, msgAllocCorrupt);
        atomic_sub_value(&hooks->m_used, n);
        memset(q, hooks->m_fill, (n + hooks->m_trailer) * hooks->m_check);
    }
    return q;
}

void *hbAllocTracked(void *p, unsigned int n, HBAllocHooks *hooks)
{
    if (p) {
        pthread_mutex_lock(&hooks->m_mutex);
        HBAllocNode *node = (HBAllocNode *)p;
        node->m_next = 0;
        node->m_prev = 0;
        if (!hooks->m_head) {
            hooks->m_head = node;
            hooks->m_tail = node;
        } else {
            hooks->m_tail->m_next = node;
            node->m_prev = hooks->m_tail;
            hooks->m_tail = node;
        }
        p = hbAllocSized(node + 1, n, hooks);
        pthread_mutex_unlock(&hooks->m_mutex);
    }
    return p;
}

void *hbFreeTracked(void *p, HBAllocHooks *hooks)
{
    if (p) {
        pthread_mutex_lock(&hooks->m_mutex);
        HBAllocNode *node = (HBAllocNode *)hbFreeSized(p, hooks) - 1;
        if (hooks->m_tail && hooks->m_head && !node->m_next && !node->m_prev)
            hbAllocCorrupt(0, msgAllocUnlinked);
        if (node->m_next)
            node->m_next->m_prev = node->m_prev;
        else
            hooks->m_tail = node->m_prev;
        if (node->m_prev)
            node->m_prev->m_next = node->m_next;
        else
            hooks->m_head = node->m_next;
        node->m_next = 0;
        node->m_prev = 0;
        p = node;
        pthread_mutex_unlock(&hooks->m_mutex);
    }
    return p;
}

HBAllocHooks *hbAllocHooks()
{
    HBAllocHooks *hooks = s_allocHooks;
    if (!hooks) {
        HBAllocHooks *h = &s_allocHooksData;
        s_allocHooks = h;
        hooks = h;
        h->m_used = 0;
        h->m_flags = hbAllocFlags();
        h->m_header = 0;
        h->m_trailer = 0;
        h->m_alloc = 0;
        h->m_free = 0;
        h->m_check = 0;
        h->m_fill = 0xcd;
        if (h->m_flags) {
            h->m_headMagic = 0xabbaaffe;
            h->m_tailMagic = 0xdeadbeef;
            h->m_header = 4;
            h->m_trailer = 4;
            h->m_alloc = hbAllocGuard;
            h->m_free = hbFreeGuard;
            if ((h->m_flags >> 1) & 1) {
                h->m_header = 12;
                h->m_trailer = 12;
                h->m_alloc = hbAllocSized;
                h->m_free = hbFreeSized;
            }
            unsigned int flags = hooks->m_flags;
            if ((flags >> 3) & 1) {
                hooks->m_header = 20;
                hooks->m_trailer = 12;
                hooks->m_alloc = hbAllocTracked;
                hooks->m_free = hbFreeTracked;
            }
            if ((flags >> 2) & 1)
                hooks->m_check = 1;
        }
    }
    return hooks;
}

void *hbAlloc(unsigned int n)
{
    void *p = 0;
    *__get_errno_ptr() = 0;
    if (n) {
        HBAllocHooks *hooks = s_allocHooks;
        if (!hooks)
            hooks = hbAllocHooks();
        p = malloc(n + hooks->m_header);
        if (hooks->m_alloc)
            p = hooks->m_alloc(p, n, hooks);
    }
    return p;
}

struct HBAllocStats {
    unsigned int m_used;
    ~HBAllocStats() {}
};

HBAllocStats hbAllocStats() __asm__("FUN_08054de0");
HBAllocStats hbAllocStats()
{
    HBAllocHooks *hooks = s_allocHooks;
    if (!hooks)
        hooks = hbAllocHooks();
    HBAllocStats r;
    r.m_used = hooks->m_used;
    return r;
}

int hbAllocMonitorPriority() __asm__("FUN_080586d8");
void *hbAllocMonitor(void *arg) __asm__("FUN_08054ac8");
void hbAllocStartMonitor() __asm__("FUN_08054e10");
void hbAllocStartMonitor()
{
    HBAllocHooks *hooks = s_allocHooks;
    if (!hooks)
        hooks = hbAllocHooks();
    if ((hbAllocFlags() >> 3) & 1) {
        hooks->m_sem.create(0, 1, 0);
        pthread_attr_t attr;
        sched_param param;
        pthread_attr_init(&attr);
        register int failed __asm__("r10") = 0;
        pthread_attr_getschedparam(&attr, &param);
        param.sched_priority = hbAllocMonitorPriority();
        int bad = pthread_attr_setschedparam(&attr, &param) != 0;
        if (bad || pthread_attr_setinheritsched(&attr, 2) != 0)
            failed = 1;
        register int failed2 __asm__("r11") = 0;
        if (failed || pthread_attr_setschedpolicy(&attr, 2) != 0)
            failed2 = 1;
        int failed3 = 0;
        if (failed2 || pthread_attr_setstacksize(&attr, 0x1000) != 0)
            failed3 = 1;
        hooks->m_running = 1;
        int err;
        do
            err = pthread_create(&hooks->m_thread, &attr, hbAllocMonitor, 0);
        while (err == 4);
        if (failed3)
            goto fail;
        if (err) {
        fail:
            *__get_errno_ptr() = err;
            hooks->m_running = 0;
            hooks->m_sem.post();
            hooks->m_sem.destroy();
        }
        pthread_attr_destroy(&attr);
        hooks->m_sem.m_data = semaphoreInit;
    }
}
