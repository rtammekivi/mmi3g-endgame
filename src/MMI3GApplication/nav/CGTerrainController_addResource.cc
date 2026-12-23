/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fno-builtin-strcmp -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 strcmp=0x0804bcd4 stricmp=0x0804a764 strtol=0x0804a400 memcpy=0x08049910 */
#define CHBSTRING_IMPL
#include "CGTerrainController.h"

extern "C" int stricmp(const char *a, const char *b);
extern "C" long strtol(const char *text, char **end, int base);

int createLoader(void *heap, CSoarReference &loader) __asm__("FUN_09246200");
int createTerrain(void *heap, CSoarListener *source, const CSoarTerrainHeader &header, CSoarReference &terrain) __asm__("FUN_08cf05d8");

extern const CGTraceInfo addInfo __asm__("d_09813cf0");
extern const char soarText[] __asm__("s_098133d0");
extern const char separator[] __asm__("s_098133d8");
extern const char addText[] __asm__("s_098133dc");
extern const char headerText[] __asm__("s_098133f8");
extern const char statusText[] __asm__("s_09813410");
extern const char versionText[] __asm__("s_09813418");
extern const char openText[] __asm__("s_09813430");
extern const char sizeText[] __asm__("s_0981344c");
extern const char heapText[] __asm__("s_09813490");
extern const char heapCondition[] __asm__("s_098134a4");
extern const char loaderText[] __asm__("s_098134b4");
extern const char terrainText[] __asm__("s_098134cc");

inline CHBStringIterator startOf(const CHBString &text)
{
    return CHBStringIterator(text.c_str());
}

inline CHBStringIterator endOf(const CHBString &text)
{
    const char *data = *reinterpret_cast<const char *const *>(&text);
    return CHBStringIterator(data + *reinterpret_cast<const int *>(data + 8) + 17);
}

inline CHBStringIterator findIn(const CHBString &text, const CHBString &pattern)
{
    return text.find(startOf(text), pattern, 1);
}

inline int isSameName(const CHBString &first, const CHBString &second)
{
    return first.length() == second.length() && strcmp(first.c_str(), second.c_str()) == 0;
}

int CGTerrainController::addResource(const CSoarResource &resource)
{
    CGTraceScope scope(&addInfo);
    if (stricmp(resource.m_name.mid(5).c_str(), soarText))
        return 0;
    CHBString number(resource.m_name);
    number = number.mid(endOf(number) - findIn(number, CHBString(separator)) - 1);
    number = number.left(findIn(number, CHBString(separator)));
    int id = strtol(number.c_str(), 0, 10);
    CGTRACE(16, &addInfo, (addText, id, resource.m_name.c_str()));
    if (id == 0) {
        if (m_terrain.terrain())
            return 0;
        int status = readHeader(resource);
        if (status != 1) {
            if (!status)
                CGCHECK(2, &addInfo, 163, statusText, (headerText));
            return status;
        }
        SSoarFormat format(1, 0);
        status = m_header.isValid(format);
        if (status != 1) {
            if (!status)
                CGCHECK(2, &addInfo, 178, statusText, (versionText));
            return status;
        }
        CGTRACE(16, &addInfo, (openText));
        CGTRACE(16, &addInfo, (sizeText, m_header.width(), m_header.height(), m_header.bounds().m_left, m_header.bounds().m_top, m_header.bounds().m_right, m_header.bounds().m_bottom));
    }
    void *heap = reinterpret_cast<void *>(m_server->containerHeap());
    if (!heap) {
        CGCHECK(2, &addInfo, 201, heapCondition, (heapText));
        return 0;
    }
    if (!m_loader.loader()) {
        if (!createLoader(heap, m_loader)) {
            CGCHECK(2, &addInfo, 214, statusText, (loaderText));
            m_terrain.clear();
            return 0;
        }
        m_loader.loader()->addResource(resource, id);
        m_resources[id].m_id = id;
        m_resources[id].m_name = resource.m_name;
    } else if (m_resources[id].m_id != id) {
        m_loader.loader()->addResource(resource, id);
        m_resources[id].m_id = id;
        m_resources[id].m_name = resource.m_name;
    } else if (!isSameName(m_resources[id].m_name, resource.m_name)) {
        m_loader.loader()->addResource(resource, id);
        m_resources[id].m_id = id;
        m_resources[id].m_name = resource.m_name;
    }
    if (!createTerrain(heap, m_loader.loader(), m_header, m_terrain)) {
        CGCHECK(2, &addInfo, 255, statusText, (terrainText));
        m_loader.clear();
        m_terrain.clear();
        return 0;
    }
    m_loader.loader()->start();
    m_terrain.terrain()->start();
    m_8 = 1;
    return 1;
}
