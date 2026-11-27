/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Hfp15 {
    char pad0[0x10];
    int type;
    char pad14[0x248 - 0x14];
    char job3[4];
};

int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
void Hfp15_UrcOk(struct Hfp15 *d, char **line, int *status) __asm__("FUN_0818d104");
void Hfp15_UrcError(struct Hfp15 *d, char **line, int *status) __asm__("FUN_0818d1dc");

void Hfp15_UrcCmsError(struct Hfp15 *d, char **line, int *status) __asm__("FUN_0818d370");

void Hfp15_UrcCmsError(struct Hfp15 *d, char **line, int *status)
{
    int code = -1;

    GPhoneParse_UInt(line, status, &code, 0);
    if (*status == 1 && code == 321 && GPhoneJob_GetState(d->job3) == 3 && d->type == 56)
        Hfp15_UrcOk(d, line, status);
    else
        Hfp15_UrcError(d, line, status);
}
