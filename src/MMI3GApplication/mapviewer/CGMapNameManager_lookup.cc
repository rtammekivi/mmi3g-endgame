/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZN20CGMapSelectionLookupD1Ev=0x09288778 _ZN7CHBListIP20CGMapSelectionLookupEixEi=0x092892c4 _ZN7CHBListIP20CGMapSelectionLookupE6removeEii=0x0928c15c _ZN7CHBListIP20CGMapSelectionLookupE6insertEiiPKS1_=0x0928c588 _ZN7CHBListItEC1Ev=0x0806244c _ZN7CHBListItED1Ev=0x080624a4 _ZN7CHBListItE6insertEiiPKt=0x08064668 */
#define MAPNAME_FILE "s_099fe8b0"
#include "CGMapNameHit.h"
#include "CGMapNameManager.h"
#include "CGMapNamingTileCollection.h"

template <> CHBList<unsigned short>::CHBList();
template <> CHBList<unsigned short>::~CHBList();
template <> void CHBList<unsigned short>::insert(int index, int n, const unsigned short *values);
template <> CGMapSelectionLookup *&CHBList<CGMapSelectionLookup *>::operator[](int index);
template <> void CHBList<CGMapSelectionLookup *>::remove(int first, int last);
template <> void CHBList<CGMapSelectionLookup *>::insert(int index, int n, CGMapSelectionLookup *const *values);

class CGMapTextServer {
public:
    enum { Name = 4, Town = 8, Street, Country, Brand, Description, Picture = 14 };

    void requestTexts(int *client, const int &level, const unsigned long long &tile, const int &element, const CHBList<unsigned short> &types)
        __asm__("FUN_08c83fb4");
};

class CGMapSelectionLookup {
public:
    ~CGMapSelectionLookup();

    CGMapObjectSelection m_selection;
    SGMapSelectionId m_id;
};

extern const CHBTraceInfo traceLookup __asm__("d_09d85b08");
extern const char s_099fee58[] __asm__("s_099fee58");
extern const char s_099fee74[] __asm__("s_099fee74");
extern const char s_099feed0[] __asm__("s_099feed0");
extern const char s_099feeec[] __asm__("s_099feeec");
extern const char s_099fef34[] __asm__("s_099fef34");
extern const char s_099fef50[] __asm__("s_099fef50");
extern const char s_099fef78[] __asm__("s_099fef78");
extern const char s_099fef90[] __asm__("s_099fef90");
extern const char s_099fefa8[] __asm__("s_099fefa8");
extern const char s_099fefc8[] __asm__("s_099fefc8");
extern const char s_099feff0[] __asm__("s_099feff0");
extern const char s_099ff008[] __asm__("s_099ff008");

static inline void add(CHBList<unsigned short> &types, const unsigned short &type)
{
    types.insert(types.count(), 1, &type);
}

void CGMapNameManager::startLookup(CGMapSelectionLookup *lookup)
{
    CHBTrace trace(&traceLookup);
    if (lookup) {
        if (lookup->m_selection.m_kind == 5)
            hbAssertFailed(4305, mapNameFile);
        trace.info(s_099fee58, m_isLookupActive);
        trace.info(s_099fee74, lookup->m_selection.m_kind, lookup->m_selection.m_poiIndex, lookup->m_selection.m_hits.count());
        trace.info(s_099feed0, m_lookups.count());
        for (;;) {
            if (lookup->m_selection.m_poiIndex >= lookup->m_selection.m_hits.count())
                break;
            if (lookup->m_selection.m_hits[lookup->m_selection.m_poiIndex].m_type == 0
                || lookup->m_selection.m_hits[lookup->m_selection.m_poiIndex].m_type == 7) {
                if (m_tiles->indexOf(lookup->m_selection.m_hits[lookup->m_selection.m_poiIndex].m_tile) != CGMapNamingTileCollection::NotFound)
                    break;
            }
            trace.info(s_099feeec, lookup->m_selection.m_hits[lookup->m_selection.m_poiIndex].m_type);
            lookup->m_selection.m_poiIndex++;
        }
        trace.info(s_099fef34, lookup->m_selection.m_poiIndex);
        if (lookup->m_selection.m_poiIndex >= lookup->m_selection.m_hits.count()) {
            trace.info(s_099fef50);
            if (lookup->m_id.m_listener)
                respond(lookup->m_selection, lookup->m_id.m_listener, lookup->m_id.m_request);
            delete lookup;
            lookup = 0;
        } else {
            trace.info(s_099fef78);
            m_lookups.insert(m_lookups.count(), 1, &lookup);
        }
        if (!m_isLookupActive && m_lookups.count() && m_textServer) {
            trace.info(s_099fef90);
            lookup = m_lookups[0];
            CGMapSelectionLookup *const next = lookup;
            if (next) {
                CGMapObjectSelection &selection = next->m_selection;
                CHBList<unsigned short> types;
                add(types, CGMapTextServer::Name);
                add(types, CGMapTextServer::Street);
                add(types, CGMapTextServer::Town);
                add(types, CGMapTextServer::Country);
                add(types, CGMapTextServer::Brand);
                add(types, CGMapTextServer::Description);
                if (m_1588)
                    add(types, CGMapTextServer::Picture);
                if (trace.isEnabled(8)) {
                    for (int i = 0; i < selection.m_hits.count(); i++) {
                        int tileHigh = selection.m_hits[i].m_tile >> 32;
                        int tileLow = selection.m_hits[i].m_tile;
                        const CGMapNameHit &hit = selection.m_hits[i];
                    const CGMapNameHit &low = selection.m_hits[i];
                    const CGMapNameHit &high = selection.m_hits[i];
                    trace.info(s_099fefa8, hit.m_type, low.m_60, high.m_56);
                        trace.info(s_099fefc8, tileHigh, tileLow, selection.m_hits[i].element());
                    }
                }
                unsigned index = m_tiles->indexOf(selection.m_hits[selection.m_poiIndex].m_tile);
                if (index == CGMapNamingTileCollection::NotFound) {
                    trace.error(s_099feff0);
                    m_lookups.remove(0, 0);
                    if (lookup->m_id.m_listener)
                        respond(lookup->m_selection, lookup->m_id.m_listener, lookup->m_id.m_request);
                    delete lookup;
                    lookup = 0;
                } else {
                    trace.info(s_099ff008);
                    m_isLookupActive = 1;
                    int element;
                    int level = m_tiles->m_tiles[index].m_level;
                    const unsigned long long &tile = selection.m_hits[selection.m_poiIndex].m_tile;
                    element = selection.m_hits[selection.m_poiIndex].m_element;
                    m_textServer->requestTexts(&m_vtables[3], level, tile, element, types);
                }
            }
        }
    }
}
