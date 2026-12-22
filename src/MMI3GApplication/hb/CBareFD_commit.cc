/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new */
/* asmtree-syms: _Znwj=0x0807e738 _ZN10CBareLinesC1Ev=0x08e6f534 _ZN10CBareBlockC1EiP10CBareLines=0x08e6f284 _ZN10CBareBlockD1Ev=0x08e6f24e */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void *operator new(unsigned size);

extern const char s_0986e538[];
extern int bareDefaultMode __asm__("d_09d115a0");

class CBareLine;

class CBareLines {
public:
    CBareLines();
    int count() const { return m_count; }
    const CBareLine &at(int index) const __asm__("FUN_08e5e830");
    void append(const CBareLine &line) __asm__("FUN_08e70508");
    void remove(int first, int last) __asm__("FUN_08e6f8e4");

private:
    int m_count;
    int m_4[4];
};

class CBareBlock {
public:
    CBareBlock(int error, CBareLines *lines);
    ~CBareBlock();

private:
    int m_error;
    CBareLines *m_lines;
};

class CBareBlockList {
public:
    void append(const CBareBlock &block) __asm__("FUN_08e70294");

private:
    int m_0[5];
};

int bareTimeout(int handle) __asm__("FUN_08e5b098");

class CBareTransaction {
public:
    void commit(int remaining) __asm__("FUN_08e70b5c");

private:
    void restart(int timeout, int mode) __asm__("FUN_08e70524");

    int m_handle;
    CBareLines *m_lines;
    CBareBlockList m_blocks;
    int m_blockCount;
};

void CBareTransaction::commit(int remaining)
{
    if (!m_handle)
        hbAssertFailed(111, s_0986e538);
    if (remaining == -1 || remaining >= m_lines->count()) {
        {
            CBareBlock block(-1, m_lines);
            m_blocks.append(block);
        }
        int timeout = bareTimeout(m_handle);
        m_lines = new CBareLines;
        restart(timeout, bareDefaultMode);
    } else {
        CBareLines *lines = new CBareLines;
        for (int i = m_lines->count() - remaining; i < m_lines->count(); i++)
            lines->append(m_lines->at(i));
        {
            CBareBlock block(0, lines);
            m_blocks.append(block);
        }
        m_lines->remove(m_lines->count() - remaining, m_lines->count() - 1);
    }
    m_blockCount++;
}
