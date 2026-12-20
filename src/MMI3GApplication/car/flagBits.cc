/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
struct SFlags38 {
    char pad[38];
    unsigned char flags[7];
};

struct SFlags44 {
    char pad[44];
    unsigned char flags[7];
};

struct SFlags68 {
    char pad[68];
    unsigned char flags[7];
};

void setFlag38(SFlags38 *self, unsigned int bit) __asm__("FUN_08849808");
void setFlag44(SFlags44 *self, unsigned int bit) __asm__("FUN_08861ce4");
void setFlag68(SFlags68 *self, unsigned int bit) __asm__("FUN_08854cf0");

void setFlag38(SFlags38 *self, unsigned int bit)
{
    unsigned int i = bit >> 3;
    if (i > 6)
        return;
    unsigned char m = 1 << (bit & 7);
    self->flags[i] |= m;
}

void setFlag68(SFlags68 *self, unsigned int bit)
{
    unsigned int i = bit >> 3;
    if (i > 6)
        return;
    unsigned char m = 1 << (bit & 7);
    self->flags[i] |= m;
}

void setFlag44(SFlags44 *self, unsigned int bit)
{
    unsigned int i = bit >> 3;
    if (i > 6)
        return;
    unsigned char m = 1 << (bit & 7);
    self->flags[i] |= m;
}
