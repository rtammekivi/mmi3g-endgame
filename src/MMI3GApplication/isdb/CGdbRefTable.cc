/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN11CHeapObjectC2EhP22CHeapObjectBasePointer=0x080b6a3c _ZN14CBlockIteratorC1EPKvj=0x080b625e memset=0x0804b7cc _ZN12CGdbRefTableC1EP22CHeapObjectBasePointerccit=0x08cb5a44 _ZTV12CGdbRefTable=0x0982098c */
#include "CGdbRefTable.h"
#include "CBlockIterator.h"
#include "CGnTrace.h"
#include "CHeapSingleFileJob.h"

extern "C" void *memset(void *data, int value, unsigned size);

extern const CGnTraceContext traceInit_nach_laden __asm__("d_09820b04");
extern const char s_mDaten[] __asm__("s_09820a40");
extern const char s_notDataFetched[] __asm__("s_09820a48");
extern const char s_levelOffset0xFFFF[] __asm__("s_09820a6c");
extern const char s_n16bitOverflow[] __asm__("s_09820a5c");

CGdbRefTable::CGdbRefTable(CHeapObjectBasePointer *pointer, char levelAmount, char formatVersion, int isExternal,
                           unsigned short blockNumber)
    : CHeapObject(11, pointer), m_data(0), m_levelAmount(levelAmount), m_formatVersion(formatVersion),
      m_isExternal(isExternal), m_blockNumber(blockNumber)
{
    m_offsets = (unsigned short *)(this + 1);
    memset(m_offsets, 0, levelAmount * sizeof(unsigned short));
    m_data = (unsigned char *)(m_offsets + m_levelAmount);
}

void CGdbRefTable::onLoaded(CHeapJobBase *job)
{
    enum { LongOffsetVersion = 33, ExtraOffsetVersion = 25, MaximumOffset = 0xffff };

    CGnTraceScope trace(&traceInit_nach_laden);
    if (!m_data)
        GN_ASSERT(&traceInit_nach_laden, GnError, 68, s_mDaten, (s_notDataFetched));
    CBlockIterator iterator(m_data, 0);
    if (m_formatVersion > LongOffsetVersion) {
        m_level = iterator.readChar();
        m_levelAmount = iterator.readChar();
    } else {
        m_level = 0;
    }
    for (int level = 0; level < m_levelAmount; level++) {
        if (m_formatVersion > LongOffsetVersion) {
            unsigned short offset = iterator.readUInt16();
            m_offsets[level] = offset;
        } else {
            unsigned levelOffset = iterator.readUInt32() - (unsigned)((CHeapSingleFileJob *)job)->m_offset;
            if (!(levelOffset <= MaximumOffset))
                GN_ASSERT(&traceInit_nach_laden, GnError, 91, s_levelOffset0xFFFF, (s_n16bitOverflow));
            if (levelOffset <= MaximumOffset)
                m_offsets[level] = levelOffset;
            else
                m_offsets[level] = 0;
            iterator.readUInt32();
            iterator.readUInt16();
        }
    }
    m_48 = 0;
    m_49 = 0;
    m_64 = 0;
    m_68 = 0;
    m_52 = 0;
    m_56 = 0;
    m_60 = 0;
    if (m_formatVersion > ExtraOffsetVersion) {
        if (m_formatVersion > LongOffsetVersion)
            iterator.readUInt16();
        else
            iterator.readUInt32();
    }
}
