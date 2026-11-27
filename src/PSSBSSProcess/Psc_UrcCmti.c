/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PscSmsNew {
    unsigned int index : 11;
    unsigned int storage : 5;
    unsigned int : 16;
};

struct Psc {
    unsigned int flags;
    char pad4[0x1c8 - 0x4];
    struct PscSmsNew smsNew;
};

extern const char empty[] __asm__("d_08357c2a+2");

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");
int Psc_SmsStorageFromName(const char *name, unsigned int *storage) __asm__("FUN_08180894");
void Psc_Notify(struct Psc *d, int ev) __asm__("FUN_08180b98");

void Psc_UrcCmti(struct Psc *d, char **p, int *status) __asm__("FUN_08184810");

void Psc_UrcCmti(struct Psc *d, char **p, int *status)
{
    char mem[10];
    unsigned int index = 0;
    unsigned int storage;

    mem[0] = empty[0];
    memset(mem + 1, 0, sizeof mem - 1);
    GPhoneParse_QuotedString(p, status, mem, sizeof mem, ',');
    GPhoneParse_UInt(p, status, &index, 0);
    if (*status == 1) {
        if (Psc_SmsStorageFromName(mem, &storage) == 0) {
            d->smsNew.index = index;
            d->smsNew.storage = storage;
            Psc_Notify(d, 20);
        }
    } else
        d->flags |= 2;
}
