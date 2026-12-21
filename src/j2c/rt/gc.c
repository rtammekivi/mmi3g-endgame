#include "gen.h"
#include "rt.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/time.h>

#define PSHIFT 12
#define PAGE (1 << PSHIFT)
#define FREE 0xff
#define LARGE 0xfe
#define CONT 0xfd
#define BITS (PAGE / 16 / 32)
#define GSHIFT 4
#define GRAIN ((size_t)PAGE << GSHIFT)
#ifdef MAP_LAZY
#define RESERVE MAP_LAZY
#else
#define RESERVE MAP_NORESERVE
#endif

static const unsigned short sizes[] = {
    16, 24, 32, 40, 48, 56, 64, 80, 96, 112, 128, 160, 192, 224, 256, 320, 384, 448, 512, 680, 816, 1024, 1360, 2048
};
#define NSIZES ((int)(sizeof sizes / sizeof sizes[0]))

typedef struct Page {
    unsigned char kind;
    uint32_t n;
    uint32_t alloc[BITS];
    uint32_t mark[BITS];
} Page;

static char *heap_lo, *heap_hi;
static size_t npages;
static Page *pages;
static void *freelist[NSIZES];
static unsigned char size_index[2048 / 8 + 1];
static size_t live_bytes, free_pages, page_hint;
static unsigned char *touched;
static size_t ngrains, resident, gc_target, slack;
static pthread_mutex_t heap_lock = PTHREAD_MUTEX_INITIALIZER;
static jobj *mstack;
static size_t msp, mcap;
static int gc_count, stats;
static long gc_ms;
static jobj oome;
static jobj *wrefs, *pending, *finals, *finq;
static size_t nwrefs, wcap, npending, pcap, nfinals, fcap, nfinq, fqcap;
static pthread_cond_t fin_cond = PTHREAD_COND_INITIALIZER;
static int clear_soft, classes_flagged;
static pthread_mutex_t ref_lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t ref_cond = PTHREAD_COND_INITIALIZER;

void j2c_heap_init(size_t size)
{
    size_t i;
    int k = 0;
    char *raw;
    const char *sl = getenv("J2C_HEAP_SLACK_MB");
    ngrains = (size + GRAIN - 1) / GRAIN;
    npages = ngrains << GSHIFT;
    raw = mmap(0, npages << PSHIFT, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON | RESERVE, -1, 0);
    if (raw == MAP_FAILED) j2c_fatal("cannot allocate the heap");
    heap_lo = raw;
    heap_hi = heap_lo + (npages << PSHIFT);
    pages = calloc(npages, sizeof(Page));
    touched = calloc(ngrains, 1);
    slack = (sl ? (size_t)atoi(sl) : 2) << 20;
    gc_target = 4 * slack;
    for (i = 0; i < npages; i++) pages[i].kind = FREE;
    free_pages = npages;
    for (i = 0; i <= 2048 / 8; i++) {
        while (sizes[k] < i * 8) k++;
        size_index[i] = (unsigned char)k;
    }
    stats = getenv("J2C_STATS") != 0;
}

size_t j2c_heap_free(void) { return (npages << PSHIFT) - live_bytes; }

static void touch(size_t first, size_t n)
{
    size_t g;
    for (g = first >> GSHIFT; g <= (first + n - 1) >> GSHIFT; g++)
        if (!touched[g]) {
            touched[g] = 1;
            resident += GRAIN;
        }
}

static void release(void)
{
    size_t keep = live_bytes + (slack > live_bytes / 2 ? slack : live_bytes / 2), g, i;
    for (g = ngrains; g-- > 0 && resident > keep;) {
        if (!touched[g]) continue;
        for (i = g << GSHIFT; i < (g + 1) << GSHIFT; i++)
            if (pages[i].kind != FREE) break;
        if (i < (g + 1) << GSHIFT) continue;
        if (mmap(heap_lo + g * GRAIN, GRAIN, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON | MAP_FIXED | RESERVE, -1,
                 0) == MAP_FAILED)
            j2c_fatal("cannot release heap memory");
        touched[g] = 0;
        resident -= GRAIN;
    }
}
size_t j2c_heap_total(void) { return npages << PSHIFT; }

