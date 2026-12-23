#define HIDDEN __attribute__((visibility("hidden"), nocommon))

int log_level HIDDEN;
int ring_size HIDDEN;
volatile int ring_write HIDDEN;
volatile int ring_read HIDDEN;
long long (*log_clock)(void) HIDDEN;
char *ring_buf HIDDEN;
static const char *ring_cut = "\n\n***** DATA CUT *****\n\n";

extern void *internStarRec_PAL_malloc(unsigned n);
extern void internStarRec_PAL_free(void *p);

int ring_init(int rate, unsigned size, void *cb) __asm__("FUN_00029a00");
void ring_put(const char *s) __asm__("FUN_00029ae4");
void ring_get(char **p, int *n) __asm__("FUN_00029b94");

int ring_init(int rate, unsigned size, void *cb)
{
    if (cb == 0 || rate <= 0)
        return 2;
    if (size < 1024)
        size = 1024;
    ring_buf = internStarRec_PAL_malloc(size);
    if (ring_buf == 0)
        return 1;
    log_level = rate;
    log_clock = cb;
    ring_size = size;
    ring_write = ring_read = 0;
    return 0;
}

void FUN_00029aa0(void)
{
    char *b = ring_buf;
    log_level = 0;
    internStarRec_PAL_free(b);
    ring_buf = 0;
}

void ring_put(const char *s)
{
    int flag = 0;
    const char *s0 = s;
    int r = ring_read;
    int w = ring_write;

    if (*s != 0) {
        do {
            ring_buf[w] = *s++;
            w++;
            if (w >= ring_size)
                w = 0;
            if (w == r) {
                r++;
                flag = 1;
                if (r >= ring_size)
                    r = 0;
            }
        } while (*s != 0);
    }
    if (flag != 0) {
        if (s0 != ring_cut) {
            ring_write = w;
            ring_read = r;
            ring_put(ring_cut);
        }
    }
    ring_write = w;
    ring_read = r;
}

void ring_get(char **p, int *n)
{
    if (ring_read == ring_write) {
        *p = 0;
        *n = 0;
    } else {
        *p = ring_buf + ring_read;
        if (ring_read < ring_write) {
            *n = ring_write - ring_read;
            ring_read = ring_write;
        } else {
            *n = ring_size - ring_read;
            ring_read = 0;
        }
    }
}
