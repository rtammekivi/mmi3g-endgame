/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */
/* asmtree-syms: __floatdidf=0x08048fa8 __floatdisf=0x093cab40 */

class CFieldReader {
public:
    static double readSigned(const char *object, int offset) __asm__("FUN_0925582c");
    static float readSignedFloat(const char *object, int offset) __asm__("FUN_08ca637c");
};

double CFieldReader::readSigned(const char *object, int offset)
{
    return *(const long long *)(object + offset);
}

float CFieldReader::readSignedFloat(const char *object, int offset)
{
    return *(const long long *)(object + offset);
}
