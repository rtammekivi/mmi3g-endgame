/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneCpin {
    unsigned int open : 1;
    unsigned int busy : 1;
    unsigned int pend : 1;
    unsigned int retry : 1;
    unsigned int : 28;
    int (*check)(void *ctx, int res);
    void *ctx;
    char at[0x48 - 0x0c];
    void *feat;
};

extern const char s_ready[] __asm__("s_0835a764");
extern const char s_sim[] __asm__("s_0835a76c");
extern const char s_pin[] __asm__("d_0835a771+3");
extern const char s_puk[] __asm__("d_0835a771+7");

int GPhoneSrv_GetSignal(void *s) __asm__("FUN_0815b3de");
int GPhoneSrv_SetParam17(void *s, unsigned int v) __asm__("FUN_0815aee0");
int GPhoneParse_Literal(char **p, int *status, const char *s) __asm__("FUN_081639d8");

int GPhoneCpin_Parse(struct GPhoneCpin *c, char **line, int *status, int *out) __asm__("FUN_081a31b0");

int GPhoneCpin_Parse(struct GPhoneCpin *c, char **line, int *status0, int *out)
{
    register int *status __asm__("r11") = status0;
    int r = 9;
    char *save = *line;
    if (c->retry) {
        int s = GPhoneSrv_GetSignal(c->feat);
        if (s != 2 && s != 3 && s != 5)
            GPhoneSrv_SetParam17(c->feat, 2);
    }
    if (GPhoneParse_Literal(line, status, s_ready))
        r = 2;
    else if (GPhoneParse_Literal(line, status, s_sim)) {
        if (GPhoneParse_Literal(line, status, s_pin))
            r = (**line == '2') + 3;
        else if (GPhoneParse_Literal(line, status, s_puk))
            r = (**line == '2') + 5;
    }
    if (r == 9)
        *line = save;
    *out = r;
    return 0;
}
