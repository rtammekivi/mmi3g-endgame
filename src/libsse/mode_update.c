typedef struct {
    char pad0[4];
    int f4;
    char pad8[4];
    int f12;
    char pad16[20];
    int f36;
    char pad40[0xd0 - 40];
    char fd0;
    char fd1;
} Mode;

typedef struct {
    int f0;
    int f4;
} Pair;

extern int signal_generate(void *dst, int a, int b, int c);
void clear_flags(void *o);

int mode_update(void *a, void *b, void *c, Mode *o, Pair *p)
{
    int r;
    int s;

    switch (o->f36) {
    case 2:
        r = signal_generate((char *)o + 0xa4, o->f12, o->f4, p->f4);
        break;
    case 3:
        r = signal_generate((char *)o + 120, o->f12, o->f4, p->f0);
        break;
    case 4:
        r = signal_generate((char *)o + 0xa4, o->f12, o->f4, p->f4);
        if (r == 0) {
            o->f36 = 3;
            o->fd1 = r;
        }
        s = signal_generate((char *)o + 120, o->f12, o->f4, p->f0);
        if (s == 0) {
            o->f36 = 2;
            o->fd0 = s;
        }
        r |= s;
        break;
    default:
        r = 1;
    }
    if (r == 0)
        clear_flags(o);
    return 0;
}
