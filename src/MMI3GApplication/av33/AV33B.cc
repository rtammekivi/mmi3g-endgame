/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

int fa089b9834(char *) __asm__("FUN_0836a740");
int fb089b9834(char *, char *) __asm__("FUN_089b97e8");
void fc089b9834(char *, char *) __asm__("FUN_089b95b4");
int fd089b9834(char *, char *) __asm__("FUN_089b9804");
void fe089b9834(char *) __asm__("FUN_089b9614");
typedef void (*V089b9834)(char *);
typedef void (*W089b9834)(char *, char *, short *, char *);

void f089b9834(char *self, char *a, short *b, char *c) __asm__("FUN_089b9834");
void f089b9834(char *self, char *a, short *b, char *c)
{
    char *q = self + 28;
    if ((unsigned char)a[0] == *(unsigned short *)(self + 44)) {
        if (fa089b9834(q)) {
            fb089b9834(c, q);
            char *l = *(char **)(self + 24);
            if (l)
                (*(V089b9834 *)(*(char **)l + 8))(l);
        } else if (b[0] == 0 && b[1] == 0 && *(int *)(c + 16) == 0) {
            char o[28];
            fc089b9834(o, self);
            fd089b9834(q, o);
            fe089b9834(o);
            char *l = *(char **)(self + 24);
            if (l)
                (*(V089b9834 *)(*(char **)l + 8))(l);
        }
    }
    if (a[0] == 0 && b[0] == 0 && b[1] == 0) {
        char *l = *(char **)(self + 24);
        if (l)
            (*(V089b9834 *)(*(char **)l + 20))(l);
    }
    char *l = *(char **)(self + 24);
    if (l)
        (*(W089b9834 *)(*(char **)l + 12))(l, a, b, c);
    if (a[0] == -1 && b[0] == 0 && b[1] == 0) {
        char *m = *(char **)(self + 24);
        if (m)
            (*(V089b9834 *)(*(char **)m + 28))(m);
    }
    __asm__ volatile("" : : "r"(b));
}
