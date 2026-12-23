/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CGHeapReferenceD1Ev=0x08cc48ec _ZN15CGHeapReferenceD2Ev=0x08cc48ec _ZN15CGHeapReferenceC1ER12CGHeapHandle=0x08cc48b4 _ZN15CGHeapReferenceC1ERKS_=0x08cc4888 _ZN15CGHeapReferenceC1EPK12CGHeapObject=0x08cc48a0 _ZN18CGdbElementAddressD1Ev=0x09250d14 _ZN15CGdbElementTextD1Ev=0x09252280 _ZN19CGdbElementIteratorC1ERK15CGHeapReference=0x08cb4b04 _ZN18CGdbTileElementBagC1ERK15CGHeapReferencetit=0x08caacc4 */
#include "../hb/CGHydraContainerServer.h"
#include "CGdbDatabase.h"
#include "CGdbTile.h"

struct SGdbBagSection;

class CGdbElementAddress {
public:
    ~CGdbElementAddress();

private:
    int m_0[36];
};

class CGdbElementText {
public:
    ~CGdbElementText();

private:
    int m_0[50];
};

class CGdbElementIterator {
public:
    CGdbElementIterator(const CGHeapReference &tile);
    void start() __asm__("FUN_08cb3e70");
    int next() __asm__("FUN_08cb3f90");
    int count() const { return m_count; }
    int isNamed() const { return m_kind == 1; }

private:
    int m_0[2];
    char m_kind;
    int m_12[19];
    CGHeapReference m_tile;
    int m_count;
    int m_96[130];
    CGdbElementAddress m_address;
    CGdbElementText m_text;
};

extern const CGTraceInfo bagInfo __asm__("d_0981d870");
extern const CGTraceInfo createInfo __asm__("d_0981d87c");
extern const char newBagCondition[] __asm__("s_0981d7d8");
extern const char newBagText[] __asm__("s_0981d7c4");
extern const char falseCondition[] __asm__("s_0981d718");
extern const char notCreatedText[] __asm__("s_0981d7e4");
extern const char bagCondition[] __asm__("s_0981d81c");
extern const char bagText[] __asm__("s_0981d808");

const char *sectionEnd(const SGdbBagSection *section) __asm__("FUN_08caac34");
int bagSize(int count, int hasSections, const CGHeapReference &reference, unsigned short *sectionCount) __asm__("FUN_08cab064");

inline CGdbTile *tileOf(const CGHeapReference &reference)
{
    return reinterpret_cast<CGdbTile *>(reference.get());
}

__attribute__((always_inline)) inline int CGdbTile::createElementBag(const CGHeapReference &reference, int owner)
{
    CGTraceScope scope(&createInfo);
    if (!reference.isUsed())
        return 0;
    tileOf(reference)->m_next.lock();
    CGHeapReference bag = tileOf(reference)->elementBag(0);
    if (bag.isUsed()) {
        reinterpret_cast<CGHeapObject *>(bag.get())->touch();
        tileOf(reference)->m_next.unlock();
        return 1;
    }
    CGdbElementIterator iterator(reference);
    const CGdbTileContent *content = tileOf(reference)->content();
    int hasSections = content->m_kind && sectionEnd(reinterpret_cast<const SGdbBagSection *>(content));
    unsigned short sectionCount;
    int size = bagSize(iterator.count(), hasSections, reference, &sectionCount);
    CGdbTileElementBag *newBag = new (owner, size) CGdbTileElementBag(reference, iterator.count(), hasSections, sectionCount);
    CGHeapReference newReference(static_cast<const CGHeapObject *>(newBag));
    tileOf(reference)->m_next.unlock();
    if (!newBag) {
        CGCHECK(2, &createInfo, 233, newBagCondition, (newBagText));
        return 0;
    }
    CGTraceMark mark;
    if (!newBag->readElements(reference))
        return 0;
    tileOf(reference)->m_next.lock();
    bag.assign(tileOf(reference)->elementBag(0));
    if (bag.isUsed()) {
        reinterpret_cast<CGHeapObject *>(bag.get())->touch();
        tileOf(reference)->m_next.unlock();
        return 1;
    }
    tileOf(reference)->m_next.assign(newBag);
    tileOf(reference)->m_next.unlock();
    return 1;
}

CGHeapReference CGdbTile::elementBag(int isCreated)
{
    CGTraceScope scope(&bagInfo);
    CGHeapReference bag(m_next);
    if (!bag.isUsed() && isCreated) {
        CGHeapReference tile(static_cast<const CGHeapObject *>(this));
        if (!createElementBag(tile, m_database->owner())) {
            CGCHECK(2, &bagInfo, 278, falseCondition, (notCreatedText));
            return CGHeapReference();
        }
        bag.assign(CGHeapReference(m_next));
        if (!bag.isUsed())
            CGCHECK(2, &bagInfo, 283, bagCondition, (bagText));
    }
    return bag;
}
