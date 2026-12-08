/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
extern char saLock __asm__("d_09cf5e04");
extern const char sourceFile0[] __asm__("s_099cdd18");

struct A0 {
    unsigned char m_0;
    unsigned char m_1;
};

struct A1 {
    unsigned char m_0;
    unsigned char m_1;
    unsigned char m_2;
};

class CSPHTVTunerSA {
public:
    void f0911a144(const A0 &p) __asm__("FUN_0911a144");
    void f0911a7e8(const A1 &p) __asm__("FUN_0911a7e8");
    void op8700200_0(unsigned char) __asm__("FUN_08700200");
};

void CSPHTVTunerSA::f0911a144(const A0 &p)
{
    if (!this)
        hbAssertFailed(724, sourceFile0);
    op8700200_0(p.m_0);
    if (lockStatus(&saLock) == -1) {
        op8700200_0(p.m_1);
        lockStatus(&saLock);
    }
}

void CSPHTVTunerSA::f0911a7e8(const A1 &p)
{
    if (!this)
        hbAssertFailed(1427, sourceFile0);
    op8700200_0(p.m_0);
    if (lockStatus(&saLock) == -1) {
        op8700200_0(p.m_1);
        if (lockStatus(&saLock) == -1) {
            op8700200_0(p.m_2);
            lockStatus(&saLock);
        }
    }
}
