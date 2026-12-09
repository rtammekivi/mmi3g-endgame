typedef struct {
    char pad0[36];
    int f24;
    char pad1[0xd0 - 40];
    char fd0;
    char fd1;
} Flags;

void clear_flags(Flags *s)
{
    int z = 0;

    s->fd0 = z;
    s->f24 = z;
    s->fd1 = z;
}
