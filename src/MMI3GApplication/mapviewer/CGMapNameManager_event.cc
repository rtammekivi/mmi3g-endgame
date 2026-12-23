/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CHBListI13SGElementTextEixEi=0x092892f8 _ZN7CHBListI13SGElementTextEC1ERKS1_=0x08c88b20 _ZN7CHBListI13SGElementTextED1Ev=0x08c88144 _ZN7CHBListIP20CGMapSelectionLookupEixEi=0x092892c4 _ZN7CHBListIP20CGMapSelectionLookupE6removeEii=0x0928c15c */
#define MAPNAME_FILE "s_099fe8b0"
#include "CGMapNameHit.h"
#include "CGMapNameManager.h"

struct SGElementText {
    enum { Name = 4, Town = 8, Street, Country, Brand, Description };

    int m_type;
    int m_key[2];
    CHBString m_text;
};

template <> SGElementText &CHBList<SGElementText>::operator[](int index);
template <> CHBList<SGElementText>::CHBList(const CHBList<SGElementText> &other);
template <> CHBList<SGElementText>::~CHBList();
template <> CGMapSelectionLookup *&CHBList<CGMapSelectionLookup *>::operator[](int index);
template <> void CHBList<CGMapSelectionLookup *>::remove(int first, int last);

class CGMapTextServer {
public:
    enum { StatusDone = 2 };

    const CHBList<SGElementText> &texts(int &status) __asm__("FUN_08c8414c");
};

class CGMapSelectionLookup {
public:
    CGMapObjectSelection m_selection;
};

extern const CHBTraceInfo traceProcessEvent __asm__("d_09d85b20");
extern const char s_099feed0[] __asm__("s_099feed0");

void CGMapNameManager::processEvent(const SGMapNameEvent &event)
{
    CHBTrace trace(&traceProcessEvent);
    if (event.m_type == SGMapNameEvent::ElementTexts && m_textServer) {
        int status;
        CHBList<SGElementText> texts(m_textServer->texts(status));
        trace.info(s_099feed0, m_lookups.count());
        m_isLookupActive = 0;
        if (m_lookups.count()) {
            CGMapSelectionLookup *lookup = m_lookups[0];
            m_lookups.remove(0, 0);
            if (lookup) {
                unsigned short &index = lookup->m_selection.m_poiIndex;
                CGMapNameHit &hit = lookup->m_selection.m_hits[index];
                if (status == CGMapTextServer::StatusDone) {
                    for (int i = 0; i < texts.count(); i++) {
                        switch (texts[i].m_type) {
                        case SGElementText::Name:
                            hit.m_name = texts[i].m_text;
                            break;
                        case SGElementText::Street:
                            hit.m_street = texts[i].m_text;
                            break;
                        case SGElementText::Town:
                            hit.m_town = texts[i].m_text;
                            break;
                        case SGElementText::Country:
                            hit.m_country = texts[i].m_text;
                            break;
                        case SGElementText::Brand:
                            hit.m_brand = texts[i].m_text;
                            break;
                        case SGElementText::Description:
                            hit.m_description = texts[i].m_text;
                            break;
                        }
                    }
                }
                index++;
            }
            startLookup(lookup);
        }
    }
}
