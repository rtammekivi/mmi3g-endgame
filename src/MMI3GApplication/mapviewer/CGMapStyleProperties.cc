/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CGMapStylePath3setEPKcj=0x08d1c220 _ZN20CGMapStyleProperties5colorERK14CGMapStylePathPj=0x08d1d2e0 _ZNK20CGMapStyleProperties10colorValueERK14CGMapStylePathPj=0x08d1dbd0 _ZNK20CGMapStyleProperties10lineLayersERK14CGMapStylePathPPK19SGMapStyleLineLayerPj=0x08d1c4fc _ZNK20CGMapStyleProperties4blobERK14CGMapStylePathP14CGMapStyleBlob=0x08d1d1fe _ZNK20CGMapStyleProperties4dataERK14CGMapStylePathPPKjPj=0x08d1db96 _ZNK20CGMapStyleProperties4flagERK14CGMapStylePathPi=0x08d1db64 _ZNK20CGMapStyleProperties4fontERK14CGMapStylePathP14CGMapStyleFont=0x08d1d238 _ZNK20CGMapStyleProperties4poisERK14CGMapStylePathPPK13SGMapStylePoi=0x08d1cd00 _ZNK20CGMapStyleProperties5areasERK14CGMapStylePathPPK14SGMapStyleArea=0x08d1c580 _ZNK20CGMapStyleProperties5iconsERK14CGMapStylePathPPK14SGMapStyleIcon=0x08d1cbb8 _ZNK20CGMapStyleProperties5rangeERK14CGMapStylePathPPK15SGMapStyleRange=0x08d1c540 _ZNK20CGMapStyleProperties5signsERK14CGMapStylePathPPK14SGMapStyleSign=0x08d1d13c _ZNK20CGMapStyleProperties5wordsERK14CGMapStylePathPPKj=0x08d1cb7e _ZNK20CGMapStyleProperties9roadIconsERK14CGMapStylePathPPK18SGMapStyleRoadIcon=0x08d1cf40 _ZNK20CGMapStyleProperties10colorValueERK14CGMapStylePathP15CGMapStyleColor=0x08d1dbd0 sscanf=0x0804b4d8 strlen=0x0804cc08 */
#include "CGMapStyleProperties.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceStylePath __asm__("d_09d0cd5c");
extern const char s_09831d24[] __asm__("s_09831d24");
extern const char s_09831d40[] __asm__("s_09831d40");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int hashName(const char *name, int length) __asm__("FUN_08d1dd98");
extern "C" int sscanf(const char *text, const char *format, ...);
extern "C" int strlen(const char *text);

static inline unsigned hbDataSize(const unsigned *data)
{
    return *data * sizeof(unsigned);
}

int hashName(const char *name, int length)
{
    int hash = 0;
    if (name) {
        if (length < 0)
            length = strlen(name);
        while (length > 0) {
            hash = hash * 37 + (unsigned char)*name++;
            length--;
        }
    }
    return hash;
}

void CGMapStylePath::set(const char *name, unsigned index)
{
    CHBTrace trace(&traceStylePath);
    if (int isValid = index < m_capacity && name)
        m_names[index] = hashName(name, -1);
}

int CGMapStyleProperties::lineLayers(const CGMapStylePath &path, const SGMapStyleLineLayer **layers,
                                     unsigned *count) const
{
    int isFound = 0;
    const unsigned *entries = 0;
    if (data(path, &entries) == 1) {
        *count = hbDataSize(entries) / sizeof(SGMapStyleLineLayer);
        *layers = (const SGMapStyleLineLayer *)(entries + 1);
        isFound = 1;
    }
    return isFound;
}

int CGMapStyleProperties::range(const CGMapStylePath &path, const SGMapStyleRange **range) const
{
    int isFound = 0;
    const unsigned *entries = 0;
    if (data(path, &entries) == 1) {
        if (hbDataSize(entries) >= sizeof(SGMapStyleRange)) {
            *range = (const SGMapStyleRange *)(entries + 1);
            isFound = 1;
        }
    }
    return isFound;
}

