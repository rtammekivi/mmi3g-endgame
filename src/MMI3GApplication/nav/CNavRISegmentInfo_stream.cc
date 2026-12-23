/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CHBByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN13CHBByteReaderD1Ev=0x08df0cec _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CNavContainerC1Ev=0x08e3ecec _ZN23CNavLocationDescriptionC1Ev=0x08e3a9fc _Znwj=0x0807e738 */
#include "CNavRISegmentInfoList.h"

extern const CHBTraceInfo readTrace __asm__("d_09d11058");
extern const CHBTraceInfo writeTrace __asm__("d_09d1104c");
extern const char vectorDiffText[] __asm__("s_0986957c");
extern const char unknownReadText[] __asm__("s_098695c0");
extern const char readErrorText[] __asm__("s_09869604");
extern const char fatalErrorText[] __asm__("s_09869634");
extern const char sourceFile[] __asm__("s_09869664");
extern const char unknownWriteText[] __asm__("s_0986967c");

void *operator new(unsigned size) throw();
void reportFatal(int line, const char *file) __asm__("FUN_08084cfc");

inline void CNavRISegmentInfo::createContainer()
{
    if (!m_container)
        m_container = new CNavContainer;
}

inline void CNavRISegmentInfo::createLocation()
{
    if (!m_location)
        m_location = new CNavLocationDescription;
}

int CNavRISegmentInfo::readFromStream(const CMostPayload &payload)
{
    int ok = 1;
    CHBTrace trace(&readTrace);
    clear();
    CHBByteReader reader(payload);
    unsigned char id = 0;
    reader.read(id);
    m_type = id;
    switch (m_type) {
    case 0:
    case 10:
    case 147:
        break;
    case 1:
    case 2:
        reader.readCount(m_value);
        break;
    case 3:
    case 4:
    case 5:
    case 11:
    case 17:
    case 46:
    case 149:
        reader.readText(STREAM_TEXT_MAXIMUM, m_text);
        break;
    case 6:
    case 43:
    case 44:
        createLocation();
        ok = 0;
        if (m_location)
            ok = m_location->readFromStream(payload);
        break;
    case 7:
        reader.readCount(m_value);
        reader.readCount(m_second);
        break;
    case 8:
    case 35:
        createContainer();
        ok = 0;
        if (m_container)
            ok = m_container->readFromStream(payload);
        break;
    case 36:
        ok = readLinkNumbers(payload);
        break;
    case 9:
    case 14:
    case 128: {
        unsigned short value = 0;
        reader.read(value);
        m_value = value;
        break;
    }
    case 12:
    case 13:
    case 18:
    case 27:
    case 28:
    case 29:
    case 33:
    case 41:
    case 45:
    case 140: {
        unsigned char value = 0;
        reader.read(value);
        m_value = value;
        break;
    }
    case 15:
    case 16:
    case 23:
    case 24:
    case 26:
    case 30:
    case 31:
    case 32:
    case 37:
    case 38:
    case 144:
        reader.readCount(m_value);
        break;
    case 19:
        ok = readColors(payload);
        break;
    case 22:
    case 42:
        ok = readNumberPair(payload);
        break;
    case 25:
    case 130:
    case 131:
    case 132:
    case 133:
    case 134:
    case 145:
    case 146:
    case 148:
    case 150:
    case 151:
    case 152:
    case 153: {
        int value;
        reader.readInt(value);
        m_value = value;
        break;
    }
    case 20:
    case 21:
    case 34:
    case 135:
    case 136:
    case 137:
    case 138:
    case 139:
    case 141:
    case 142:
        reader.readCount(m_value);
        reader.readCount(m_second);
        break;
    case 39:
    case 40:
    case 129:
        ok = readRoadSegment(payload);
        break;
    case 143:
        trace.warning(vectorDiffText);
        ok = 0;
        break;
    default:
        trace.info(unknownReadText, m_type);
        ok = 0;
        break;
    }
    if (reader.isReadErr()) {
        trace.info(readErrorText);
        ok = 0;
    }
    if (!ok) {
        trace.info(fatalErrorText);
        reportFatal(517, sourceFile);
        clear();
    }
    return ok;
}

int CNavRISegmentInfo::write2Stream(CNavDataBuffer &buffer) const
{
    int ok = 1;
    CHBTrace trace(&writeTrace);
    unsigned char id = m_type;
    switch (m_type) {
    case 0:
    case 10:
    case 147:
        buffer.writeByte(id);
        break;
    case 1:
    case 2:
        buffer.writeByte(id);
        buffer.writeCount(m_value);
        break;
    case 15:
    case 16:
    case 23:
    case 24:
    case 26:
    case 30:
    case 31:
    case 32:
    case 37:
    case 38:
    case 144:
        buffer.writeByte(id);
        buffer.writeCount(m_value);
        break;
    case 3:
    case 4:
    case 5:
    case 11:
    case 17:
    case 46:
    case 149:
        buffer.writeByte(id);
        buffer.writeText(m_text);
        break;
    case 6:
    case 43:
    case 44:
        buffer.writeByte(id);
        if (m_location)
            ok = m_location->write(buffer);
        else
            buffer.writeCount(0);
        break;
    case 7:
        buffer.writeByte(id);
        buffer.writeCount(m_value);
        buffer.writeCount(m_second);
        break;
    case 8:
    case 35:
        buffer.writeByte(id);
        if (m_container)
            ok = m_container->write(buffer);
        else
            buffer.writeShort(0);
        break;
    case 36:
        buffer.writeByte(id);
        ok = writeLinkNumbers(buffer);
        break;
    case 9:
    case 14:
    case 128:
        buffer.writeByte(id);
        buffer.writeShort(m_value);
        break;
    case 12:
    case 13:
    case 18:
    case 27:
    case 28:
    case 29:
    case 33:
    case 41:
    case 45:
    case 140:
        buffer.writeByte(id);
        buffer.writeByte(m_value);
        break;
    case 19:
        buffer.writeByte(id);
        ok = writeColors(buffer);
        break;
    case 22:
    case 42:
        buffer.writeByte(id);
        ok = writeNumberPair(buffer);
        break;
    case 25:
    case 130:
    case 131:
    case 132:
    case 133:
    case 134:
    case 145:
    case 146:
    case 148:
    case 150:
    case 151:
    case 152:
    case 153:
        buffer.writeByte(id);
        buffer.writeInt(m_value);
        break;
    case 20:
    case 21:
    case 34:
    case 135:
    case 136:
    case 137:
    case 138:
    case 139:
    case 141:
    case 142:
        buffer.writeByte(id);
        buffer.writeCount(m_value);
        buffer.writeCount(m_second);
        break;
    case 39:
    case 40:
    case 129:
        buffer.writeByte(id);
        ok = writeRoadSegment(buffer);
        break;
    default:
        trace.info(unknownWriteText, m_type);
        ok = 0;
        break;
    }
    return ok;
}
