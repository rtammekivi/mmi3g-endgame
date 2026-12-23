/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZTV17CGMapNameCityText=0x099fd79c _ZN19CGMapNameTextBufferC2Ev=0x0927def0 _ZN19CGNamingTileDataPtrC1ERKS_=0x0925a604 _ZN19CGNamingTileDataPtrD1Ev=0x0925a654 */
#define MAPNAME_FILE "s_099fddbc"
#define CHBSTRING_IMPL
#include "CHBString.h"
#include "CGMapNameCollection.h"

struct SGMapStyleElement;

class CGMapNameTextBuffer : public CGMapNameText {
public:
    CGMapNameTextBuffer();

private:
    unsigned m_text[50];
};

class CGMapNameCityText : public CGMapNameTextBuffer {
public:
    CGMapNameCityText() {}
    virtual void destroy();
};

class CGMapStyleHandler {
public:
    CGMapStylePOI *city(const SGMapNameShapeInfo &info) __asm__("FUN_0926dc44");
};

unsigned short readObjectName(const CGNamingTileDataPtr &tile, unsigned short object, CGMapNameText *text, int flags, int isShort, SGMapNamingItem *item,
                              CGMapStyleHandler *styles, int type) __asm__("FUN_092a1a0c");
int compareText(const unsigned *text, const unsigned *other, int isCaseIgnored) __asm__("FUN_0935c5c4");
void clearLimits(SGMapNameShapeLimits *limits) __asm__("FUN_092467c8");

