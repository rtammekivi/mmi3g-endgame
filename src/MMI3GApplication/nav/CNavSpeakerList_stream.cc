/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CHBByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN13CHBByteReaderD1Ev=0x08df0cec _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN11CNavSpeakerC1EihhtRK9CHBString=0x08e33208 _ZN11CNavSpeakerC1ERKS_=0x08e3331c _ZN11CNavSpeakerD1Ev=0x08e33248 _ZTV11CNavSpeaker=0x09868de4 _ZN16CNavLanguageCodeC1Ev=0x08e3bfb4 _ZN16CNavLanguageCodeC1Ehht=0x08e3bfe0 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN7CHBListI11CNavSpeakerEaSERKS1_=0x08e32918 _ZNK7CHBListI11CNavSpeakerEixEi=0x08e32c34 */
#include "navStreamRecords.h"

extern template struct CHBList<CNavSpeaker>;

extern const CHBTraceInfo speakerListReadTrace __asm__("d_09d10f88");
extern const CHBTraceInfo speakerWriteTrace __asm__("d_09d10fa0");
extern const char appendFailed[] __asm__("s_09868d18");
extern const char readFailed[] __asm__("s_09868d48");
extern const char writeFailed[] __asm__("s_09868e04");

CNavSpeakerList &CNavSpeakerList::operator=(const CNavSpeakerList &other)
{
    if (this != &other) {
        m_default = other.m_default;
        m_language.assign(other.m_language);
        m_speakers = other.m_speakers;
    }
    return *this;
}

bool CNavSpeakerList::write(CNavDataBuffer &buffer) const
{
    int size = count();
    if (size < 0)
        size = 0;
    buffer.reset(0);
    buffer.writeCount(size);
    if (size > 0) {
        CHBString name;
        unsigned char gender = 0;
        unsigned char first = 0;
        unsigned char second = 0;
        unsigned short country = 0;
        for (int i = 0; i < size; i++) {
            CNavSpeaker speaker(m_speakers[i]);
            gender = speaker.gender();
            speaker.language(first, second, country);
            name = speaker.name();
            buffer.writeByte(gender);
            buffer.writeByte(first);
            buffer.writeByte(second);
            buffer.writeShort(country);
            buffer.writeText(name);
        }
    }
    return true;
}

const CNavSpeaker &CNavSpeakerList::at(int index) const
{
    const CNavSpeaker *speaker;
    if (index >= m_speakers.count() || index < 0)
        speaker = &m_default;
    else
        speaker = &m_speakers[index];
    return *speaker;
}

bool CNavSpeakerList::readFromStream(const CMostPayload &payload)
{
    CHBTrace trace(&speakerListReadTrace);
    bool ok = true;
    clear();
    int count = 0;
    CHBByteReader reader(payload);
    reader.readCount(count);
    if (count > 2048) {
        count = 0;
        ok = false;
    }
    if (count > 0) {
        CHBString name;
        unsigned char gender = 0;
        unsigned char first = 0;
        unsigned char second = 0;
        unsigned short country = 0;
        for (int i = 0; i < count && ok; i++) {
            reader.read(gender);
            reader.read(first);
            reader.read(second);
            reader.read(country);
            reader.readText(STREAM_TEXT_MAXIMUM, name);
            if (!reader.isReadErr()) {
                CNavSpeaker speaker(gender, first, second, country, name);
                if (!append(speaker))
                    trace.info(appendFailed);
            } else {
                trace.info(readFailed);
                ok = false;
            }
        }
    }
    return ok;
}

CNavSpeaker::CNavSpeaker(int gender, unsigned char first, unsigned char second, unsigned short country, const CHBString &name) : m_gender(gender), m_language(first, second, country), m_name(name)
{
}

CNavSpeaker &CNavSpeaker::operator=(const CNavSpeaker &other)
{
    if (this != &other) {
        m_gender = other.m_gender;
        m_language.assign(other.m_language);
        m_name = other.m_name;
    }
    return *this;
}

CNavSpeaker::CNavSpeaker(const CNavSpeaker &other) : CNavStreamObject(), m_gender(other.m_gender)
{
    unsigned char first = 0;
    unsigned char second = 0;
    unsigned short country = 0;
    other.language(first, second, country);
    m_language.set(first, second, country);
    m_name = other.m_name;
}

bool CNavSpeaker::readFromStream(const CMostPayload &payload)
{
    CHBByteReader reader(payload);
    unsigned char gender = 0;
    reader.read(gender);
    m_gender = gender;
    bool ok = m_language.readFromStream(payload);
    reader.readText(STREAM_TEXT_MAXIMUM, m_name);
    if (reader.isReadErr())
        ok = false;
    return ok;
}

bool CNavSpeaker::write(CNavDataBuffer &buffer) const
{
    CHBTrace trace(&speakerWriteTrace);
    buffer.writeByte(m_gender);
    bool ok = m_language.write(buffer);
    buffer.writeText(m_name);
    if (!ok)
        trace.info(writeFailed);
    return ok;
}
