/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: */
unsigned char dataSetChecksum(const char *data, int size) __asm__("FUN_08521f3e");

unsigned char dataSetChecksum(const char *data, int size)
{
    unsigned char sum = 0;
    int even = 1;
    const char *p = data;
    const char *end = data + size;
    if (data) {
        while (p < end) {
            if (even) {
                sum = (unsigned char)(sum + *p);
                p++;
            } else {
                sum += (unsigned char)*p++ * 13;
            }
            even = 1 ^ even;
        }
    }
    return sum;
}
