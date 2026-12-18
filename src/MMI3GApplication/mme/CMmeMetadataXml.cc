/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN9CMetaItemC1Ev=0x08f940b4 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBString emptyString __asm__("d_09a6b4c0");
extern const char colGenre[] __asm__("s_09942738");
extern const char colTitle[] __asm__("s_09942740");
extern const char colName[] __asm__("s_09942748");
extern const char colArtist[] __asm__("s_09942750");
extern const char colAlbum[] __asm__("s_09942758");
extern const char colPublisher[] __asm__("s_09942760");
extern const char colComposer[] __asm__("s_0994276c");
extern const char colReleaseDate[] __asm__("s_09942778");
extern const char colDuration[] __asm__("s_09942788");
extern const char colEmpty[] __asm__("s_09942794");
extern const char colSep[] __asm__("s_09942798");

const char *mmeMetaGet(void *src, const char *name) __asm__("FUN_08f95d68");
int metaColType(unsigned mask) __asm__("FUN_08f940cc");
const char *metaColName(unsigned mask) __asm__("FUN_08f940f0");
CHBString metaColList(unsigned mask) __asm__("FUN_08f94188");

int metaColType(unsigned mask)
{
    if (mask == 0x80)
        return 3;
    if (mask == 0x100)
        return 4;
    return 2;
}

const char *metaColName(unsigned mask)
{
    switch (mask) {
    case 1: return colName;
    case 2: return colTitle;
    case 4: return colArtist;
    case 8: return colAlbum;
    case 16: return colGenre;
    case 32: return colComposer;
    case 64: return colPublisher;
    case 128: return colReleaseDate;
    case 256: return colDuration;
    default: return colEmpty;
    }
}

CHBString metaColList(unsigned mask)
{
    CHBString res;
    int first = 1;
    for (unsigned i = 0; i <= 30; i++) {
        unsigned bit = 1u << i;
        if (!(bit & 0x1ff))
            break;
        if (bit & mask) {
            CHBString col(metaColName(bit));
            if (!col.isEmpty()) {
                if (!first)
                    res.append(CHBString(colSep));
                first = 0;
                res.append(col);
            }
        }
    }
    return res;
}

struct CMetaItem {
    CMetaItem();
    unsigned m_id;
    int m_type;
    CHBString m_val;
    int m_c;
    int m_10;
};

struct CMetaList {
    void clear() __asm__("FUN_08f942e8");
    void append(const CMetaItem &it) __asm__("FUN_08f94494");
};

void fillMetaList(CMetaList *list, void *src, unsigned mask) __asm__("FUN_08f944b0");
void fillMetaList(CMetaList *list, void *src, unsigned mask)
{
    list->clear();
    for (unsigned i = 0; i <= 30; i++) {
        unsigned bit = 1u << i;
        if (!(bit & 0x1ff))
            break;
        if (bit & mask) {
            CMetaItem item;
            item.m_id = bit;
            if (metaColType(bit) == 2) {
                item.m_type = 0;
                item.m_val = mmeMetaGet(src, metaColName(bit));
            } else {
                item.m_type = 0;
                item.m_val = emptyString;
            }
            list->append(item);
        }
    }
}

extern const CHBTraceInfo ti_d17c __asm__("d_09d77738");
extern const CHBTraceInfo ti_d1fc __asm__("d_09d77720");
extern const CHBTraceInfo ti_d244 __asm__("d_09d77714");
extern const CHBTraceInfo ti_d28c __asm__("d_09d77708");
extern const CHBTraceInfo ti_d2d4 __asm__("d_09d776fc");
extern const CHBTraceInfo ti_d354 __asm__("d_09d776e4");
extern const CHBTraceInfo ti_d3a0 __asm__("d_09d776d8");

struct CXmlParent {
    unsigned count() __asm__("FUN_08f9dc50");
    void *at(unsigned i) __asm__("FUN_08f9dcbc");
};

struct CXmlNode {
    CHBString get44() __asm__("FUN_08f9d17c");
    CHBString get20() __asm__("FUN_08f9d1fc");
    CHBString get12() __asm__("FUN_08f9d244");
    CHBString get16() __asm__("FUN_08f9d28c");
    CHBString get24() __asm__("FUN_08f9d2d4");
    void setParent(CXmlParent *p) __asm__("FUN_08f9d354");
    unsigned indexOf() __asm__("FUN_08f9d3a0");

    void *m_0;
    CXmlParent *m_parent;
    int m_8;
    CHBString m_12;
    CHBString m_16;
    CHBString m_20;
    CHBString m_24;
    int m_pad[4];
    CHBString m_44;
};

CHBString CXmlNode::get44()
{
    CHBTrace t(&ti_d17c);
    return m_44;
}

CHBString CXmlNode::get20()
{
    CHBTrace t(&ti_d1fc);
    return m_20;
}

CHBString CXmlNode::get12()
{
    CHBTrace t(&ti_d244);
    return m_12;
}

CHBString CXmlNode::get16()
{
    CHBTrace t(&ti_d28c);
    return m_16;
}

CHBString CXmlNode::get24()
{
    CHBTrace t(&ti_d2d4);
    return m_24;
}

void CXmlNode::setParent(CXmlParent *p)
{
    CHBTrace t(&ti_d354);
    m_parent = p;
}

unsigned CXmlNode::indexOf()
{
    unsigned i = 0;
    int found = 0;
    unsigned pos = 0;
    CHBTrace t(&ti_d3a0);
    while (i < m_parent->count() && !found) {
        if (this == m_parent->at(i)) {
            found = 1;
            pos = i;
        }
        i++;
    }
    return pos;
}
