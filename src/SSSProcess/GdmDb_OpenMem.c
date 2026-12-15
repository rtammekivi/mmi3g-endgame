/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

int StarRec_IoMemInit(void **io, void *buf, unsigned int size, unsigned int cap, int mode, int flags);
int StarRec_IoMemClose(void **io);

int GdmDb_OpenMem(void **out, void *buf, unsigned int size) __asm__("FUN_08052bdc");

int GdmDb_OpenMem(void **out, void *buf, unsigned int size)
{
    void *io = 0;
    int ret = 0;
    int r;

    if (buf == 0 || out == 0 || *out != 0) {
        ret = 2;
    } else {
        r = StarRec_IoMemInit(&io, buf, size, size, 5, 0);
        if (r == 0)
            *out = io;
        else if (r == 1 || r == 2)
            ret = 2;
        else
            ret = 18;
    }
    if (ret != 0 && io != 0)
        StarRec_IoMemClose(&io);
    return ret;
}
