/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN14CBlockIteratorC2EPKvj=0x080b625e _ZN14CBlockIteratorC1EPKvj=0x080b625e _ZN17CGdbSectionReaderC1Ev=0x0924f204 */
#include "CGdbSectionReader.h"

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
