/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN14CBlockIteratorC1EPKvj=0x080b625e */
#include "CBlockIterator.h"
#include "CGnTrace.h"

class CGdbTileContent {
public:
    void attach(const void *data, int version, int size) __asm__("FUN_0924fc94");
    void open() __asm__("FUN_0924fd74");

private:
    enum { MaximumOffset = 0xfffe };

    unsigned short m_stringSize;
    unsigned short m_dataOffset;
    unsigned short m_contentOffset;
    unsigned short m_6;
    unsigned short m_8;
    unsigned short m_10;
    unsigned short m_12;
    unsigned char m_version;
    unsigned char m_15;
    unsigned char m_16;
    unsigned char m_level;
    int m_left;
    int m_bottom;
    int m_right;
    int m_top;
    int m_x;
    int m_y;
};

extern const CGnTraceContext traceAttach __asm__("d_099f46e8");
extern const char s_offsetInRange[] __asm__("s_099f4680");
extern const char s_invalidOffset[] __asm__("s_099f46b8");
extern const char s_dataPointer[] __asm__("s_099f46c8");
extern const char s_invalidDataPointer[] __asm__("s_099f46d0");

inline int toInt(unsigned value)
{
    return value;
}

void CGdbTileContent::attach(const void *data, int version, int size)
{
    CGnTraceScope trace(&traceAttach);
    m_version = version;
    m_12 = size;
    if (data) {
        int offset = static_cast<const char *>(data) - reinterpret_cast<const char *>(this);
        if (!(offset >= toInt(sizeof(*this)) && offset <= MaximumOffset))
            GN_ASSERT(&traceAttach, GnError, 53, s_offsetInRange, (s_invalidOffset));
        m_dataOffset = offset;
    } else {
        m_dataOffset = 0;
        m_contentOffset = 0;
        m_6 = 0;
        m_8 = 0;
        m_10 = 0;
        GN_ASSERT(&traceAttach, GnError, 63, s_dataPointer, (s_invalidDataPointer));
    }
}

void CGdbTileContent::open()
{
    CBlockIterator iterator(reinterpret_cast<const char *>(this) + m_dataOffset, 0);
    if (m_version > 35)
        m_6 = iterator.readUInt16();
    else
        m_6 = 0;
    m_8 = iterator.readUInt16();
    m_10 = iterator.readUInt16();
    if (m_version > 49) {
        m_level = iterator.readUInt8();
        m_x = m_left + static_cast<short>(iterator.readUInt16());
        m_y = m_bottom + static_cast<short>(iterator.readUInt16());
    }
    if ((m_version > 50 || (m_version >= 38 && m_version <= 49)) + 0)
        iterator.advance(m_12);
    m_contentOffset = iterator.m_data - (reinterpret_cast<const unsigned char *>(this) + m_dataOffset);
    m_stringSize = iterator.readUInt16();
}
