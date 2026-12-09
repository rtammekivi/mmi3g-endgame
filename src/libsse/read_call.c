typedef int (*Reader)();

extern int fn_1edb4(void *a, void *b, int k, int m, Reader cb) __asm__("FUN_0001edb4");
extern int fn_1ee44(void *a, void *b, int c, int n, int k, int m, Reader cb) __asm__("FUN_0001ee44");
extern int mstream_readFloats();
extern int mstream_read32n();
extern int mstream_read16();
extern int mstream_read8();

int read_floats(void *a, void *b)
{
    return fn_1edb4(a, b, 2, 2, mstream_readFloats);
}

int read_floats_n(void *a, void *b, int c)
{
    return fn_1ee44(a, b, c, 4, 2, 2, mstream_readFloats);
}

int read_int32(void *a, void *b)
{
    return fn_1edb4(a, b, 3, 4, mstream_read32n);
}

int read_int32_n(void *a, void *b, int c)
{
    return fn_1ee44(a, b, c, 4, 3, 4, mstream_read32n);
}

int read_int16(void *a, void *b)
{
    return fn_1edb4(a, b, 5, 6, mstream_read16);
}

int read_int16_n(void *a, void *b, int c)
{
    return fn_1ee44(a, b, c, 2, 5, 6, mstream_read16);
}

int read_byte(void *a, void *b)
{
    return fn_1edb4(a, b, 7, 8, mstream_read8);
}

int read_byte_n(void *a, void *b, int c)
{
    return fn_1ee44(a, b, c, 1, 7, 8, mstream_read8);
}

int read_char(void *a, void *b)
{
    return fn_1edb4(a, b, 9, 9, mstream_read8);
}

int read_char_n(void *a, void *b, int c)
{
    return fn_1ee44(a, b, c, 1, 9, 9, mstream_read8);
}
