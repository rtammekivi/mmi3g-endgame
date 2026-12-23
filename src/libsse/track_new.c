typedef struct {
    char pad0[240];
    int magic;
    int f244;
} Track;

extern int mem_bytes(void *, int, void **);

int track_new(void *const mem, Track **const out)
{
    int ret;

    if (out == 0)
        ret = 0x101;
    else if (*out != 0)
        ret = 0x304;
    else {
        ret = mem_bytes(mem, sizeof(Track), (void **)out);
        if (ret == 0)
            (*out)->magic = 0x30e;
    }
    return ret;
}
