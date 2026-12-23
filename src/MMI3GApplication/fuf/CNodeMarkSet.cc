/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: memset=0x0804b7cc _ZN12SFufSettingsC1Ev=0x08e7249c _ZN9SNodeMarkC1Ev=0x08e6dd28 */
void operator delete[](void *p) __asm__("FUN_0807e79c");
void *operator new[](unsigned size) __asm__("FUN_0807e760");
extern "C" void *memset(void *p, int value, unsigned size);

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char sourceFileEnvironment[] __asm__("s_0986e7e4");
extern const unsigned short invalidNodeMark __asm__("d_0986e7e0");

class CNodeMarkSet {
public:
    void reset(int size) __asm__("FUN_08e72258");
    void allocate() __asm__("FUN_08e726b0");
    void release() __asm__("FUN_08e72650");
    void set(unsigned short mark) __asm__("FUN_08e7222c");
    void clear(unsigned short mark) __asm__("FUN_08e722f4");
    unsigned test(unsigned short mark) const __asm__("FUN_08e72322");
    unsigned isUsed(unsigned short mark) const __asm__("FUN_08e7234c");

private:
    unsigned short m_next;
    int m_current;
    int m_size;
    unsigned *m_bits;
};

struct SFufSettings {
    SFufSettings();

    int m_nodeLimit;
    int m_depthLimit;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    unsigned short m_24;
    int m_28[8];
    int m_60;
    int m_64;
    int m_68;
    int m_72;
    int m_76;
};

class CMarkedEnvironment {
public:
    static CMarkedEnvironment *instance() __asm__("FUN_08e72610");

    int m_0[6];
    unsigned short m_mark;
    CNodeMarkSet m_marks;
};

struct SNodeMark {
    SNodeMark();

    unsigned short m_mark;
    int m_isInvalid;
};

void CNodeMarkSet::set(unsigned short mark)
{
    unsigned short word = mark >> 5;
    m_bits[word] |= 1 << (mark - word * 32);
}

void CNodeMarkSet::clear(unsigned short mark)
{
    unsigned short word = mark >> 5;
    m_bits[word] &= ~(1 << (mark - word * 32));
}

unsigned CNodeMarkSet::test(unsigned short mark) const
{
    unsigned short word = mark >> 5;
    return m_bits[word] & (1 << (mark - word * 32));
}

unsigned CNodeMarkSet::isUsed(unsigned short mark) const
{
    unsigned short word = mark >> 5;
    if (word >= m_size)
        hbAssertFailed(122, sourceFileEnvironment);
    return test(mark);
}

SFufSettings::SFufSettings()
{
    m_nodeLimit = 500;
    m_depthLimit = 100;
    m_8 = 4;
    m_12 = 2;
    m_16 = 1;
    m_20 = 0;
    m_24 = 1;
    m_60 = 0;
    m_64 = 0;
    m_68 = 2500;
    m_72 = 0;
    m_76 = 0;
}

void CNodeMarkSet::release()
{
    clear(m_current);
    while (--m_current != 0 && !test(m_current))
        ;
    if (m_current == 0)
        hbAssertFailed(114, sourceFileEnvironment);
    CMarkedEnvironment::instance()->m_mark = m_current;
}

void CNodeMarkSet::allocate()
{
    CMarkedEnvironment::instance()->m_mark = m_current = ++m_next;
    if ((m_current >> 5) >= m_size)
        hbAssertFailed(100, sourceFileEnvironment);
    set(m_current);
}

SNodeMark::SNodeMark()
{
    m_mark = CMarkedEnvironment::instance()->m_mark;
    m_isInvalid = invalidNodeMark == m_mark;
}

void CNodeMarkSet::reset(int size)
{
    if (size) {
        delete[] m_bits;
        size++;
        unsigned short word = (unsigned short)size >> 5;
        m_size = (word * 32 + 32) >> 5;
        m_bits = new unsigned[m_size];
    }
    m_current = 1;
    m_next = 1;
    memset(m_bits, 0, m_size * sizeof(unsigned));
    set(m_current);
}
