/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x08049910 */
extern "C" void *memcpy(void *to, const void *from, unsigned size);

struct SSignText {
    SSignText &operator=(const SSignText &other)
    {
        memcpy(this, &other, sizeof(*this));
        return *this;
    }

    int m_data[4];
};

class CSignTextTable {
public:
    CSignTextTable &assign(const CSignTextTable &other) __asm__("FUN_0821eaa8");

private:
    enum { eTexts = 20 };

    int m_0;
    SSignText m_texts[eTexts];
};

CSignTextTable &CSignTextTable::assign(const CSignTextTable &other)
{
    if (this != &other) {
        for (unsigned i = 0; i < eTexts; i++)
            m_texts[i] = other.m_texts[i];
    }
    return *this;
}
