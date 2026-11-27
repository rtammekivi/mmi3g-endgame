/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: calloc=0x08045510 free=0x08045e64 pthread_mutex_init=0x08045d14 pthread_cond_init=0x0804581c pthread_mutex_destroy=0x08045c3c pthread_cond_destroy=0x08045cb4 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c pthread_cond_wait=0x08045c54 pthread_cond_signal=0x08045024 */
typedef struct { int w[2]; } bq_mutex_t;
typedef struct { int w[2]; } bq_cond_t;

void *calloc(unsigned n, unsigned sz);
void free(void *p);
int pthread_mutex_init(bq_mutex_t *m, void *a);
int pthread_cond_init(bq_cond_t *c, void *a);
int pthread_mutex_destroy(bq_mutex_t *m);
int pthread_cond_destroy(bq_cond_t *c);
int pthread_mutex_lock(bq_mutex_t *m);
int pthread_mutex_unlock(bq_mutex_t *m);
int pthread_cond_wait(bq_cond_t *c, bq_mutex_t *m);
int pthread_cond_signal(bq_cond_t *c);

struct bq_slot {
    int a;
    int b;
};

struct bq_ops {
    int pad[4];
    void (*ref)(void *x);
    void (*unref)(void *x);
};

struct bq_queue;

struct bq_node {
    int size;
    unsigned used;
    struct bq_queue *owner;
    void *refs[4];
    struct bq_slot *slots;
    struct bq_node *next;
    struct bq_node *prev;
};

struct bq_queue {
    int count;
    int size;
    bq_mutex_t mutex;
    bq_cond_t cond;
    struct bq_slot *slots;
    struct bq_node *nodes;
    struct bq_node *free;
    struct bq_node *busy;
};

int FUN_08095f00(struct bq_queue **out, int count, int size)
{
    struct bq_queue *q;
    struct bq_node *n = 0;
    struct bq_slot *s = 0;
    int err, i, j;

    if (!out || !count || !size)
        return 22;
    q = calloc(1, sizeof(*q));
    if (!q)
        goto nomem;
    n = calloc(count, sizeof(*n));
    if (!n)
        goto nomem;
    s = calloc(count * size, sizeof(*s));
    if (!s) {
nomem:
        err = 12;
        goto fail;
    }
    err = pthread_mutex_init(&q->mutex, 0);
    if (err)
        goto fail;
    err = pthread_cond_init(&q->cond, 0);
    if (err)
        goto destroy;
    q->count = count;
    q->size = size;
    q->slots = s;
    q->nodes = n;
    q->free = n;
    for (i = 0; i < count; i = j) {
        n->slots = s;
        n->size = size;
        j = i + 1;
        if (j < count)
            n->next = n + 1;
        if (i)
            n->prev = n - 1;
        n++;
        s += size;
    }
    *out = q;
    return 0;
destroy:
    pthread_mutex_destroy(&q->mutex);
fail:
    *out = 0;
    free(n);
    free(s);
    free(q);
    return err;
}

int FUN_08096040(struct bq_queue *q)
{
    if (!q)
        return 22;
    pthread_mutex_destroy(&q->mutex);
    pthread_cond_destroy(&q->cond);
    free(q->nodes);
    free(q->slots);
    free(q);
    return 0;
}

int FUN_080960a0(struct bq_queue *q, struct bq_node **out, int nowait)
{
    struct bq_node *n = 0;

    if (!q || !out)
        return 22;
    *out = n;
    if (!q->free && nowait)
        return 11;
    pthread_mutex_lock(&q->mutex);
    while (!q->free)
        pthread_cond_wait(&q->cond, &q->mutex);
    *out = q->free;
    n = q->free;
    q->free = n->next;
    if (q->free)
        q->free->prev = 0;
    n->next = q->busy;
    n->prev = 0;
    if (q->busy)
        q->busy->prev = n;
    q->busy = n;
    n->owner = q;
    pthread_mutex_unlock(&q->mutex);
    return 0;
}

int FUN_08096160(struct bq_node *n, struct bq_ops *ops)
{
    struct bq_queue *q;
    int i = 0;

    if (!n)
        return 22;
    q = n->owner;
    n->owner = 0;
    pthread_mutex_lock(&q->mutex);
    for (i = 0; i <= 3; i++) {
        if (n->refs[i])
            ops->unref(n->refs[i]);
        n->refs[i] = 0;
    }
    n->used = 0;
    if (n->next)
        n->next->prev = n->prev;
    if (n->prev)
        n->prev->next = n->next;
    else
        q->busy = n->next;
    n->next = q->free;
    n->prev = 0;
    if (q->free)
        q->free->prev = n;
    else
        pthread_cond_signal(&q->cond);
    q->free = n;
    pthread_mutex_unlock(&q->mutex);
    return 0;
}

int FUN_08096240(struct bq_node *n, int idx, struct bq_ops *ops, void *ref, int a, int b)
{
    int found = 0;
    int i = 0;

    if (!n || !ops || !ref || !a)
        return 22;
    if (idx >= n->owner->size)
        return 41;
    switch (idx) {
    case -1:
        n->used = i;
        idx = 0;
        break;
    case -2:
        if (n->used >= n->owner->size)
            return 22;
        idx = n->used;
        break;
    default:
        if (idx < 0)
            return 22;
    }
    for (i = 0; i <= 3; i++) {
        if (ref == n->refs[i]) {
            found = 1;
            break;
        }
    }
    if (!found) {
        for (i = 0; i <= 3; i++) {
            if (!n->refs[i]) {
                n->refs[i] = ref;
                ops->ref(ref);
                break;
            }
        }
        if (i > 3)
            return 22;
    }
    n->slots[idx].a = a;
    n->slots[idx].b = b;
    if (idx >= n->used)
        n->used++;
    return 0;
}
