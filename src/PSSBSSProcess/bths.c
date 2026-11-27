/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include <stdio.h>
#include <string.h>

struct bths_image {
    int id;
    char name[32];
    int size;
};

struct bths_info {
    int unk0;
    int unk4;
    char name[0xb8];
    unsigned count;
    int unkc4;
    struct bths_image image[9];
};

struct bths {
    char pad0[0xd8];
    struct bths_info *info;
    char padf4[0xf4 - 0xdc];
    int progress;
    int cbarg;
    int (*writer)(struct bths *, char *, int);
    char pad100[0x184 - 0x100];
    char addr[12];
    void (*rxhandler)(void);
    int pad194;
    char xmodem[1];
};

typedef void (*bths_progress_cb)(int, int);

void *StarRec_PAL_memset(void *, int, int);
void StarRec_PAL_strcpy(char *, const char *);
int StarRec_PAL_sprintf(char *, const char *, ...);

int bths_send(struct bths *, const char *, int) __asm__("FUN_08101124");
int bths_recv(struct bths *, int *, unsigned short) __asm__("FUN_08100f14");
int bths_putc(struct bths *, char) __asm__("FUN_08101018");
void FUN_081018d4(void);
void FUN_081019e8(void);
void FUN_08101ae0(void);
int FUN_08101810(void);
int FUN_081017ec(void);
int FUN_08101790(void);
int FUN_08101844(struct bths *, char *, int);
int FUN_08101bdc(void *, int (*)(void));
int FUN_08101bfe(void *, int (*)(void));
int FUN_08101c20(void *, int (*)(void));
int FUN_08101d64(void *, int);
int bths_wait(struct bths *, unsigned, int) __asm__("FUN_08101284");
void bths_flush(struct bths *) __asm__("FUN_081013fc");
extern int bths_xmodem_arg __asm__("d_083b7d80");

void FUN_0810114c(struct bths *ctx)
{
    StarRec_PAL_memset(ctx->info, 0, sizeof(struct bths_info));
    StarRec_PAL_strcpy(ctx->info->name, "BTHS");
    ctx->info->count = 5;
    ctx->info->image[0].id = 0;
    StarRec_PAL_strcpy(ctx->info->image[0].name, "CoreApp");
    ctx->info->image[0].size = 0;
    ctx->info->image[1].id = 1;
    StarRec_PAL_strcpy(ctx->info->image[1].name, "T9_LDB");
    ctx->info->image[1].size = 0;
    ctx->info->image[2].id = 2;
    StarRec_PAL_strcpy(ctx->info->image[2].name, "HMI");
    ctx->info->image[2].size = 0;
    ctx->info->image[3].id = 3;
    StarRec_PAL_strcpy(ctx->info->image[3].name, "SwUpd_1");
    ctx->info->image[3].size = 0;
    ctx->info->image[4].id = 4;
    StarRec_PAL_strcpy(ctx->info->image[4].name, "SwUpd_2");
    ctx->info->image[4].size = 0;
    ctx->info->image[5].id = -1;
    *(int *)ctx->info->image[5].name = 0;
    ctx->info->image[5].size = 0;
    ctx->info->image[6].id = -1;
    *(int *)ctx->info->image[6].name = 0;
    ctx->info->image[6].size = 0;
}

int FUN_0810123c(struct bths *ctx, char *p, int n)
{
    int i = 0;

    while (1) {
        if (i >= n)
            break;
        if (bths_putc(ctx, *p) == 0)
            return -1;
        p++;
        i++;
    }
    return 0;
}

int bths_wait(struct bths *ctx, unsigned expect, int timeout)
{
    int resp = 0xff;

    if (expect > 10)
        return 1;
    while (bths_recv(ctx, &resp, timeout) != 0) {
        if (expect == resp)
            return 0;
        return 1;
    }
    return 5;
}

