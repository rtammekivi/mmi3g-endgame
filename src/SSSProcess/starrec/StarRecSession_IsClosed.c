/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

int StarRecSession_IsClosed(void *session) __asm__("FUN_080a90e6");

int StarRecSession_IsClosed(void *session)
{
    return ((int *)session)[335] != 1;
}
