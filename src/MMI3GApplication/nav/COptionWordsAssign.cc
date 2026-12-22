/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */

struct SOptionWords256 {
    enum { eWords = 8 };

    SOptionWords256 &operator=(const SOptionWords256 &other) __asm__("FUN_0820041c");

    int m_0;
    unsigned m_words[eWords];
};

SOptionWords256 &SOptionWords256::operator=(const SOptionWords256 &other)
{
    if (this != &other) {
        for (unsigned i = 0; i < eWords; i++)
            m_words[i] = other.m_words[i];
    }
    return *this;
}
