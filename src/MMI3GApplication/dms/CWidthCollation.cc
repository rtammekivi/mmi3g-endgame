/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
typedef unsigned short wide;

int decodeText(wide *to, int capacity, int *length, const char *from, int fromLength, int *error) __asm__("FUN_08049ad0");

class CWideBuffer {
public:
    void resize(int count, const wide &value) __asm__("FUN_0806b6c8");
    wide &operator[](int index) __asm__("FUN_0806b67c");

    wide *data() { return &(*this)[0]; }

private:
    int m_0[4];
};

class CWidthCollation {
public:
    int compare(const char *a, int aLength, const char *b, int bLength) __asm__("FUN_085c9cac");
    int compareIgnoringWidth(const wide *a, unsigned aLength, const wide *b, unsigned bLength) __asm__("FUN_085c9c10");

private:
    int m_0[7];
    CWideBuffer m_a;
    CWideBuffer m_b;
};

extern const wide emptyWide __asm__("d_0958a854");

int CWidthCollation::compare(const char *a, int aLength, const char *b, int bLength)
{
    m_a.resize(aLength + 1, emptyWide);
    m_b.resize(bLength + 1, emptyWide);
    int aError = 0;
    int aCount;
    int bError = 0;
    int bCount;
    decodeText(m_a.data(), aLength + 1, &aCount, a, aLength, &aError);
    decodeText(m_b.data(), bLength + 1, &bCount, b, bLength, &bError);
    if (aError != 0) {
        if (bError != 0)
            return 0;
        else
            return -1;
    }
    if (bError != 0)
        return 1;
    return compareIgnoringWidth(m_a.data(), aCount, m_b.data(), bCount);
}
