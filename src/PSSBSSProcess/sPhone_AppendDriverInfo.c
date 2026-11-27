/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DriverInfo {
    char name[24];
    int major;
    int minor;
    int patch;
};

struct PhoneResult {
    char pad00[0x14];
    struct DriverInfo *info;
};

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int sPhone_AppendDriverInfo(void *gcf, struct PhoneResult *res) __asm__("FUN_0813adac");

extern const char empty_str[] __asm__("d_08324fd3+1");
extern const char fmt_version[] __asm__("s_083257ac");
extern const char id_name[] __asm__("s_0831dcd4");
extern const char id_version[] __asm__("s_08319c0c");

int sPhone_AppendDriverInfo(void *gcf, struct PhoneResult *res)
{
    int ret;
    char version[20];
    struct DriverInfo *info;

    version[0] = empty_str[0];
    memset(version + 1, 0, sizeof(version) - 1);
    ret = 0;
    if (gcf == 0)
        ret = 2;
    else if (res == 0)
        ret = 2;
    else {
        info = res->info;
        if (info->name[0] != 0)
            StarRec_PAL_sprintf(version, fmt_version, info->major, info->minor, info->patch);
        else
            version[0] = 0;
        if (GCFStruct_AppendStringFV(gcf, id_name, info->name) != 0
            || GCFStruct_AppendStringFV(gcf, id_version, version) != 0)
            ret = 1;
    }
    return ret;
}