int CGMapStyleProperties::areas(const CGMapStylePath &path, const SGMapStyleArea **areas) const
{
    int count = 0;
    const unsigned *entries = 0;
    if (data(path, &entries) == 1) {
        if (hbDataSize(entries) % sizeof(SGMapStyleArea) != 0)
            hbAssertFailed(218, s_09831d24);
        count = hbDataSize(entries) / sizeof(SGMapStyleArea);
        *areas = (const SGMapStyleArea *)(entries + 1);
    }
    return count;
}

int CGMapStyleProperties::words(const CGMapStylePath &path, const unsigned **words) const
{
    int count = 0;
    const unsigned *entries = 0;
    if (data(path, &entries) == 1) {
        count = hbDataSize(entries) / sizeof(unsigned);
        *words = entries + 1;
    }
    return count;
}

int CGMapStyleProperties::icons(const CGMapStylePath &path, const SGMapStyleIcon **icons) const
{
    int count = 0;
    const unsigned *entries = 0;
    if (data(path, &entries) == 1) {
        count = hbDataSize(entries) / sizeof(SGMapStyleIcon);
        *icons = (const SGMapStyleIcon *)(entries + 1);
    }
    return count;
}

int CGMapStyleProperties::pois(const CGMapStylePath &path, const SGMapStylePoi **pois) const
{
    int count = 0;
    const unsigned *entries = 0;
    if (data(path, &entries) == 1) {
        count = hbDataSize(entries) / sizeof(SGMapStylePoi);
        *pois = (const SGMapStylePoi *)(entries + 1);
    }
    return count;
}

int CGMapStyleProperties::roadIcons(const CGMapStylePath &path, const SGMapStyleRoadIcon **icons) const
{
    int count = 0;
    const unsigned *entries = 0;
    if (data(path, &entries) == 1) {
        count = hbDataSize(entries) / sizeof(SGMapStyleRoadIcon);
        *icons = (const SGMapStyleRoadIcon *)(entries + 1);
    }
    return count;
}

int CGMapStyleProperties::signs(const CGMapStylePath &path, const SGMapStyleSign **signs) const
{
    int count = 0;
    const unsigned *entries = 0;
    if (data(path, &entries) == 1) {
        if (hbDataSize(entries) % sizeof(SGMapStyleSign) != 0)
            hbAssertFailed(1189, s_09831d24);
        count = hbDataSize(entries) / sizeof(SGMapStyleSign);
        *signs = (const SGMapStyleSign *)(entries + 1);
    }
    return count;
}

int CGMapStyleProperties::blob(const CGMapStylePath &path, CGMapStyleBlob *blob) const
{
    int isFound = 0;
    const unsigned *entries = 0;
    if (data(path, &entries) == 1) {
        blob->m_size = *entries;
        blob->m_data = entries + 1;
        isFound = 1;
    }
    return isFound;
}

int CGMapStyleProperties::font(const CGMapStylePath &path, CGMapStyleFont *font) const
{
    int isFound = 0;
    const char *description;
    if (text(path, &description) && description) {
        int size = 0;
        int isBold = 0;
        int isItalic = 0;
        sscanf(description, s_09831d40, &size, &isBold, &isItalic);
        font->m_size = size;
        font->m_isBold = isBold == 1;
        font->m_isItalic = isItalic == 1;
        int words = 0;
        bool isInWord = false;
        while (*description) {
            if (*description != ' ') {
                if (!isInWord) {
                    words++;
                    isInWord = true;
                }
                if (words == 4)
                    break;
            } else {
                isInWord = false;
            }
            description++;
        }
        font->m_name = description;
        isFound = 1;
    }
    return isFound;
}

int CGMapStyleProperties::color(const CGMapStylePath &path, unsigned *color)
{
    return m_tree.findColor(path.names(), path.depth(), color);
}

int CGMapStyleProperties::flag(const CGMapStylePath &path, int *isSet) const
{
    unsigned number;
    if (!value(path, &number))
        return 0;
    *isSet = number != 0;
    return 1;
}

int CGMapStyleProperties::data(const CGMapStylePath &path, const unsigned **words, unsigned *size) const
{
    int isFound = 0;
    if (data(path, words)) {
        *size = **words;
        *words += 1;
        isFound = 1;
    }
    return isFound;
}

int CGMapStyleProperties::colorValue(const CGMapStylePath &path, CGMapStyleColor *color) const
{
    unsigned number;
    if (!value(path, &number))
        return 0;
    *color = CGMapStyleColor(number & 0xffffff, number >> 24);
    return 1;
}
