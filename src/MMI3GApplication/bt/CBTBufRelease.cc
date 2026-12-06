/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZdaPv=0x0807e79c */

class Buf08834018 {
public:
    void release() __asm__("FUN_08834018");

private:
    char m_0[8];
    char *m_8;
};

void Buf08834018::release()
{
    delete[] m_8;
    m_8 = 0;
}

class Buf0897e38c {
public:
    void release() __asm__("FUN_0897e38c");

private:
    char m_0[8];
    char *m_8;
};

void Buf0897e38c::release()
{
    delete[] m_8;
    m_8 = 0;
}

class Buf08988d90 {
public:
    void release() __asm__("FUN_08988d90");

private:
    char m_0[8];
    char *m_8;
};

void Buf08988d90::release()
{
    delete[] m_8;
    m_8 = 0;
}