static char *page_addr(size_t i) { return heap_lo + (i << PSHIFT); }

static long take_pages(size_t n)
{
    size_t i, run = 0, start;
    if (n > free_pages) return -1;
    for (start = n == 1 ? page_hint : 0, i = start; i < npages; i++) {
        if (pages[i].kind != FREE) {
            run = 0;
            continue;
        }
        if (++run == n) {
            size_t first = i + 1 - n, j;
            for (j = first; j <= i; j++) {
                pages[j].kind = CONT;
                pages[j].n = (uint32_t)(j - first);
            }
            free_pages -= n;
            touch(first, n);
            if (n == 1) page_hint = i + 1;
            return (long)first;
        }
    }
    if (n == 1 && start) {
        page_hint = 0;
        return take_pages(1);
    }
    return -1;
}

static void *alloc_small(int k)
{
    void *p = freelist[k];
    if (!p) {
        long pi = take_pages(1);
        int size = sizes[k], i, nslots = PAGE / size;
        char *base;
        if (pi < 0) return 0;
        pages[pi].kind = (unsigned char)k;
        memset(pages[pi].alloc, 0, sizeof pages[pi].alloc);
        base = page_addr(pi);
        for (i = nslots - 1; i >= 0; i--) {
            *(void **)(base + i * size) = p;
            p = base + i * size;
        }
    }
    freelist[k] = *(void **)p;
    {
        size_t pi = ((char *)p - heap_lo) >> PSHIFT;
        unsigned slot = (unsigned)(((char *)p - page_addr(pi)) / sizes[k]);
        pages[pi].alloc[slot >> 5] |= 1u << (slot & 31);
    }
    memset(p, 0, sizes[k]);
    live_bytes += sizes[k];
    return p;
}

static void *alloc_large(size_t n)
{
    size_t np = (n + PAGE - 1) >> PSHIFT;
    long pi = take_pages(np);
    char *p;
    if (pi < 0) return 0;
    pages[pi].kind = LARGE;
    pages[pi].n = (uint32_t)np;
    pages[pi].alloc[0] = 1;
    p = page_addr(pi);
    memset(p, 0, np << PSHIFT);
    live_bytes += np << PSHIFT;
    return p;
}

static void *raw_alloc(size_t n)
{
    void *p;
    pthread_mutex_lock(&heap_lock);
    p = n <= 2048 ? alloc_small(size_index[(n + 7) >> 3]) : alloc_large(n);
    pthread_mutex_unlock(&heap_lock);
    return p;
}

static int collect(J2cThread *t, int soft);

void *j2c_alloc(J2cThread *t, size_t n)
{
    void *p;
    J2C_POLL();
    if (live_bytes >= gc_target) j2c_gc_collect(t);
    p = raw_alloc(n);
    if (!p) {
        j2c_gc_collect(t);
        p = raw_alloc(n);
    }
    if (!p) {
        if (!collect(t, 1)) collect(t, 1);
        p = raw_alloc(n);
    }
    if (!p) {
        if (stats) fprintf(stderr, "j2c: out of memory allocating %lu bytes\n", (unsigned long)n);
        if (!oome) j2c_fatal("out of memory");
        t->exc = oome;
    }
    return p;
}

static jobj find_object(uintptr_t a)
{
    char *p = (char *)a;
    size_t pi;
    Page *pg;
    if (p < heap_lo || p >= heap_hi) return 0;
    pi = (size_t)(p - heap_lo) >> PSHIFT;
    pg = &pages[pi];
    if (pg->kind == FREE) return 0;
    if (pg->kind == CONT) {
        pi -= pg->n;
        pg = &pages[pi];
        if (pg->kind != LARGE) return 0;
    }
    if (pg->kind == LARGE) return (pg->alloc[0] & 1) ? (jobj)page_addr(pi) : 0;
    {
        int size = sizes[pg->kind];
        unsigned slot = (unsigned)((p - page_addr(pi)) / size);
        if (slot >= (unsigned)(PAGE / size)) return 0;
        if (!(pg->alloc[slot >> 5] & (1u << (slot & 31)))) return 0;
        return (jobj)(page_addr(pi) + slot * size);
    }
}

