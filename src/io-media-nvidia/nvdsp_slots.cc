/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: sem_wait=0x08045360 sem_post=0x08045390 */
extern "C" int sem_wait(void *s);
extern "C" int sem_post(void *s);

struct nvdsp_triple {
    int a;
    int b;
    int c;
};

struct nvdsp_slot {
    int arg;
    int x04;
    int x08;
    int x0c;
};

struct nvdsp_ev_pool {
    char pad00[28];
    char sem[8];
    unsigned int free;
    unsigned int busy;
    int closing;
    char pad30[8];
    nvdsp_slot slots[16];
};

struct nvdsp_pair {
    int a;
    int b;
};

int nvdsp_call_free(int cmd, void *p) __asm__("FUN_08157640");

int nvdsp_attach(int a, int b) __asm__("FUN_08159800");
int nvdsp_attach(int a, int b)
{
    nvdsp_triple t;
    t.a = b;
    t.b = a;
    t.c = a;
    nvdsp_call_free(2, &t);
    t.a = b;
    t.b = a;
    t.c = b;
    return nvdsp_call_free(1, &t);
}

void nvdsp_cache_flush(char *p, int n) __asm__("FUN_08159840");
void nvdsp_cache_flush(char *p, int n)
{
    for (int i = 0; i < n; i += 32)
        __asm__ __volatile__("ocbp @%0" : : "r"(p + i));
    __asm__ __volatile__("ocbp @%0" : : "r"(p + n - 1));
}

void nvdsp_cache_inval(char *p, int n) __asm__("FUN_08159860");
void nvdsp_cache_inval(char *p, int n)
{
    for (int i = 0; i < n; i += 32)
        __asm__ __volatile__("ocbi @%0" : : "r"(p + i));
    __asm__ __volatile__("ocbi @%0" : : "r"(p + n - 1));
}

void nvdsp_pair_set(nvdsp_pair *p, int a, int b) __asm__("FUN_08159880");
void nvdsp_pair_set(nvdsp_pair *p, int a, int b)
{
    p->a = a;
    p->b = b;
}

int nvdsp_slot_alloc(nvdsp_ev_pool *e, int arg, int *out) __asm__("FUN_081598a0");
int nvdsp_slot_alloc(nvdsp_ev_pool *e, int arg, int *out)
{
    sem_wait(e->sem);
    unsigned int *fp = &e->free;
    unsigned int m = *fp;
    int slot;
    for (int i = 0; i < 16; i++) {
        if (m & (1 << i)) {
            *fp = m & ~(1 << i);
            slot = i;
            goto found;
        }
    }
    slot = -1;
found:
    *out = slot;
    e->slots[slot].arg = arg;
    sem_post(e->sem);
    return 0;
}

int nvdsp_slot_free(nvdsp_ev_pool *e, int slot) __asm__("FUN_08159920");
int nvdsp_slot_free(nvdsp_ev_pool *e, int slot)
{
    sem_wait(e->sem);
    e->free |= 1 << slot;
    sem_post(e->sem);
    return 0;
}
