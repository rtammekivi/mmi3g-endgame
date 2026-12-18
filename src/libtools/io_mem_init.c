typedef int (*IoFn)();

typedef struct Io {
    IoFn fn[5];
    char w20[168];
    char *data;
    unsigned int cap;
    unsigned int len;
    unsigned int pos;
} Io;

extern int io_mem_read() __asm__("FUN_0001d194") __attribute__((visibility("hidden")));
extern int io_mem_write() __asm__("FUN_0001d220") __attribute__((visibility("hidden")));
extern int io_mem_seek() __asm__("FUN_0001d2ac") __attribute__((visibility("hidden")));
extern int io_mem_getbase() __asm__("FUN_0001d308") __attribute__((visibility("hidden")));
extern int io_mem_getptr() __asm__("FUN_0001d334") __attribute__((visibility("hidden")));
extern int io_init(Io *h, unsigned int mode, int flags) __asm__("FUN_0001adcc");
void *internStarRec_PAL_calloc(unsigned int count, unsigned int size);
void internStarRec_PAL_free(void *p);

int StarRec_IoMemInit(Io **out, char *buf, unsigned int size, unsigned int used, unsigned int mode, int flags)
{
    int rc = 0;
    Io *p;

    if (out == 0)
        rc = 2;
    else if (buf == 0)
        rc = 2;
    else if (size == 0)
        rc = 2;
    else if (used > size)
        rc = 2;
    else {
        switch (mode) {
        case 0:
        case 1:
        case 5:
        case 6:
            break;
        case 3:
        case 4:
            if (used != 0)
                rc = 2;
            break;
        default:
            rc = 2;
        }
        if (rc == 0) {
            p = internStarRec_PAL_calloc(204, 1);
            if (p == 0)
                rc = 10;
            else {
                *out = p;
                p->fn[0] = io_mem_read;
                p->fn[1] = io_mem_write;
                p->fn[2] = io_mem_seek;
                p->fn[3] = io_mem_getbase;
                p->fn[4] = io_mem_getptr;
                p->pos = rc;
                p->cap = size;
                p->len = used;
                p->data = buf;
                rc = io_init(p, mode, flags);
                if (rc != 0) {
                    internStarRec_PAL_free(p);
                    *out = 0;
                }
            }
        }
    }
    return rc;
}
