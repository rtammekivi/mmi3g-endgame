/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneInd {
    char pad00[0x0c];
    void *tasks;
    char pad10[0x50 - 0x10];
    char tab[0x124 - 0x50];
};

extern const char s_empty[] __asm__("d_08355222+2");

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int GPhoneTask_GetCurrent(void *l, void **out) __asm__("FUN_08163820");
int GPhoneJob_Restart(void *j) __asm__("FUN_081673c4");
int GPhoneParse_Char(char **p, int *status, char c) __asm__("FUN_081639ac");
unsigned int GPhoneParse_SkipTo(char **p, int *status, unsigned int max, char c) __asm__("FUN_08163a2a");
int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");
int GPhoneParse_String(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163f38");
int GPhoneIndTab_Upper(char *s) __asm__("FUN_081a19f4");
int GPhoneIndTab_SetName(void *t, const char *name, int n) __asm__("FUN_081a1bd8");
int GPhoneIndTab_FindByIndex(void *t, int idx, int a) __asm__("FUN_081a1c14");
int GPhoneIndTab_SetValue(void *t, int n, int v) __asm__("FUN_081a1ac8");

int GPhoneInd_ParseCIND(struct GPhoneInd *ind, char **p, int *status) __asm__("FUN_0816798c");

int GPhoneInd_ParseCIND(struct GPhoneInd *ind, char **p, int *status)
{
    int ret;
    int i = 1;
    char name[25];
    void *job;
    int val;

    name[0] = s_empty[0];
    memset(name + 1, 0, 24);
    val = 0;
    ret = 0;
    job = 0;
    GPhoneTask_GetCurrent(ind->tasks, &job);
    if (job != 0)
        GPhoneJob_Restart(job);
    if ((unsigned char)(**p - '0') <= 9) {
        do {
            GPhoneParse_UInt(p, status, &val, 0);
            if (*status != 1)
                break;
            GPhoneIndTab_SetValue(ind->tab, GPhoneIndTab_FindByIndex(ind->tab, i, 0), val);
            i++;
        } while (GPhoneParse_Char(p, status, ',') != 0);
    } else {
        do {
            while (GPhoneParse_Char(p, status, '(') != 0)
                ;
            if (**p == '"')
                GPhoneParse_QuotedString(p, status, name, 25, ',');
            else
                GPhoneParse_String(p, status, name, 25, ',');
            if (*status == 1) {
                GPhoneIndTab_Upper(name);
                GPhoneIndTab_SetName(ind->tab, name, i);
            }
            GPhoneParse_SkipTo(p, status, 2, ')');
            i++;
        } while (GPhoneParse_Char(p, status, ',') != 0);
    }
    return ret;
}
