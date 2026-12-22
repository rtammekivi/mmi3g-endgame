/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memcmp=0x0804b44c */
extern "C" int memcmp(const void *left, const void *right, unsigned size);

bool equalBytes(const void *left, const void *right, int size) __asm__("FUN_088cb460");

bool equalBytes(const void *left, const void *right, int size)
{
    bool equal = left == right;
    if (!equal) {
        bool valid = left != 0 && right != 0 && size >= 0;
        if (valid) {
        equal = true;
        if (size > 0)
            equal = memcmp(left, right, size) == 0;
        }
    }
    return equal;
}
