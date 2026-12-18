/* asmtree-cflags: -gcc=3.4 -O0 */


int Srec_063(int v0) __asm__("FUN_080bb648");

int Srec_063(int v0)
{
    int v4;
    if ((unsigned)v0 <= (unsigned)127) {
        v4 = 1;
    } else {
        if ((unsigned)v0 > (unsigned)239) {
            v4 = 4;
            goto L80bb696;
        }
        if ((unsigned)v0 > (unsigned)223) {
            v4 = 3;
            goto L80bb696;
        }
        if ((unsigned)v0 > (unsigned)191) {
            v4 = 2;
            goto L80bb696;
        }
        v4 = 0;
    }
L80bb696:
    return v4;
}