static void mark(void *v)
{
    jobj o = find_object((uintptr_t)v);
    size_t pi;
    unsigned slot;
    Page *pg;
    if (!o) return;
    pi = (size_t)((char *)o - heap_lo) >> PSHIFT;
    pg = &pages[pi];
    slot = pg->kind == LARGE ? 0 : (unsigned)(((char *)o - page_addr(pi)) / sizes[pg->kind]);
    if (pg->mark[slot >> 5] & (1u << (slot & 31))) return;
    pg->mark[slot >> 5] |= 1u << (slot & 31);
    if (msp == mcap) {
        mcap = mcap ? mcap * 2 : 4096;
        mstack = realloc(mstack, mcap * sizeof(jobj));
        if (!mstack) j2c_fatal("mark stack");
    }
    mstack[msp++] = o;
}

static void mark_range(void *lo, void *hi)
{
    uintptr_t a = ((uintptr_t)lo + sizeof(void *) - 1) & ~(uintptr_t)(sizeof(void *) - 1);
    for (; a + sizeof(void *) <= (uintptr_t)hi; a += sizeof(void *)) mark(*(void **)a);
}

static void push(jobj **a, size_t *n, size_t *cap, jobj o)
{
    if (*n == *cap) {
        *cap = *cap ? *cap * 2 : 256;
        *a = realloc(*a, *cap * sizeof(jobj));
        if (!*a) j2c_fatal("reference list");
    }
    (*a)[(*n)++] = o;
}

static int is_marked(jobj o)
{
    size_t pi = (size_t)((char *)o - heap_lo) >> PSHIFT;
    Page *pg = &pages[pi];
    unsigned slot = pg->kind == LARGE ? 0 : (unsigned)(((char *)o - page_addr(pi)) / sizes[pg->kind]);
    return (pg->mark[slot >> 5] >> (slot & 31)) & 1;
}

static void scan(jobj o)
{
    J2cClass *c = o->cls;
#ifdef J2C_HAS_java_lang_ref_Reference
    if (c->flags & (J2C_WEAK | J2C_SOFT)) {
        jobj *r = &((S_java_lang_ref_Reference *)o)->f_referent;
        if (*r && ((c->flags & J2C_WEAK) || clear_soft)) {
            push(&wrefs, &nwrefs, &wcap, o);
            mark_range((char *)o + sizeof(J2cObject), r);
            mark_range(r + 1, (char *)o + c->size);
            return;
        }
    }
#endif
    if (c->flags & J2C_ARRAY) {
        jint n, i;
        jobj *d;
        if (c->elem->flags & J2C_PRIMITIVE) return;
        n = J2C_ALEN(o);
        d = (jobj *)J2C_ADATA(o);
        for (i = 0; i < n; i++)
            if (d[i]) mark(d[i]);
        return;
    }
    mark_range((char *)o + sizeof(J2cObject), (char *)o + c->size);
}

static void drain(void)
{
    while (msp) scan(mstack[--msp]);
}

