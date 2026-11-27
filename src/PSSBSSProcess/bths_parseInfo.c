/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include <string.h>

struct bths_info {
    int unk0;
    int unk4;
    char manufacturer[0x1a - 0x08];
    char model[0x29 - 0x1a];
    char revision[0x33 - 0x29];
    char serial[0x42 - 0x33];
    char hwVersion[0x4c - 0x42];
    char swVersion[0x5f - 0x4c];
    char date[0xc0 - 0x5f];
    unsigned count;
};

struct bths {
    char pad0[0xd8];
    struct bths_info *info;
};

char *bths_nextField(char *s) __asm__("FUN_08101880");
char *StarRec_PAL_strncpy(char *d, const char *s, int n) __asm__("FUN_08048c40");
int StarRec_PAL_atoi32(const char *s) __asm__("FUN_08048a64");

int bths_parseInfo(struct bths *ctx, char *s) __asm__("FUN_081018d4");

int bths_parseInfo(struct bths *ctx, char *s)
{
    char *p;
    char *q;
    char num[2];

    p = bths_nextField(s);
    if (p == 0)
        return 2;
    q = strchr(p, '"');
    StarRec_PAL_strncpy(ctx->info->manufacturer, p, q - p);
    p = bths_nextField(p);
    q = strchr(p, '"');
    StarRec_PAL_strncpy(ctx->info->model, p, q - p);
    p = bths_nextField(p);
    q = strchr(p, '"');
    StarRec_PAL_strncpy(ctx->info->revision, p, q - p);
    p = bths_nextField(p);
    q = strchr(p, '"');
    StarRec_PAL_strncpy(ctx->info->serial, p, q - p);
    p = bths_nextField(p);
    q = strchr(p, '"');
    StarRec_PAL_strncpy(ctx->info->hwVersion, p, q - p);
    p = bths_nextField(p);
    q = strchr(p, '"');
    StarRec_PAL_strncpy(ctx->info->swVersion, p, q - p);
    p = bths_nextField(p);
    q = strchr(p, '"');
    StarRec_PAL_strncpy(ctx->info->date, p, q - p);
    p = bths_nextField(p);
    num[0] = *p;
    num[1] = 0;
    ctx->info->count = StarRec_PAL_atoi32(num);
    return 8;
}
