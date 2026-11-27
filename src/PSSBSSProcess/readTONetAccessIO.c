/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int StarRec_PAL_SerialPortReadTO(void *io, void *buf, int len, int *nread, void *timeout) __asm__("FUN_08048d04");

int readTONetAccessIO(void *io, void *buf, int len, int *nread, void *timeout) __asm__("FUN_081545b4");

int readTONetAccessIO(void *io, void *buf, int len, int *nread, void *timeout)
{
    int ret = 0;
    int rc;

    if (io == 0)
        ret = 1;
    else if (buf == 0)
        ret = 1;
    else if (timeout == 0)
        ret = 1;
    else if (len > 0) {
        rc = StarRec_PAL_SerialPortReadTO(io, buf, len, nread, timeout);
        if (rc != 0 && rc != 4)
            ret = 1;
    } else
        *nread = 0;
    return ret;
}
