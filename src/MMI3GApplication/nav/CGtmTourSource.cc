/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#pragma interface

struct CGtmSpan {
    int m_first;
    int m_last;

    void set(int first, int last)
    {
        m_first = first;
        m_last = last;
    }
};

struct CGtmRange {
    CGtmSpan m_span;
    int m_count;
};

extern const CGtmRange emptyGtmRange __asm__("d_0943586c");

class CGtmTourSource {
public:
    int getIdentifier() __asm__("FUN_0822fc1a");
    int getName(int id, const char **name) __asm__("FUN_08233910");
    CGtmRange getRange(int id) __asm__("FUN_0823395c");

private:
    int m_values[783];
    int m_header[7];
    int m_nameLength;
    int m_header2[4];
    CGtmSpan m_span;
    int m_values2[1];
    char m_name[4];
};

int CGtmTourSource::getName(int id, const char **name)
{
    int length = 0;
    *name = 0;
    if (getIdentifier() == id) {
        if (m_nameLength) {
            *name = m_name;
            length = m_nameLength;
        }
    }
    return length;
}

CGtmRange CGtmTourSource::getRange(int id)
{
    CGtmRange range = emptyGtmRange;
    if (getIdentifier() == id)
        range.m_span.set(m_span.m_first, m_span.m_last);
    return range;
}
