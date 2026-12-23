/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN14CBlockIteratorC2EPKvj=0x080b625e _ZN14CBlockIteratorC1EPKvj=0x080b625e _ZN17CGdbSectionReaderC1Ev=0x0924f204 */
#include "CGdbSectionReader.h"

extern const CGnTraceContext traceElement __asm__("d_099f43d4");
extern const CGnTraceContext traceNameIds __asm__("d_099f43e0");
extern const CGnTraceContext traceHeadByte __asm__("d_099f43ec");
extern const char s_hasElement[] __asm__("s_099f4334");
extern const char s_illegalElement[] __asm__("s_099f4348");
extern const char s_hasNameIds[] __asm__("s_099f4370");
extern const char s_missingNameIds[] __asm__("s_099f4384");
extern const char s_false[] __asm__("s_099f43a8");
extern const char s_unknownHeadByte[] __asm__("s_099f43b0");

CGdbSectionReader::CGdbSectionReader()
    : CBlockIterator(0, 0), m_start(0), m_count(0), m_remaining(0), m_priority(0), m_nameIndex(0xffff), m_nameKey(0),
      m_nameIdsOffset(0), m_language(0), m_kind(0), m_element(NoElement)
{
}

void CGdbSectionReader::open(const char *data)
{
    m_start = data;
    set(data, 0);
    m_count = readUInt16();
    m_remaining = m_count;
    m_nameIndex = 0xffff;
    m_element = NoElement;
}

void CGdbSectionReader::readHeader(const char *data, unsigned offset, unsigned short &count, unsigned &size)
{
    CBlockIterator iterator(0, 0);
    iterator.set(data + offset, 0);
    size = iterator.readUInt32();
    count = iterator.readUInt16();
}

int CGdbSectionReader::next()
{
    while (m_remaining) {
        unsigned head = readUInt8();
        unsigned size = head & 15;
        switch (head >> 4) {
        case FieldPriority:
            if (size == 2)
                m_priority = readUInt16();
            else
                advance(size);
            break;
        case FieldNameIds:
            if (size == 6) {
                m_nameIdsOffset = m_data - reinterpret_cast<const unsigned char *>(m_start);
                m_nameKey = readUInt32();
                m_nameIndex = readUInt16();
            } else {
                advance(size);
            }
            break;
        case FieldKind:
            if (size == 1)
                m_kind = readUInt8();
            else
                advance(size);
            break;
        case FieldElement:
            if (size == 2)
                m_element = readUInt16();
            else
                advance(size);
            break;
        case FieldLanguage:
            if (size == 1)
                m_language = readUInt8();
            else
                advance(size);
            break;
        case FieldEnd:
            m_remaining--;
            if (m_element != NoElement && m_nameIdsOffset != 0)
                return 1;
            GN_LIGHT_ASSERT(m_element != NoElement, &traceElement, GnError, 103, s_hasElement, (s_illegalElement));
            GN_LIGHT_ASSERT(m_nameIdsOffset != 0, &traceNameIds, GnError, 104, s_hasNameIds, (s_missingNameIds));
            break;
        default:
            if ((head <= 143 || size <= 6) + 0) {
                advance(size);
            } else {
                GN_LIGHT_ASSERT(false, &traceHeadByte, GnError, 127, s_false, (s_unknownHeadByte));
                return 0;
            }
            break;
        }
    }
    return 0;
}
