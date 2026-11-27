/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct fy_bits;

int fy_se(fy_bits *b) __asm__("FUN_081db0e0");

struct fy_parser;

static inline fy_bits *fy_bs(fy_parser *p)
{
    return (fy_bits *)((char *)p + 0x7e0c);
}

int fy_scaling_list(fy_parser *p, unsigned char *list, int n, int *use_default) __asm__("FUN_081cf3e0");

int fy_scaling_list(fy_parser *p, unsigned char *list, int n, int *use_default)
{
    int last = 8;
    int next = 8;

    for (int i = 0; i < n; i++) {
        if (next != 0) {
            next = (last + fy_se(fy_bs(p)) + 256) % 256;
            *use_default = (i == 0 && next == 0);
        }
        list[i] = next == 0 ? last : next;
        last = list[i];
    }
}
