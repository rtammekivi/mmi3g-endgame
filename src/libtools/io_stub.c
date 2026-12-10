int io_stub1(void *h) __asm__("FUN_0001d55c");
int io_stub2(void *h) __asm__("FUN_0001d572");
int io_stub3(void *h, void *p) __asm__("FUN_0001d588");

int io_stub1(void *h)
{
    int rc = 1;
    if (h != 0)
        rc = 7;
    return rc;
}

int io_stub2(void *h)
{
    int rc = 1;
    if (h != 0)
        rc = 7;
    return rc;
}

int io_stub3(void *h, void *p)
{
    int rc = 1;
    if (h != 0) {
        if (p == 0)
            rc = 2;
        else
            rc = 7;
    }
    return rc;
}
