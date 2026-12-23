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
extern int mstream_read32(Stream *s, int *out);
extern int mstream_skip(Stream *s, int n);
extern int mask_a(int c);
extern int mask_test(int c);
extern int reader_check(Reader *r, int a);
static __inline__ int record_size(Reader *r, int kind, int *size)
{
    int ret = 0;
    int n = 0;
    int sum = 0;
    Stream *s = &r->stream;
    int i;
    int c;

    if (mstream_read32(s, &n) != 1)
        ret = 0x309;
    else if (kind == 11) {
        n++;
        if (mstream_skip(s, n) != n)
            ret = 0x309;
        sum = r->size;
    } else {
        for (i = 0; i < n; i++) {
            if (mstream_read32(s, &c) != 1) {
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
                        if (mstream_read32(s, &c) != 1) {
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

    if (ret == 0) {
        kind = r->kind;
        size = 0;
        s = &r->stream;
        if (kind == 10 || kind == 11)
            ret = record_size(r, kind, &size);
        else
            size = r->size;
        if (ret == 0) {
            if (mstream_skip(s, size) != size)
                ret = 0x309;
            else {
                ret = reader_check(r, 0);
                r->done = 1;
            }
        }
        r->err = ret;
    }
    return ret;
}
