/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhone {
    char pad00[0xfe8];
    int nadPower;
};

int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int sPhone_AppendNadPower(void *gcf, struct sPhone *p) __asm__("FUN_08137720");

extern const char nad_undefined[] __asm__("s_0832de94");
extern const char nad_check[] __asm__("s_0832deb0");
extern const char nad_off[] __asm__("s_0832dec8");
extern const char nad_on[] __asm__("s_0832dedc");
extern const char nad_reset[] __asm__("s_0832def0");
extern const char id_powerState[] __asm__("s_0831cc68");

int sPhone_AppendNadPower(void *gcf, struct sPhone *p)
{
    int ret = 0;
    const char *v;

    if (gcf == 0)
        ret = 2;
    else if (p == 0)
        ret = 2;
    else {
        switch (p->nadPower) {
        case 0:
            v = nad_undefined;
            break;
        case 1:
            v = nad_check;
            break;
        case 2:
            v = nad_off;
            break;
        case 3:
            v = nad_on;
            break;
        case 4:
            v = nad_reset;
            break;
        default:
            v = nad_undefined;
        }
        if (GCFStruct_AppendIdentFV(gcf, id_powerState, v) != 0)
            ret = 1;
    }
    return ret;
}
