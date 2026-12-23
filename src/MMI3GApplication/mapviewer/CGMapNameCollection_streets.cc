/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN19CGNamingTileDataPtrC1ERKS_=0x0925a604 _ZN19CGNamingTileDataPtrD1Ev=0x0925a654 _ZN13CHBSortedListI16SGMapNameElement23CGMapNameElementCompareE12insertSortedERKS0_=0x09285fa0 */
#define MAPNAME_FILE "s_099fddbc"
#define CHBSTRING_IMPL
#include "CNavLocation.h"
#include "CGMapNameCollection.h"

template <> int CGMapNameElements::insertSorted(const SGMapNameElement &value);

void CGMapNameCollection::findStreet(const CNavLocation &location, CGMapNameElements *elements)
{
    CHBString street;
    if (location.getStreet(street)) {
        SGMapNamingItem item;
        char text[300];
        for (unsigned i = 0; i < m_tiles->count(); i++) {
            CGNamingTileDataPtr data(m_tiles->data(i));
            if (m_tiles->isMap(i)) {
                unsigned count = data.geometry()->nameCount();
                for (unsigned j = 0; j < count; j++) {
                    if (data.name(j, m_language, 300, text, &item) && data.geometry()->elementKind(item.m_element) == 2) {
                        int k;
                        for (k = street.length() - 1; k >= 0; k--) {
                            int a = street.charAt(k);
                            int b = text[k];
                            if (a >= 'a' && a <= 'z')
                                a -= 32;
                            if (b >= 'a' && b <= 'z')
                                b -= 32;
                            if (a != b)
                                break;
                        }
                        if (k < 0) {
                            for (;;) {
                                elements->insertSorted(SGMapNameElement(m_tiles->id(i), m_tiles->level(i), item.m_element));
                                if (!item.m_nameCount)
                                    break;
                                data.name(++j, m_language, 0, 0, &item);
                            }
                        }
                    }
                }
            }
        }
    }
}
