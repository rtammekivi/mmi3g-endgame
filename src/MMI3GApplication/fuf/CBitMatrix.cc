/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _Znaj=0x0807e760 memset=0x0804b7cc _ZN10CBitMatrixC1Ei=0x08e76418 _ZN8CArcListC1Ev=0x08e727a8 _ZN8CArcListC1ERKS_=0x08e7281c _ZN11CArcMatcherC1EiiPK8CArcList=0x08e76a1c _Znwj=0x0807e738 */
void *operator new(unsigned size) throw();
void *operator new[](unsigned size) throw();
extern "C" void *memset(void *data, int value, unsigned size);

class CBitMatrix {
public:
    CBitMatrix(int size);
    void set(int column, int row) __asm__("FUN_08e764c0");
    void clear(int column, int row) __asm__("FUN_08e764f4");
    int isSet(int column, int row) const __asm__("FUN_08e76490");
    void transpose(int amount) __asm__("FUN_08e7652c");

private:
    unsigned *m_bits;
    int m_size;
    int m_wordsPerRow;
};

class CArcList {
public:
    CArcList();
    CArcList(const CArcList &other);

private:
    int m_0[4];
};

class CArcMatcher {
public:
    CArcMatcher(int first, int last, const CArcList *arcs);

private:
    int m_first;
    int m_last;
    CArcList *m_arcs;
    int m_12;
};

CBitMatrix::CBitMatrix(int size) : m_bits(0), m_size(size)
{
    m_wordsPerRow = (size >> 5) + (size != (size >> 5) * 32);
    m_bits = new unsigned[size * m_wordsPerRow];
    memset(m_bits, 0, m_size * m_wordsPerRow * 4);
}

void CBitMatrix::set(int column, int row)
{
    m_bits[row * m_wordsPerRow + (column >> 5)] |= 1 << (column - (column >> 5) * 32);
}

void CBitMatrix::clear(int column, int row)
{
    m_bits[row * m_wordsPerRow + (column >> 5)] &= ~(1 << (column - (column >> 5) * 32));
}

void CBitMatrix::transpose(int amount)
{
    int size = m_size;
    int isOutside = amount > size;
    isOutside |= amount < 0;
    if (isOutside)
        amount = size;
    for (int i = 0; i < amount; i++) {
        for (int j = i + 1; j < amount; j++) {
            int first = isSet(i, j);
            int second = isSet(j, i);
            if (first)
                set(j, i);
            else
                clear(j, i);
            if (second)
                set(i, j);
            else
                clear(i, j);
        }
    }
}

CArcMatcher::CArcMatcher(int first, int last, const CArcList *arcs) : m_first(first), m_last(last)
{
    if (arcs)
        m_arcs = new CArcList(*arcs);
    else
        m_arcs = new CArcList;
    m_12 = 0;
}
