/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-implicit-templates -DCHBSTRING_INLINE_COMPARE_ASSIGN -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN18CGGMemConsumerListC1Ev=0x080642b0 _ZN18CGGMemConsumerListD1Ev=0x0804d4b0 pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 strcmp=0x0804bcd4 _ZN16SGGMemSurfaceKeyC1E9CHBStringPv=0x08cf6460 _ZN15SGGMemBufferKeyC1E9CHBStringPvi=0x08cf63e8 _ZN16SGGMemTextureKeyC1E9CHBStringPvii=0x08cf635c _ZN11CGGMemEntryI16SGGMemSurfaceKeyEC1ERKS0_RKi=0x08cf68bc _ZN11CGGMemEntryI16SGGMemSurfaceKeyED1Ev=0x08cf66a4 _ZN11CGGMemEntryI15SGGMemBufferKeyEC1ERKS0_RKi=0x08cf6b14 _ZN11CGGMemEntryI15SGGMemBufferKeyED1Ev=0x08cf66bc _ZN11CGGMemEntryI16SGGMemTextureKeyEC1ERKS0_RKi=0x08cf6c94 _ZN11CGGMemEntryI16SGGMemTextureKeyED1Ev=0x08cf66d4 _ZN9CGGMemMapI16SGGMemSurfaceKeyEixEi=0x08cf68ec _ZN9CGGMemMapI15SGGMemBufferKeyEixEi=0x08cf6b48 _ZN9CGGMemMapI16SGGMemTextureKeyEixEi=0x08cf6d04 _ZNK9CGGMemMapI16SGGMemSurfaceKeyE9findEntryERK11CGGMemEntryIS0_E=0x08cf7704 _ZNK9CGGMemMapI15SGGMemBufferKeyE9findEntryERK11CGGMemEntryIS0_E=0x08cf777c _ZNK9CGGMemMapI16SGGMemTextureKeyE9findEntryERK11CGGMemEntryIS0_E=0x08cf77f4 _ZN9CGGMemMapI16SGGMemSurfaceKeyE6insertERK11CGGMemEntryIS0_E=0x08cf7dc0 _ZN9CGGMemMapI15SGGMemBufferKeyE6insertERK11CGGMemEntryIS0_E=0x08cf856c _ZN9CGGMemMapI16SGGMemTextureKeyE6insertERK11CGGMemEntryIS0_E=0x08cf8b4c _ZN9CGGMemMapI16SGGMemSurfaceKeyE13removeEntriesEii=0x08cf7938 _ZN9CGGMemMapI15SGGMemBufferKeyE13removeEntriesEii=0x08cf822c _ZN9CGGMemMapI16SGGMemTextureKeyE13removeEntriesEii=0x08cf8804 _ZN9CGGMemMapI16SGGMemSurfaceKeyE6removeERKS0_=0x08cf79b0 _ZN9CGGMemMapI15SGGMemBufferKeyE6removeERKS0_=0x08cf82a4 _ZN9CGGMemMapI16SGGMemTextureKeyE6removeERKS0_=0x08cf887c */
#include "CGGMemTracker.h"

bool operator>(const SGGMemTextureKey &a, const SGGMemTextureKey &b) __asm__("FUN_08cf63b8");
bool operator>(const SGGMemBufferKey &a, const SGGMemBufferKey &b) __asm__("FUN_08cf643c");
int findMemBuffer(const CGGMemEntry<SGGMemBufferKey> *entries, int amount, const SGGMemBufferKey &key)
    __asm__("FUN_08cf7600");

bool operator>(const SGGMemTextureKey &a, const SGGMemTextureKey &b)
{
    int difference = reinterpret_cast<int>(a.m_context) - reinterpret_cast<int>(b.m_context);
    if (!difference) {
        difference = a.m_texture - b.m_texture;
        if (!difference)
            difference = a.m_level - b.m_level;
    }
    return difference > 0;
}

bool operator>(const SGGMemBufferKey &a, const SGGMemBufferKey &b)
{
    int difference = reinterpret_cast<int>(a.m_context) - reinterpret_cast<int>(b.m_context);
    if (!difference)
        difference = a.m_buffer - b.m_buffer;
    return difference > 0;
}

int findMemBuffer(const CGGMemEntry<SGGMemBufferKey> *entries, int amount, const SGGMemBufferKey &key)
{
    int first = 0;
    while (amount > 0) {
        int half = amount / 2;
        int rest = half;
        const CGGMemEntry<SGGMemBufferKey> *middle = &entries[first + half];
        if (!(middle->m_key > key) && key > middle->m_key) {
            rest = half + 1;
            amount -= rest;
            first += rest;
            rest = amount;
        }
        amount = rest;
    }
    return first;
}

template int CGGMemMap<SGGMemSurfaceKey>::remove(const SGGMemSurfaceKey &key);
template int CGGMemMap<SGGMemBufferKey>::remove(const SGGMemBufferKey &key);
template int CGGMemMap<SGGMemTextureKey>::remove(const SGGMemTextureKey &key);
