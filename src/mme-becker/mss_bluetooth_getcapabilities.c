/* asmtree-cflags: -gcc=2.95 -O1 -fno-function-cse */
int mss_bluetooth_getCapabilities(void *mss, unsigned long long msid, unsigned long long *caps)
{
    *caps |= 0x441;
    *caps |= 0x80;
    return 0;
}
