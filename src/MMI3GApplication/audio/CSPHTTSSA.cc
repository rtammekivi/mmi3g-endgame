/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
extern char saLock __asm__("d_09cf5e04");
extern const char sourceFile0[] __asm__("s_099cc09c");

struct A0 {
    unsigned char m_0;
    char m_pad1[3];
    int m_4;
};

class CSPHTTSSA {
public:
    void f091153fc(const A0 &p) __asm__("FUN_091153fc");
    void op8700200_0(unsigned char) __asm__("FUN_08700200");
    void op870018c_1(int) __asm__("FUN_0870018c");
};

void CSPHTTSSA::f091153fc(const A0 &p)
{
    if (!this)
        hbAssertFailed(543, sourceFile0);
    op8700200_0(p.m_0);
    if (lockStatus(&saLock) == -1) {
        op870018c_1(p.m_4);
        lockStatus(&saLock);
    }
}