static void sweep(void)
{
    size_t i;
    int k;
    for (k = 0; k < NSIZES; k++) freelist[k] = 0;
    live_bytes = 0;
    free_pages = 0;
    for (i = npages; i-- > 0;) {
        Page *pg = &pages[i];
        if (pg->kind == FREE || pg->kind == CONT) {
            if (pg->kind == FREE) free_pages++;
            continue;
        }
        if (pg->kind == LARGE) {
            if (pg->mark[0] & 1) {
                live_bytes += (size_t)pg->n << PSHIFT;
                pg->mark[0] = 0;
            } else {
                size_t j;
                jobj o = (jobj)page_addr(i);
                if (o->lock) j2c_monitor_free(o);
                for (j = 0; j < pg->n; j++) {
                    pages[i + j].kind = FREE;
                    pages[i + j].alloc[0] = 0;
                }
                free_pages += pg->n;
            }
            continue;
        }
        {
            int size = sizes[pg->kind], nslots = PAGE / size, s, live = 0;
            char *base = page_addr(i);
            void *head = freelist[pg->kind];
            void *saved = head;
            for (s = nslots - 1; s >= 0; s--) {
                uint32_t bit = 1u << (s & 31);
                if (pg->alloc[s >> 5] & bit) {
                    if (pg->mark[s >> 5] & bit) {
                        live++;
                        continue;
                    }
                    if (((jobj)(base + s * size))->lock) j2c_monitor_free((jobj)(base + s * size));
                    pg->alloc[s >> 5] &= ~bit;
                }
                *(void **)(base + s * size) = head;
                head = base + s * size;
            }
            memset(pg->mark, 0, sizeof pg->mark);
            if (live) {
                freelist[pg->kind] = head;
                live_bytes += (size_t)live * size;
            } else {
                freelist[pg->kind] = saved;
                pg->kind = FREE;
                free_pages++;
            }
        }
    }
    page_hint = 0;
}

static void flag_classes(void)
{
#ifdef J2C_HAS_java_lang_ref_Reference
    int i;
    for (i = 0; j2c_all_classes[i]; i++) {
        J2cClass *c = j2c_all_classes[i], *s;
        for (s = c; s; s = s->super) {
#ifdef J2C_HAS_java_lang_ref_SoftReference
            if (s == &K_java_lang_ref_SoftReference) c->flags |= J2C_SOFT;
#endif
#ifdef J2C_HAS_java_lang_ref_WeakReference
            if (s == &K_java_lang_ref_WeakReference) c->flags |= J2C_WEAK;
#endif
#ifdef J2C_HAS_java_lang_ref_PhantomReference
            if (s == &K_java_lang_ref_PhantomReference) c->flags |= J2C_WEAK;
#endif
        }
    }
#endif
    classes_flagged = 1;
}

static void process_refs(void)
{
#ifdef J2C_HAS_java_lang_ref_Reference
    size_t i, n = 0;
    for (i = 0; i < nwrefs; i++) {
        S_java_lang_ref_Reference *r = (S_java_lang_ref_Reference *)wrefs[i];
        if (!r->f_referent || is_marked(r->f_referent)) continue;
        r->f_referent = 0;
        if (r->f_queue && !r->f_enqueued) {
            pthread_mutex_lock(&ref_lock);
            push(&pending, &npending, &pcap, (jobj)r);
            pthread_mutex_unlock(&ref_lock);
            n++;
        }
    }
    nwrefs = 0;
    if (n) pthread_cond_signal(&ref_cond);
#endif
}

void j2c_gc_register_final(jobj o)
{
    pthread_mutex_lock(&ref_lock);
    push(&finals, &nfinals, &fcap, o);
    pthread_mutex_unlock(&ref_lock);
}

static void process_finals(void)
{
    size_t i, k = 0, first;
    pthread_mutex_lock(&ref_lock);
    first = nfinq;
    for (i = 0; i < nfinals; i++) {
        if (is_marked(finals[i])) finals[k++] = finals[i];
        else push(&finq, &nfinq, &fqcap, finals[i]);
    }
    nfinals = k;
    for (i = first; i < nfinq; i++) mark(finq[i]);
    if (nfinq > first) pthread_cond_signal(&fin_cond);
    pthread_mutex_unlock(&ref_lock);
    drain();
}

