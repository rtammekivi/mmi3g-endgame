/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");
int GPhoneFlags_SetMask(unsigned char *f, int v) __asm__("FUN_081674f0");

void GPhoneFlags_ParseBRSF(unsigned char *f, char **p, int *status) __asm__("FUN_08167560");

void GPhoneFlags_ParseBRSF(unsigned char *f, char **p, int *status)
{
    int v = 0;

    GPhoneParse_UInt(p, status, &v, 0);
    if (*status == 1)
        GPhoneFlags_SetMask(f, v);
}
