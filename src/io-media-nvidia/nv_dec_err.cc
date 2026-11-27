/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
bool gj_err_retry(void *p, unsigned e) __asm__("FUN_082054e0");
bool gj_err_retry(void *p, unsigned e)
{
    switch (e) {
    case 0x80000040:
    case 0x80000042:
    case 0x80000043:
        return true;
    }
    return false;
}
