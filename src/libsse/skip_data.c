typedef struct {
    char pad0[48];
} Stream;

typedef struct {
    char pad0[16];
    int kind;
    char pad14[8];
    int dim[3];
    int size;
    int f2c;
    Stream stream;
    char pad60[0xf0 - 0x60];
    int err;
    int done;
} Reader;

extern int check_params(Reader *r, int a, int b);
extern int read_int(Stream *s, int *out) __asm__("FUN_0001fd14");
extern int skip_bytes(Stream *s, int n) __asm__("FUN_0001fc4c");
extern int mask_a(int c);
extern int mask_test(int c);
extern int reader_next(Reader *r, int a) __asm__("FUN_0001ead4");

static __inline__ int record_size(Reader *r, Stream *s, int kind, int *size)
{
    int ret = 0;
    int n = 0;
    int sum = 0;
    int i;
    int c;

    if (read_int(s, &n) != 1)
        ret = 0x309;
    else if (kind == 11) {
        n++;
        if (skip_bytes(s, n) != n)
            ret = 0x309;
        sum = r->size;
    } else {
        for (i = 0; i < n; i++) {
            if (read_int(s, &c) != 1) {
                i = n;
                ret = 0x309;
            } else {
                const int width = mask_a(c);

                if (width == 0) {
                    ret = 0x303;
                    i = n;
                } else if (mask_test(c)) {
                    i++;
                    if (i < n) {
                        if (read_int(s, &c) != 1) {
                            i = n;
                            ret = 0x309;
                        }
                        sum += width * -(signed char)c;
                    } else {
                        ret = 0x303;
                        i = n;
                    }
                } else
                    sum += width;
            }
        }
        if (ret == 0)
            for (i = 0; i < 3; i++) {
                if (r->dim[i] != 0)
                    sum *= r->dim[i];
                else
                    i = 3;
            }
    }
    if (ret == 0)
        *size = sum;
    return ret;
}

int skip_data(Reader *r)
{
    int size;
    int ret = check_params(r, 0, 0);
    Stream *s;
    int kind;

    if (ret != 0)
        return ret;
    kind = r->kind;
    s = &r->stream;
    size = 0;
    if (kind == 10 || kind == 11)
        ret = record_size(r, s, kind, &size);
    else
        size = r->size;
    if (ret == 0) {
        if (skip_bytes(s, size) != size)
            ret = 0x309;
        else {
            ret = reader_next(r, 0);
            r->done = 1;
        }
    }
    r->err = ret;
    return ret;
}
