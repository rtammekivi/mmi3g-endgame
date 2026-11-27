/* asmtree-cflags: -gcc=2.95 -O1 -fno-function-cse */
#define MSS_ID (*(const char **)0x0822b928)

void *memccpy(void *d, const void *s, int c, unsigned n);

int mss_bluetooth_getid(void *mss, void *dev, char *id, int size)
{
    memccpy(id, MSS_ID, 0, size);
    id[size - 1] = 0;
    return 1;
}