static void finalizer(J2cThread *t)
{
    for (;;) {
        jobj o;
        j2c_enter_native(t);
        pthread_mutex_lock(&ref_lock);
        while (!nfinq) pthread_cond_wait(&fin_cond, &ref_lock);
        pthread_mutex_unlock(&ref_lock);
        j2c_leave_native(t);
        pthread_mutex_lock(&ref_lock);
        o = nfinq ? finq[--nfinq] : 0;
        t->keep[0] = o;
        pthread_mutex_unlock(&ref_lock);
        if (!o) continue;
        j2c_call_finalize(t, o);
        t->keep[0] = 0;
        t->exc = 0;
    }
}

static void ref_handler(J2cThread *t)
{
#ifdef J2C_HAS_java_lang_ref_Reference
    for (;;) {
        jobj r;
        j2c_enter_native(t);
        pthread_mutex_lock(&ref_lock);
        while (!npending) pthread_cond_wait(&ref_cond, &ref_lock);
        pthread_mutex_unlock(&ref_lock);
        j2c_leave_native(t);
        pthread_mutex_lock(&ref_lock);
        r = npending ? pending[--npending] : 0;
        t->keep[0] = r;
        pthread_mutex_unlock(&ref_lock);
        if (!r) continue;
        j2c_call_ref_enqueue(t, r);
        t->keep[0] = 0;
        t->exc = 0;
    }
#else
    (void)t;
#endif
}

void j2c_refs_start(J2cThread *t)
{
    j2c_thread_spawn(t, 0, ref_handler, 1, 5);
    j2c_thread_spawn(t, 0, finalizer, 1, 5);
}

static void mark_roots(void)
{
    jobj **s;
    J2cThread *t;
    int i;
    for (s = j2c_static_refs; *s; s++)
        if (**s) mark(**s);
    for (i = 0; i < j2c_nlits; i++)
        if (j2c_lits[i]) mark(j2c_lits[i]);
    for (i = 0; j2c_all_classes[i]; i++)
        if (j2c_all_classes[i]->classobj) mark(j2c_all_classes[i]->classobj);
    if (oome) mark(oome);
    pthread_mutex_lock(&ref_lock);
    for (i = 0; i < (int)npending; i++) mark(pending[i]);
    for (i = 0; i < (int)nfinq; i++) mark(finq[i]);
    pthread_mutex_unlock(&ref_lock);
    j2c_rt_roots(mark);
    for (t = j2c_threads; t; t = t->next) {
        mark(t->exc);
        mark(t->jthread);
        for (i = 0; i < 4; i++) mark(t->keep[i]);
        for (i = 0; i < t->njlocal; i++) mark(t->jlocal[i]);
        mark_range(&t->regs, (char *)&t->regs + sizeof t->regs);
        if (t->sp && t->top) mark_range(t->sp, t->top);
        drain();
    }
    drain();
}

static int collect(J2cThread *t, int soft)
{
    struct timeval a, b;
    if (!j2c_stop_world(t)) return 0;
    if (stats) gettimeofday(&a, 0);
    pthread_mutex_lock(&heap_lock);
    clear_soft = soft;
    if (!classes_flagged) flag_classes();
    mark_roots();
    process_finals();
    process_refs();
    sweep();
    release();
    gc_target = live_bytes + (slack > live_bytes / 2 ? slack : live_bytes / 2);
    if (gc_target > npages << PSHIFT) gc_target = npages << PSHIFT;
    clear_soft = 0;
    pthread_mutex_unlock(&heap_lock);
    gc_count++;
    if (stats) {
        gettimeofday(&b, 0);
        gc_ms += (b.tv_sec - a.tv_sec) * 1000 + (b.tv_usec - a.tv_usec) / 1000;
        fprintf(stderr, "j2c: gc %d: %lu bytes live, %lu resident, %ld ms total\n", gc_count, (unsigned long)live_bytes,
                (unsigned long)resident, gc_ms);
    }
    j2c_start_world(t);
    return 1;
}

void j2c_gc_collect(J2cThread *t)
{
    collect(t, 0);
}

void j2c_gc_set_oome(jobj e)
{
    oome = e;
}
