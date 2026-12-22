/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CHBByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN13CHBByteReaderD1Ev=0x08df0cec _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN12CNavLanguageC1Ev=0x08e3c238 _ZN12CNavLanguageD1Ev=0x08e3c2ac _ZN16CNavLanguageCodeC1Ev=0x08e3bfb4 _ZN16CNavLanguageCodeC1Ehht=0x08e3bfe0 _ZTV16CNavLanguageCode=0x09869f30 _ZNK7CHBListI12CNavLanguageEixEi=0x08e3b924 */
#include "navStreamRecords.h"

extern template struct CHBList<CNavLanguage>;

extern const CHBTraceInfo languageListReadTrace __asm__("d_09d110d4");
extern const char addElementFailed[] __asm__("s_09869ebc");

bool CNavLanguageList::write(CNavDataBuffer &buffer) const
{
    bool ok = true;
    int size = count();
    if (size < 0)
        size = 0;
    buffer.writeCount(size);
    if (size > 0) {
        for (int i = 0; i < size && ok; i++)
            ok = m_languages[i].write(buffer);
    }
    return ok;
}

const CNavLanguage &CNavLanguageList::at(int index) const
{
    if (index >= m_languages.count() || index < 0)
        return m_default;
    return m_languages[index];
}

bool CNavLanguageList::readFromStream(const CMostPayload &payload)
{
    CHBTrace trace(&languageListReadTrace);
    int count = 0;
    CHBByteReader reader(payload);
    reader.readCount(count);
    clear();
    if (count > 0) {
        CNavLanguage language;
        bool ok = true;
        int size = count;
        for (int i = 0; i < size && ok; i++) {
            ok = language.readFromStream(payload);
            if (ok && !append(language))
                trace.info(addElementFailed);
        }
    }
    return true;
}

CNavLanguageCode::CNavLanguageCode() : m_first('d'), m_second('e'), m_country(0)
{
}

CNavLanguageCode::CNavLanguageCode(unsigned char first, unsigned char second, unsigned short country) : m_first(first), m_second(second), m_country(country)
{
}

bool CNavLanguageCode::write(CNavDataBuffer &buffer) const
{
    CHBString text;
    unsigned char first = 0;
    unsigned char second = 0;
    unsigned short country = 0;
    get(first, second, country);
    buffer.writeByte(first);
    buffer.writeByte(second);
    buffer.writeShort(country);
    return true;
}

bool CNavLanguage::readFromStream(const CMostPayload &payload)
{
    CHBByteReader reader(payload);
    CHBString name;
    unsigned char first = 0;
    unsigned char second = 0;
    unsigned short country = 0;
    reader.read(first);
    reader.read(second);
    reader.read(country);
    reader.readText(STREAM_TEXT_MAXIMUM, name);
    bool ok = !reader.isReadErr();
    set(first, second, country, name);
    return ok;
}

bool CNavLanguage::write(CNavDataBuffer &buffer) const
{
    CHBString name;
    unsigned char first = 0;
    unsigned char second = 0;
    unsigned short country = 0;
    get(first, second, country, name);
    buffer.writeByte(first);
    buffer.writeByte(second);
    buffer.writeShort(country);
    buffer.writeText(name);
    return true;
}
