typedef struct HD { char name[20]; int a, b; char s1[50]; char s2[50]; } HD;
typedef struct X { int p[15]; int w60; } X;
typedef struct Io { int w0[5]; int mode; int w24[8]; HD h; } Io;
extern unsigned StarRec_PAL_strlen(const char *s);
extern char *StarRec_PAL_strcpy(char *a, const char *b);

int StarRec_IoHeaderSet(Io *h, const char *name, int a, int b, const char *s1, const char *s2)
{
    int rc = 0;
    if (h == 0)
        rc = 1;
    else if (name == 0)
        rc = 2;
    else if (s1 == 0)
        rc = 2;
    else if (s2 == 0)
        rc = 2;
    else {
        int mode = h->mode;
        X *x;
        if (mode != 4)
            rc = 4;
        else if (x = (X *)((char *)h + 124), x->w60 != 0)
            rc = 4;
        else if (StarRec_PAL_strlen(name) > 19)
            rc = 2;
        else if (StarRec_PAL_strlen(s1) > 49)
            rc = 2;
        else {
            HD *d = &h->h;
            StarRec_PAL_strcpy(d->name, name);
            d->a = a;
            d->b = b;
            StarRec_PAL_strcpy(h->h.s1, s1);
            StarRec_PAL_strcpy(d->s2, s2);
            x->w60 = mode;
        }
    }
    return rc;
}