int FUN_081012cc(struct bths *ctx, struct bths_info *info)
{
    int ret;
    unsigned i;
    char buf[8];

    if (info == 0)
        return 1;
    {
        ctx->info = info;
        ctx->rxhandler = FUN_081018d4;
        FUN_0810114c(ctx);
        do {
            ret = bths_send(ctx, "chvi\n", 5);
            if (ret != 0)
                goto out;
            ret = bths_wait(ctx, 8, 30000);
        } while (ret != 0 && ret != 5);
        if (ret == 0) {
            ctx->rxhandler = FUN_081019e8;
            for (i = 0; i < ctx->info->count; i++) {
                StarRec_PAL_sprintf(buf, "chdi %d\n", i);
                bths_send(ctx, buf, strlen(buf));
                ret = bths_wait(ctx, 8, 30000);
                if (ret != 0)
                    break;
            }
        }
out:
        ctx->rxhandler = FUN_08101ae0;
    }
    return ret;
}

int FUN_081013b8(struct bths *ctx)
{
    if (bths_send(ctx, "exit\n", 5) != 0)
        return 6;
    if (bths_wait(ctx, 1, 30000) != 0)
        return 6;
    return 0;
}

void bths_flush(struct bths *ctx)
{
    int c;

    while (bths_recv(ctx, &c, 0) != 0)
        ;
}

int FUN_08101428(struct bths *ctx, bths_progress_cb cb)
{
    char buf[40];

    StarRec_PAL_sprintf(buf, "cp 0xFFFFFFFF 0x%s 0\n", ctx->addr);
    ctx->progress = 0;
    if (cb != 0)
        cb(ctx->cbarg, 0);
    bths_flush(ctx);
    if (bths_send(ctx, buf, strlen(buf)) != 0)
        return 6;
    do {
        if (bths_wait(ctx, 7, 30000) != 0)
            return 6;
        if (cb != 0)
            cb(ctx->cbarg, ctx->progress);
    } while (ctx->progress < 100);
    if (bths_wait(ctx, 1, 30000) != 0)
        return 6;
    return 0;
}

int FUN_081014e0(struct bths *ctx, int all)
{
    char buf[40];

    if (all == 0)
        StarRec_PAL_sprintf(buf, "imi 0x%s\n", ctx->addr);
    else
        StarRec_PAL_sprintf(buf, "imi\n");
    bths_flush(ctx);
    if (bths_send(ctx, buf, strlen(buf)) != 0)
        return 6;
    if (bths_wait(ctx, 1, 30000) != 0)
        return 6;
    return 0;
}

int FUN_08101564(struct bths *ctx, int arg, int len, int (*cb)(void))
{
    char buf[40];
    int ret;
    int (*f)(void);

    StarRec_PAL_sprintf(buf, "loadx\n");
    bths_flush(ctx);
    if (bths_send(ctx, buf, strlen(buf)) != 0)
        return 6;
    f = cb;
    if (f == 0)
        f = FUN_08101810;
    if (FUN_08101bdc(ctx->xmodem, FUN_081017ec) == 0 && FUN_08101bfe(ctx->xmodem, FUN_08101790) == 0
        && FUN_08101c20(ctx->xmodem, f) == 0)
        ctx->writer = FUN_0810123c;
    bths_xmodem_arg = arg;
    ret = FUN_08101d64(ctx->xmodem, len);
    ctx->writer = FUN_08101844;
    if (bths_wait(ctx, 1, 30000) != 0)
        return 6;
    if (ret == 0)
        return 0;
    return 1;
}

int FUN_08101660(struct bths *ctx, bths_progress_cb cb)
{
    char buf[40];

    StarRec_PAL_sprintf(buf, "erase 0x%s\n", ctx->addr);
    ctx->progress = 0;
    if (cb != 0)
        cb(ctx->cbarg, 0);
    bths_flush(ctx);
    if (bths_send(ctx, buf, strlen(buf)) != 0)
        return 6;
    do {
        if (bths_wait(ctx, 7, 60000) != 0)
            return 6;
        if (cb != 0)
            cb(ctx->cbarg, ctx->progress);
    } while (ctx->progress < 100);
    return bths_wait(ctx, 1, 60000);
}

int FUN_08101718(struct bths *ctx)
{
    char buf[40];

    if (bths_wait(ctx, 0, 30000) == 0)
        return 0;
    StarRec_PAL_sprintf(buf, "\n");
    bths_flush(ctx);
    if (bths_send(ctx, buf, strlen(buf)) != 0)
        return 6;
    bths_wait(ctx, 0, 30000);
    return 6;
}
