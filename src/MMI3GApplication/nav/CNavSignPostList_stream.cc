/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CHBByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN13CHBByteReaderD1Ev=0x08df0cec _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN12CNavSignPostC1Ev=0x08e33d6c _ZN12CNavSignPostC1ERKS_=0x08e33e0c _ZN12CNavSignPostD1Ev=0x08e33e90 _ZTV12CNavSignPost=0x09868f54 _ZN11CNavLinkKeyC1Ev=0x08e37c4c _ZTV11CNavLinkKey=0x0986983c _ZN9CHBStringC1EPKc=0x08078040 _ZNK7CHBListI12CNavSignPostEixEi=0x08e33694 */
#include "navStreamRecords.h"

extern template struct CHBList<CNavSignPost>;

extern const CHBTraceInfo signPostListReadTrace __asm__("d_09d10fac");
extern const char noText[] __asm__("s_09868f6c");
extern const char addElementFailed[] __asm__("s_09868eb8");

bool CNavSignPostList::write(CNavDataBuffer &buffer) const
{
    bool ok = true;
    int size = count();
    if (size < 0)
        size = 0;
    buffer.writeCount(size);
    if (size > 0) {
        for (int i = 0; i < size && ok; i++)
            ok = m_signPosts[i].write(buffer);
    }
    return ok;
}

bool CNavSignPostList::readFromStream(const CMostPayload &payload)
{
    bool ok = true;
    CHBTrace trace(&signPostListReadTrace);
    clear();
    CHBByteReader reader(payload);
    int count = 0;
    reader.readCount(count);
    if (count > 0) {
        CNavSignPost signPost;
        for (int i = 0; i < count && ok; i++) {
            ok = signPost.readFromStream(payload);
            if (ok && !addElement(signPost))
                trace.info(addElementFailed);
        }
    }
    if (reader.isReadErr())
        ok = false;
    return ok;
}

CNavSignPost::CNavSignPost() : m_type(0), m_direction(0), m_text(noText)
{
}

CNavSignPost::CNavSignPost(const CNavSignPost &other) : CNavStreamObject(), m_type(other.m_type), m_direction(other.m_direction)
{
    m_link.assign(other.m_link);
    m_text = other.m_text;
}

bool CNavSignPost::readFromStream(const CMostPayload &payload)
{
    bool ok = true;
    CHBByteReader reader(payload);
    CHBString text;
    unsigned char type = 0;
    unsigned short direction = 0;
    unsigned short country = 0;
    reader.read(type);
    reader.read(direction);
    reader.read(country);
    reader.readText(STREAM_TEXT_MAXIMUM, text);
    if (reader.isReadErr()) {
        ok = false;
    } else {
        m_type = type;
        m_direction = direction;
        m_link.setCountry(country);
        m_text = text;
    }
    return ok;
}

unsigned short CNavLinkKey::kind() const
{
    unsigned kind = 0;
    if (m_link)
        kind = 1;
    kind <<= 1;
    if (m_country)
        kind |= 1;
    kind <<= 8;
    kind |= m_tile & 255;
    kind <<= 3;
    kind |= m_first & 7;
    kind <<= 3;
    kind |= m_second & 7;
    return kind;
}

CNavLinkKey::CNavLinkKey() : m_tile(0), m_link(0), m_country(0), m_first(0), m_second(0)
{
    setCountry(0);
}
