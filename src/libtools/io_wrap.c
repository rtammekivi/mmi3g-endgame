extern int read_ni2(void *io, void *p, int n);
extern int read_i2_array(void *io, void *p, int n);
extern int write_ni2(void *io, void *p, int n);
extern int write_i2_array(void *io, void *p, int n);
extern int read_ni4(void *io, void *p, int n);
extern int read_i4_array(void *io, void *p, int n);
extern int write_ni4(void *io, void *p, int n);
extern int write_i4_array(void *io, void *p, int n);
extern int read_nr4(void *io, void *p, int n);
extern int read_r4_array(void *io, void *p, int n);
extern int write_nr4(void *io, void *p, int n);
extern int write_r4_array(void *io, void *p, int n);
extern int writestring(void *io, void *p, int n);
extern int readstring(void *io, void *p, int n);

int iof_read_ni2(void **h, void *p) __asm__("FUN_00029038");
int iof_read_ni2(void **h, void *p)
{
    return read_ni2(*h, p, 1);
}

int iof_read_i2_array(void **h, void *p, int *n) __asm__("FUN_00029060");
int iof_read_i2_array(void **h, void *p, int *n)
{
    return read_i2_array(*h, p, *n);
}

int iof_write_ni2(void **h, void *p) __asm__("FUN_00029088");
int iof_write_ni2(void **h, void *p)
{
    return write_ni2(*h, p, 1);
}

int iof_write_i2_array(void **h, void *p, int *n) __asm__("FUN_000290b0");
int iof_write_i2_array(void **h, void *p, int *n)
{
    return write_i2_array(*h, p, *n);
}

int iof_read_ni4(void **h, void *p) __asm__("FUN_000290d8");
int iof_read_ni4(void **h, void *p)
{
    return read_ni4(*h, p, 1);
}

int iof_read_i4_array(void **h, void *p, int *n) __asm__("FUN_00029100");
int iof_read_i4_array(void **h, void *p, int *n)
{
    return read_i4_array(*h, p, *n);
}

int iof_write_ni4(void **h, void *p) __asm__("FUN_00029128");
int iof_write_ni4(void **h, void *p)
{
    return write_ni4(*h, p, 1);
}

int iof_write_i4_array(void **h, void *p, int *n) __asm__("FUN_00029150");
int iof_write_i4_array(void **h, void *p, int *n)
{
    return write_i4_array(*h, p, *n);
}

int iof_read_nr4(void **h, void *p) __asm__("FUN_00029178");
int iof_read_nr4(void **h, void *p)
{
    return read_nr4(*h, p, 1);
}

int iof_read_r4_array(void **h, void *p, int *n) __asm__("FUN_000291a0");
int iof_read_r4_array(void **h, void *p, int *n)
{
    return read_r4_array(*h, p, *n);
}

int iof_write_nr4(void **h, void *p) __asm__("FUN_000291c8");
int iof_write_nr4(void **h, void *p)
{
    return write_nr4(*h, p, 1);
}

int iof_write_r4_array(void **h, void *p, int *n) __asm__("FUN_000291f0");
int iof_write_r4_array(void **h, void *p, int *n)
{
    return write_r4_array(*h, p, *n);
}

int iof_writestring(void **h, void *p, int *n) __asm__("FUN_00029218");
int iof_writestring(void **h, void *p, int *n)
{
    return writestring(*h, p, *n);
}

int iof_readstring(void **h, void *p, int *n) __asm__("FUN_00029240");
int iof_readstring(void **h, void *p, int *n)
{
    return readstring(*h, p, *n);
}
