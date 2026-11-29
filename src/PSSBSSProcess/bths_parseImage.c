/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct bths_image {
    int id;
    char name[32];
    int size;
};

struct bths_info {
    char pad0[0xc8];
    struct bths_image image[9];
};

struct bths {
    char pad0[0xd8];
    struct bths_info *info;
};

unsigned int strlen(const char *s) __asm__("FUN_08048f34");
char *StarRec_PAL_strncpy(char *d, const char *s, int n) __asm__("FUN_08048c40");
void *StarRec_PAL_memset(void *d, int c, int n) __asm__("FUN_08047174");
int StarRec_PAL_isdigit(int c) __asm__("FUN_08048a2c");
int StarRec_PAL_atoi32(const char *s) __asm__("FUN_08048a64");

int bths_parseImage(struct bths *ctx, char *s) __asm__("FUN_081019e8");

int bths_parseImage(struct bths *ctx, char *s)
{
    char *name = s + 8;
    char *q = 0;
    int i = s[5] - '0';
    unsigned int n;
    int k;
    char num[5];

    ctx->info->image[i].id = i;
    for (n = 9; n < strlen(s); n++) {
        if (s[n] == '"') {
            q = s + n;
            break;
        }
    }
    __asm__ volatile ("" : : "r" (name));
    if (q == 0)
        return 10;
    StarRec_PAL_strncpy(ctx->info->image[i].name, name, q - name);
    k = 0;
    n += 2;
    StarRec_PAL_memset(num, 0, 5);
    for (; n < strlen(s); n++) {
        if (StarRec_PAL_isdigit(s[n]) == 0)
            break;
        num[k++] = s[n];
    }
    ctx->info->image[i].size = StarRec_PAL_atoi32(num);
    return 8;
}
