/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int StarRec_PAL_SerialPortWrite(void *io, const void *buf, int len, int *written) __asm__("FUN_08046908");

int writeNetAccessIO(void *io, const void *buf, int len, int *written) __asm__("FUN_08154600");

int writeNetAccessIO(void *io, const void *buf, int len, int *written)
{
    int ret = 0;

    if (io == 0)
        ret = 1;
    else if (buf == 0)
        ret = 1;
    else if (len > 0 && StarRec_PAL_SerialPortWrite(io, buf, len, written) != 0)
        ret = 1;
    return ret;
}
