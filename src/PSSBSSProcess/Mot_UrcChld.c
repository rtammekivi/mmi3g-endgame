/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Mot {
    char pad0[0x94];
    char flags[4];
};

int GPhoneFlags_ParseCHLD(void *s, char **p, int *status) __asm__("FUN_081675a4");

void Mot_UrcChld(struct Mot *d, char **p, int *status) __asm__("FUN_08191a80");

void Mot_UrcChld(struct Mot *d, char **p, int *status)
{
    GPhoneFlags_ParseCHLD(d->flags, p, status);
}
