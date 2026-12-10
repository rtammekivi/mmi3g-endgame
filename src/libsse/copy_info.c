typedef struct {
    int a;
    float b;
    short c;
    short d;
} Info;

typedef struct {
    char pad[0xd4];
    float f212;
    char pad2[0xe2 - 0xd8];
    unsigned short f226;
} Src;

int copy_info(Src *s, Info *o)
{
    int ret = 0;

    if ((s == 0) | (o == 0))
        ret = 0x101;
    else {
        o->a = s->f226;
        o->b = s->f212;
        o->c = -191;
        o->d = -191;
    }
    return ret;
}
