/* cflags: -gcc=3.4 -qnx -m4a -Os -fno-regmove -fno-omit-frame-pointer -fno-delayed-branch -fno-strict-aliasing */
/* asmtree-syms: malloc=0x08b04b38 free=0x08b03e10 memset=0x08a68268 zcalloc=0x08c3704c zcfree=0x08c370a8 */
#include <stdlib.h>
#include <string.h>

typedef void *voidpf;

voidpf zcalloc(voidpf opaque, unsigned items, unsigned size)
{
    voidpf p;
    int n;

    if ((items >> 31 | size >> 31) != 0 || (n = items * size) <= 0)
        return 0;
    p = malloc(n);
    if (p)
        memset(p, 0, n);
    return p;
}

void zcfree(voidpf opaque, voidpf ptr)
{
    if (ptr)
        free(ptr);
}
