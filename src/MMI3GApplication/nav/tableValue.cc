/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */
/* asmtree-syms: __floatdisf=0x093cab40 */
float tableValueByte(const char *data, int offset, const long long *table) __asm__("FUN_08ca6494");
float tableValueShort(const char *data, int offset, const long long *table) __asm__("FUN_08ca65c8");

float tableValueByte(const char *data, int offset, const long long *table)
{
    return table[*reinterpret_cast<const unsigned char *>(data + offset)];
}

float tableValueShort(const char *data, int offset, const long long *table)
{
    return table[*reinterpret_cast<const unsigned short *>(data + offset)];
}
