/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CGGRStyleStoreD1Ev=0x092f1468 _Z18pthread_mutex_lockPi=0x0804c770 _Z20pthread_mutex_unlockPi=0x0804bd28 _Znwj=0x0807e738 _ZdlPv=0x0807e414 memcpy=0x08049910 _ZN14CGGRStyleMutexD1Ev=0x080847ec _ZN13CGGRLineStyleD1Ev=0x092d23f4 _ZN16CGGRMapFillStyleD1Ev=0x09320f9e _ZN14CGMapLineFlagsD1Ev=0x0926a286 _ZN14CGMapLineRangeD1Ev=0x0926a294 _ZN18SGGRLineStyleEntryC1Ev=0x092f0e64 _ZN18SGGRLineStyleEntryD1Ev=0x092f0d82 _ZN18SGGRFillStyleEntryC1Ev=0x092f0e78 _ZN18SGGRFillStyleEntryC1ERKP16CGGRMapFillStyleRKP14SGMapFillStyle=0x092f0d90 _ZN18SGGRFillStyleEntryD1Ev=0x092f0da6 _ZN7CHBListI18SGGRLineStyleEntryED1Ev=0x092f0db4 _ZN7CHBListI18SGGRLineStyleEntryEixEi=0x092f0e8c _ZN7CHBListI18SGGRLineStyleEntryE6resizeEiRKS0_=0x092f107c _ZN7CHBListI18SGGRFillStyleEntryED1Ev=0x092f0e0c _ZN7CHBListI18SGGRFillStyleEntryEixEi=0x092f0ec4 _ZN7CHBListI18SGGRFillStyleEntryE6resizeEiRKS0_=0x092f1248 _ZN7CHBListI18SGGRFillStyleEntryE6insertEiiPKS0_=0x092f1594 */
#include "CGGRStyleStore.h"

CGGRStyleStore::~CGGRStyleStore()
{
    CGGRLock lock(m_mutex);
    clear();
}

void CGGRStyleStore::restore()
{
    CGGRLock lock(m_mutex);
    for (int i = 0; i < m_lines.count(); i++) {
        SGGRLineStyleEntry &entry = m_lines[i];
        if (entry.m_original && entry.m_style)
            setLineStyles(entry.m_style, *entry.m_original);
        else
            delete entry.m_style;
    }
    for (int i = 0; i < m_fills.count(); i++) {
        SGGRFillStyleEntry &entry = m_fills[i];
        if (entry.m_original && entry.m_style)
            entry.m_style->set(*entry.m_original);
        else
            delete entry.m_style;
    }
    clear();
}

void CGGRStyleStore::add(CGGRMapFillStyle *style)
{
    CGGRLock lock(m_mutex);
    append(m_fills, SGGRFillStyleEntry(style, 0));
}

void CGGRStyleStore::add(CGGRMapFillStyle *style, const SGMapFillStyle &original)
{
    CGGRLock lock(m_mutex);
    append(m_fills, SGGRFillStyleEntry(style, 0));
    m_fills[m_fills.count() - 1].m_original = new SGMapFillStyle(original);
}