SGMapNameSource *CGMapNameCollection::findCity(unsigned long long &tile, unsigned short &element, unsigned id, const SGMapNamePoint &position,
                                               SGMapNameShapeInfo &info)
{
    SGMapNameSource *source = 0;
    unsigned short index = m_tiles->indexOf(tile);
    int isFound = 0;
    SGMapNameShapeLimits limits;
    clearLimits(&limits);
    if (index < m_tiles->count()) {
        CGNamingTileDataPtr data(m_tiles->m_data[index]);
        if (data.isValid() && data.geometry()->nameCount()) {
            data.geometry()->describe(element, info);
            data.geometry()->limits(element, limits);
            isFound = 1;
        }
    } else {
        for (index = 0; !isFound && index < m_tiles->count(); index++) {
            if (m_tiles->isMap(index)) {
                const CGMapNameRect &bounds = m_tiles->bounds(index);
                if (bounds.m_origin.x() <= position.x() && bounds.m_origin.x() + bounds.m_size.width() >= position.x() && bounds.m_origin.y() <= position.y() && bounds.m_origin.y() + bounds.m_size.height() >= position.y()) {
                CGNamingTileDataPtr data(m_tiles->data(index));
                if (data.isValid() && data.geometry()->nameCount()) {
                    unsigned last = data.geometry()->nameCount() - 1;
                    unsigned first = 0;
                    SGMapNamingItem firstItem;
                    SGMapNamingItem lastItem;
                    if (data.geometry()->name(first, m_language, 0, 0, &firstItem) && data.geometry()->name(last, m_language, 0, 0, &lastItem)
                        && id >= firstItem.m_id && id <= lastItem.m_id) {
                        if (id == firstItem.m_id) {
                            element = firstItem.m_element;
                            tile = m_tiles->id(index);
                            data.geometry()->describe(element, info);
                            data.geometry()->limits(element, limits);
                            isFound = 1;
                        } else if (id == lastItem.m_id) {
                            element = firstItem.m_element;
                            tile = m_tiles->id(index);
                            data.geometry()->describe(element, info);
                            data.geometry()->limits(element, limits);
                            isFound = 1;
                        } else {
                            while (first + 1 < last) {
                                SGMapNamingItem item;
                                unsigned middle = (first + last) / 2;
                                if (data.name(middle, m_language, 0, 0, &item)) {
                                    if (id > item.m_id) {
                                        first = middle;
                                    } else if (id < item.m_id) {
                                        last = middle;
                                    } else {
                                        element = item.m_element;
                                        tile = m_tiles->id(index);
                                        data.geometry()->describe(element, info);
                                        data.geometry()->limits(element, limits);
                                        isFound = 1;
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        }
    }
    if (isFound) {
        m_source.m_type = 4;
        m_source.m_tile = tile;
        m_source.m_element = element;
        (unsigned &)m_source.m_id = id;
        m_source.m_textPriority = info.m_rank;
        m_source.m_style = m_styles->city(info);
        m_source.m_position = (const SGMapNamePoint &)limits;
        source = &m_source;
    }
    return source;
}

SGMapNameSource *CGMapNameCollection::findCity(unsigned long long tile, unsigned element)
{
    SGMapNameSource *source = 0;
    for (unsigned short i = 0; i < m_tiles->count() && !source; i++) {
        if (m_tiles->hasId(i, tile)) {
            if (m_tiles->isPoi(i))
                hbAssertFailed(1852, mapNameFile);
            for (unsigned j = 0; j < m_tiles->tile(i).m_endName; j++) {
                SGMapNamingItem item;
                if (m_tiles->geometry(i)->name(j, m_language, 0, 0, &item) && item.m_element == element) {
                    if (!m_source.m_text)
                        m_source.m_text = new CGMapNameCityText;
                    if (m_source.m_text) {
                        SGMapNameShapeInfo info;
                        SGMapNameShapeLimits limits;
                        m_source.m_text->m_length = readObjectName(m_tiles->data(i), j, m_source.m_text, m_tiles->flags(i), (m_language >> 3) & 1, &item, m_styles, 4);
                        m_tiles->geometry(i)->limits(item.m_element, limits);
                        m_tiles->geometry(i)->describe(item.m_element, info);
                        m_source.m_type = 4;
                        m_source.m_tile = m_tiles->id(i);
                        m_source.m_element = item.m_element;
                        (unsigned &)m_source.m_id = item.m_id;
                        m_source.m_textPriority = info.m_rank;
                        m_source.m_style = m_styles->city(info);
                        SGMapNameSource *city = &m_source;
                        city->m_position = SGMapNamePoint(limits.m_left, limits.m_top);
                        source = city;
                    }
                    break;
                }
            }
        }
    }
    return source;
}

SGMapNameSource *CGMapNameCollection::findCity(const CHBString &text)
{
    SGMapNameSource *source = 0;
    SGMapNamingItem item;
    SGMapNameShapeInfo info;
    unsigned start[100];
    unsigned i = 0;
    for (; i < text.length() && i < 98; i++)
        start[i] = text.charAt(i);
    start[i] = 0;
    if (!m_source.m_text)
        m_source.m_text = new CGMapNameCityText;
    if (m_source.m_text) {
        for (i = 0; i < m_tiles->count() && !source; i++) {
            if (!m_tiles->isPoi(i) && m_tiles->isLoaded(i) == 1) {
                for (unsigned j = 0; j < m_tiles->endName(i); j++) {
                    if (m_tiles->geometry((unsigned short)i)->name(j, m_language, 0, 0, &item)
                        && m_tiles->geometry((unsigned short)i)->elementKind(item.m_element) == 1) {
                        m_tiles->geometry((unsigned short)i)->describe(item.m_element, info);
                        if (!(info.m_class < SGMapNameShapeInfo::FirstCity || info.m_class > SGMapNameShapeInfo::LastCity)) {
                            m_source.m_text->m_length = readObjectName(m_tiles->data(i), j, m_source.m_text, m_tiles->flags(i), (m_language >> 3) & 1, &item, m_styles, 4);
                            if (!compareText(m_source.m_text->name(), start, 1)) {
                                SGMapNameShapeLimits limits;
                                m_tiles->limits(i, item.m_element, limits);
                                m_source.m_type = 4;
                                m_source.m_tile = m_tiles->id(i);
                                m_source.m_element = item.m_element;
                                (unsigned &)m_source.m_id = item.m_id;
                                m_source.m_textPriority = info.m_rank;
                                m_source.m_style = m_styles->city(info);
                                SGMapNameSource *city = &m_source;
                                city->m_position = SGMapNamePoint(limits.m_left, limits.m_top);
                                source = city;
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    return source;
}
