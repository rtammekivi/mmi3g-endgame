/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: _ZN9S0804c8d4D0Ev=0x0804c87c _ZN9S0804c8d4D1Ev=0x0804c8d4 _ZN9S0804c8d4C1Ev=0x0804c804 _ZTV9S0804c8d4=0x0804ed60 */

extern "C" {
int socket(int domain, int type, int protocol);
void perror(const char *s);
int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);
}

int errno0804caec() __asm__("FUN_08046cf0");
int open0804caec() __asm__("FUN_0804caec");

int open0804caec()
{
    int s = socket(2, 1, 6);
    if (s == -1) {
        errno0804caec();
        perror("socket");
    }
    return s;
}

extern int count0804c8d4 __asm__("d_0805161c");
void unregister0804c8d4(void *owner, void *p) __asm__("FUN_0804c79c");
void close0804c8d4(void *p) __asm__("FUN_0804c850");
void last0804c8d4() __asm__("FUN_0804cadc");
int first0804c8d4() __asm__("FUN_0804cacc");
void open0804c8d4(void *p) __asm__("FUN_0804c7e4");

struct S0804c8d4 {
    int fd;
    void *owner;
    S0804c8d4();
    virtual ~S0804c8d4();
};

S0804c8d4::S0804c8d4()
{
    fd = -1;
    owner = 0;
    if (count0804c8d4 == 0)
        first0804c8d4();
    count0804c8d4++;
    open0804c8d4(this);
}

S0804c8d4::~S0804c8d4()
{
    if (owner)
        unregister0804c8d4(owner, this);
    close0804c8d4(this);
    if (--count0804c8d4 == 0)
        last0804c8d4();
}

extern char mutex0804519c[] __asm__("d_080518f0");
extern char map0804519c[] __asm__("d_080518b0");
int indexOfKey0804519c(void *map, const int *key) __asm__("FUN_08044844");
void removeAt0804519c(void *map, int i) __asm__("FUN_08045078");
void remove0804519c(int key) __asm__("FUN_0804519c");

void remove0804519c(int key)
{
    pthread_mutex_lock(mutex0804519c);
    int i = indexOfKey0804519c(map0804519c, &key);
    if (i != -1)
        removeAt0804519c(map0804519c, i);
    pthread_mutex_unlock(mutex0804519c);
}

struct H080459a0 {
    int *p;
};

void release080459a0(H080459a0 *h) __asm__("FUN_0804afb8");
void attach080459a0(H080459a0 *h, int copy, unsigned int n) __asm__("FUN_0804b018");
H080459a0 *assign080459a0(H080459a0 *h, const H080459a0 *o) __asm__("FUN_080459a0");

H080459a0 *assign080459a0(H080459a0 *h, const H080459a0 *o)
{
    if (h->p != o->p) {
        release080459a0(h);
        h->p = o->p;
        attach080459a0(h, 0, o->p[1]);
    }
    return h;
}

extern "C" int atomic_sub_value(volatile int *p, int v);
extern int empty0804afb8[] __asm__("d_080505cc");
void free0804afb8(void *p) __asm__("FUN_08045790");

void release080459a0(H080459a0 *h)
{
    if (h->p != empty0804afb8 && *h->p != 0) {
        int busy = atomic_sub_value(h->p, 1) != 1;
        if (!busy) {
            free0804afb8(h->p);
            h->p = empty0804afb8;
        }
    }
}

extern "C" void atomic_add(volatile unsigned int *p, unsigned int v);
extern "C" void *memcpy(void *d, const void *s, unsigned int n);
void *new0804b018(unsigned int n) __asm__("FUN_0804584c");

void attach080459a0(H080459a0 *h, int copy, unsigned int n)
{
    if (copy != 0 || (unsigned int)h->p[1] < n) {
        if ((unsigned int)h->p[0] > 1 || (unsigned int)h->p[1] < n) {
            unsigned int size = n + 20;
            int *np = (int *)new0804b018(size);
            int *old = h->p;
            unsigned int len = old[1];
            if (n >= len)
                memcpy(np, old, len + 20);
            else if (old != empty0804afb8)
                memcpy(np, old, size);
            else
                memcpy(np, old, 20);
            np[0] = 1;
            np[1] = n;
            release080459a0(h);
            h->p = np;
        }
    } else {
        atomic_add((unsigned int *)h->p, 1);
    }
}

extern unsigned char utf8Len0804b0c4[] __asm__("d_080504cc");
void assign0804b0c4(H080459a0 *h, const char *s, unsigned int n) __asm__("FUN_0804b0c4");

void assign0804b0c4(H080459a0 *h, const char *s, unsigned int n)
{
    attach080459a0(h, 1, n);
    unsigned int len = 0;
    const char *p = s;
    while (len < n) {
        unsigned char k = utf8Len0804b0c4[(unsigned char)*p++];
        unsigned int next = len + k;
        if (((next > n) | (k == 0xff)) != 0)
            break;
        if (k > 1) {
            unsigned char m = k - 1;
            while (m-- != 0) {
                if (*p >= 0)
                    break;
                p++;
            }
            if (++m != 0)
                break;
        }
        len = next;
        h->p[3]++;
    }
    h->p[2] = len;
    if (len) {
        memcpy((char *)h->p + 17, s, h->p[2]);
        ((char *)h->p)[17 + h->p[2]] = 0;
    }
}
