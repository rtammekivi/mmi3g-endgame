/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
void hbAssertWarn(int line, const char *file) __asm__("FUN_08084d14");

extern const char file08973b6c[] __asm__("s_096f1ecc");
extern const char file0897646c[] __asm__("s_096f2930");

class SetOnce1 {
public:
    void set(int v) __asm__("FUN_08973b6c");

private:
    int m_0;
    int m_4;
};

class SetOnce2 {
public:
    void set(int v) __asm__("FUN_0897646c");

private:
    int m_0;
    int m_4;
};

void SetOnce1::set(int v)
{
    if (m_4 && v != m_4)
        hbAssertWarn(191, file08973b6c);
    else
        m_4 = v;
}

void SetOnce2::set(int v)
{
    if (m_4 && v != m_4)
        hbAssertWarn(255, file0897646c);
    else
        m_4 = v;
}
