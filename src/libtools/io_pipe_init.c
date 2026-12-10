typedef int (*IoFn)(void);

typedef struct IoPH {
    IoFn fn[5];
    char p20[168];
    char pipe[4];
} IoPH;

extern int io_p0(void) __asm__("FUN_0001d4ac") __attribute__((visibility("hidden")));
extern int io_p1(void) __asm__("FUN_0001d504") __attribute__((visibility("hidden")));
extern int io_p2(void) __asm__("FUN_0001d55c") __attribute__((visibility("hidden")));
extern int io_p3(void) __asm__("FUN_0001d572") __attribute__((visibility("hidden")));
extern int io_p4(void) __asm__("FUN_0001d588") __attribute__((visibility("hidden")));
extern int io_init(IoPH *h, int mode, int arg) __asm__("FUN_0001adcc");
extern int StarRec_PAL_PipeCreate(void *p, void *name, int mode);
extern void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
extern void internStarRec_PAL_free(void *p);

int io_pipe_init(IoPH **out, void *name, int mode, int arg) __asm__("FUN_0001d5a4");

int io_pipe_init(IoPH **out, void *name, int mode, int arg)
{
    int dir = 1;
    register int rc __asm__("r9") = 0;
    IoPH *h;

    if (out == 0)
        rc = 2;
    else if (name == 0)
        rc = 2;
    else {
        switch (mode) {
        case 0:
        case 1:
            dir = 0;
            break;
        case 3:
        case 4:
            dir = 1;
            break;
        default:
            rc = 2;
        }
        if (rc == 0) {
            rc = 10;
            h = internStarRec_PAL_calloc(0xc0, 1);
            if (h != 0) {
                *out = h;
                h->fn[0] = io_p0;
                h->fn[1] = io_p1;
                h->fn[2] = io_p2;
                h->fn[3] = io_p3;
                h->fn[4] = io_p4;
                if (StarRec_PAL_PipeCreate(h->pipe, name, dir) == 0 && (rc = io_init(*out, mode, arg)) != 0) {
                    internStarRec_PAL_free(h);
                    *out = 0;
                }
            }
        }
    }
    return rc;
}
