/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gb_bits {
    unsigned char *data;
    unsigned int size;
    unsigned int pos;
};

struct gb_b0 {
    void *vt;
    gb_bits bits;
};

struct gb_bsp : gb_b0 {
    void ScalingList(unsigned char *list, int size, int *use_default) __asm__("FUN_081dc8a0");
};

int gb_se(gb_bits *b) __asm__("FUN_081db0e0");

void gb_bsp::ScalingList(unsigned char *list, int size, int *use_default)
{
    int last = 8;
    int next = 8;
    for (int j = 0; j < size; j++) {
        if (next != 0) {
            int delta = gb_se(&bits);
            next = (last + delta + 256) % 256;
            *use_default = (j == 0 && next == 0);
        }
        list[j] = next == 0 ? last : next;
        last = list[j];
    }
}
