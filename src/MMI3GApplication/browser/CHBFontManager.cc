/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CFontListBaseD2Ev=0x0805f374 _ZN13CHBFontFamilyC1Ev=0x083be440 _ZN13CHBFontFamilyD1Ev=0x083be418 _ZN14CHBFontManagerD0Ev=0x083bee94 _ZN14CHBFontManagerD1Ev=0x083bef98 _ZN15CFontStringListC1Ev=0x080642b0 _ZN15CFontStringListD1Ev=0x0804d4b0 _ZN21CHBFontFusionProviderC1Ev=0x083bfcd4 _ZN7CHBFontC1Ev=0x083be378 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZTV14CHBFontManager=0x094f1680 _ZdlPv=0x0807e414 */
#include "CHBFontFusionProvider.h"

extern const char s_setConfig[] __asm__("s_094f16e4");
extern const char s_getConfig[] __asm__("s_094f1710");
extern const char s_unknownProvider[] __asm__("s_094f1750");
extern const char s_drawIndex[] __asm__("s_094f184c");
extern const char s_yes[] __asm__("s_094f1878");
extern const char s_no[] __asm__("s_094f187c");
extern const char s_true[] __asm__("s_094f1880");
extern const char s_false[] __asm__("s_094f1888");
extern const char s_drawText[] __asm__("s_094f1890");
extern const char s_measureIndex[] __asm__("s_094f18d4");
extern const char s_wrongId[] __asm__("s_094f1900");
extern const char s_deleteFailed[] __asm__("s_094f1930");
extern const char s_changeFailed[] __asm__("s_094f1958");
extern const char s_deleted[] __asm__("s_094f198c");
extern const char s_deleteNoProvider[] __asm__("s_094f19b8");
extern const char s_selectFailed[] __asm__("s_094f19e8");
extern const char s_selectNoProvider[] __asm__("s_094f1a1c");
extern const char s_startFailed[] __asm__("s_094f1a4c");
extern const char s_createError[] __asm__("s_094f1a7c");
extern const char s_notCreated[] __asm__("s_094f1aa4");
extern const char s_unregistered[] __asm__("s_094f1ac8");
extern const char s_unregisterNotFound[] __asm__("s_094f1b00");
extern const char s_normalStyle[] __asm__("s_094f1b38");
extern const char s_noStyle[] __asm__("s_094f1b78");
extern const char s_resetNotRegistered[] __asm__("s_094f1bbc");
extern const char s_replaceNotRegistered[] __asm__("s_094f1bf4");
extern const char s_creating[] __asm__("s_094f1c30");
extern const char s_comma[] __asm__("s_094f1c6c");
extern const char s_quote[] __asm__("s_094f1c70");
extern const char s_apostrophe[] __asm__("s_094f1c78");
extern const char s_createFailed[] __asm__("s_094f1c7c");
extern const char s_memory[] __asm__("s_094f1cbc");
extern const char s_normalFirst[] __asm__("s_094f1cf4");
extern const char s_replaceFailed[] __asm__("s_094f1d54");
extern const char s_empty[] __asm__("d_094f1c74");

extern const CHBTraceInfo traceProvider __asm__("d_09cd9a44");
extern const CHBTraceInfo traceDraw __asm__("d_09cd9a5c");
extern const CHBTraceInfo traceMeasure __asm__("d_09cd9a68");
extern const CHBTraceInfo traceSelect __asm__("d_09cd9a74");
extern const CHBTraceInfo traceFont __asm__("d_09cd9a80");
extern const CHBTraceInfo traceStyle __asm__("d_09cd9a8c");
extern const CHBTraceInfo traceFamily __asm__("d_09cd9a98");
extern const CHBTraceInfo traceConfig __asm__("d_09cd9aa4");
extern const CHBTraceInfo traceStart __asm__("d_09cd9ab0");

void toLower(CHBString &text) __asm__("FUN_08c79a20");
CHBString &replaceAll(CHBString &text, const CHBString &from, const CHBString &to) __asm__("FUN_08078e7c");
void *operator new(unsigned size) __asm__("FUN_0807e738");

void CHBFontManager::setConfig(int name, int value)
{
    CHBTrace trace(&traceConfig);
    trace.info(s_setConfig, name, value);
    switch (name) {
    case 0:
        m_4 = value;
        break;
    case 1:
        m_8 = value;
        break;
    case 2:
        m_12 = value;
        break;
    case 3:
        m_16 = value;
        break;
    case 4:
        m_maximumSize = value;
        break;
    case 5:
        m_minimumSize = value;
        break;
    }
}

int CHBFontManager::config(int name)
{
    CHBTrace trace(&traceConfig);
    switch (name) {
    case 0:
        return m_4;
    case 1:
        return m_8;
    case 2:
        return m_12;
    case 3:
        return m_16;
    case 4:
        return m_maximumSize;
    case 5:
        return m_minimumSize;
    }
    trace.warning(s_getConfig);
    return 0;
}

CHBFontProvider *CHBFontManager::createProvider(int type)
{
    CHBFontProvider *provider = 0;
    CHBTrace trace(&traceProvider);
    switch (type) {
    case 0:
        provider = new CHBFontFusionProvider;
        break;
    case 1:
        provider = 0;
        break;
    case 2:
        provider = 0;
        break;
    default:
        trace.info(s_unknownProvider);
        break;
    }
    return provider;
}

int CHBFontManager::findFont(CHBString fileName, unsigned size, int style)
{
    int found = -1;
    int count = m_fonts.count();
    for (int i = 0; i < count; i++) {
        CHBFont *font = m_fonts[i];
        if (font->m_fileName == fileName && font->m_style == style && font->m_size == size) {
            found = i;
            break;
        }
    }
    return found;
}

int CHBFontManager::drawText(CHBString text, int x, int y, int color, int kerning)
{
    int result = 0;
    CHBTrace trace(&traceDraw);
    if (m_current < 0) {
        trace.warning(s_drawIndex);
        return 0;
    } else {
        if (m_provider)
            result = m_provider->drawText(text, currentFont(), x, y, color, kerning);
        trace.info(s_drawText, text.c_str(), x, y, kerning ? s_yes : s_no, result ? s_true : s_false);
    }
    return result;
}

int CHBFontManager::measureText(CHBString text)
{
    int width = 0;
    CHBTrace trace(&traceMeasure);
    if (m_current < 0) {
        trace.warning(s_measureIndex);
        return 0;
    }
    if (m_provider)
        width = m_provider->measureText(text, currentFont());
    return width;
}

void CHBFontManager::deleteFont(int id)
{
    CHBTrace trace(&traceFont);
    int count = m_fonts.count();
    if (id < 0)
        trace.warning(s_wrongId, id);
    if (m_provider) {
        for (int i = 0; i < count; i++) {
            if (m_fonts[i]->m_id == id) {
                if (m_fonts[i]->m_references > 1)
                    m_fonts[i]->m_references--;
                else {
                    if (!m_provider->deleteFont(font(i)))
                        trace.info(s_deleteFailed);
                    delete m_fonts[i];
                    m_fonts.remove(i, i);
                    if (m_current > i)
                        m_current--;
                    else if (isCurrent(i)) {
                        m_current = 0;
                        if (!m_provider->changeFont(font(0)))
                            trace.info(s_changeFailed);
                        m_currentId = currentFont()->m_id;
                    }
                }
                trace.info(s_deleted, id);
                break;
            }
        }
    } else
        trace.error(s_deleteNoProvider);
}

int CHBFontManager::selectFont(int id)
{
    int selected = 0;
    CHBTrace trace(&traceSelect);
    int count = m_fonts.count();
    if (m_provider) {
        if (id == m_currentId)
            return 1;
        for (int i = 0; i < count; i++) {
            CHBFont *font = m_fonts[i];
            if (font->m_id == id) {
                m_current = i;
                m_currentId = font->m_id;
                selected = 1;
                if (!m_provider->changeFont(font))
                    trace.info(s_selectFailed);
                break;
            }
        }
    } else
        trace.error(s_selectNoProvider);
    return selected;
}

int CHBFontManager::startProvider(int type)
{
    CHBTrace trace(&traceStart);
    int i;
    if (m_provider) {
        for (i = 0; i < m_fonts.count(); i++)
            m_provider->deleteFont(font(i));
        m_provider->stop();
        delete m_provider;
    }
    m_provider = createProvider(type);
    if (m_provider) {
        if (!m_provider->start(this))
            trace.warning(s_startFailed);
        int count = m_fonts.count();
        if (count)
            for (i = 0; i < count; i++)
                if (!m_provider->createFont(font(i)->m_fileName, font(i)))
                    trace.warning(s_createError);
    } else
        trace.error(s_notCreated);
    return 1;
}

int CHBFontManager::unregisterFamily(CHBString &family)
{
    int removed = 0;
    CHBTrace trace(&traceFamily);
    toLower(family);
    int index = m_familyNames.indexOf(family);
    if (index != -1) {
        m_familyNames.remove(index, index);
        delete m_families[index];
        m_families.remove(index, index);
        removed = 1;
        trace.info(s_unregistered, family.c_str());
    } else
        trace.info(s_unregisterNotFound, family.c_str());
    return removed;
}

int CHBFontManager::resetStyle(CHBString &family, int style)
{
    CHBTrace trace(&traceStyle);
    toLower(family);
    int index = m_familyNames.indexOf(family);
    CHBFontFamily *entry;
    if (index != -1) {
        entry = m_families[index];
        index = entry->m_styles.indexOf(style);
        if (index != -1) {
            if (entry->m_styles[index] == 0) {
                trace.warning(s_normalStyle);
                return 0;
            }
        } else {
            trace.warning(s_noStyle);
            return 0;
        }
    } else {
        trace.warning(s_resetNotRegistered, family.c_str());
        return 0;
    }
    entry->m_styles.remove(index, index);
    entry->m_fileNames.remove(index, index);
    return 1;
}

CHBFontManager::~CHBFontManager()
{
    if (m_provider) {
        while (m_fonts.count()) {
            CHBFont *font = m_fonts.first();
            m_fonts.removeFirst();
            m_provider->deleteFont(font);
            delete font;
        }
        m_provider->stop();
        delete m_provider;
        m_provider = 0;
    }
    m_familyNames.clear();
    while (m_families.count()) {
        CHBFontFamily *family = m_families.first();
        m_families.removeFirst();
        delete family;
    }
    delete m_observer;
}

int CHBFontManager::replaceStyle(CHBString family, CHBString fileName, int style)
{
    CHBTrace trace(&traceStyle);
    toLower(family);
    int index = m_familyNames.indexOf(family);
    if (index != -1) {
        CHBFontFamily *entry = m_families[index];
        CFontStringList &fileNames = entry->m_fileNames;
        index = entry->m_styles.indexOf(style);
        if (index != -1) {
            entry->m_styles[index] = style;
            fileNames[index] = fileName;
        } else {
            entry->m_styles.append(style);
            fileNames.append(fileName);
        }
    } else {
        trace.warning(s_replaceNotRegistered, family.c_str());
        return 0;
    }
    return 1;
}

int CHBFontManager::createFont(CHBString families, unsigned size, int style)
{
    int id = -1;
    CHBTrace trace(&traceFont);
    CHBString fileName;
    CHBString family;
    CFontStringList names;
    CHBStringIterator from = families.begin();
    CHBStringIterator end = families.end();
    CHBStringIterator to = from;
    if (m_provider && m_familyNames.count()) {
        if (size < m_minimumSize)
            size = m_minimumSize;
        if (size > m_maximumSize)
            size = m_maximumSize;
        toLower(families);
        trace.info(s_creating, families.c_str());
        while (from != end) {
            to = families.find(CHBString(s_comma), from);
            if (to == end) {
                family = families.mid(from).trim();
                replaceAll(family, CHBString(s_quote), CHBString(s_empty));
                replaceAll(family, CHBString(s_apostrophe), CHBString(s_empty));
                names.append(family);
                break;
            }
            family = families.mid(from, to - from).trim();
            replaceAll(family, CHBString(s_quote), CHBString(s_empty));
            replaceAll(family, CHBString(s_apostrophe), CHBString(s_empty));
            names.append(family);
            from = to + 1;
        }
        int index;
        for (int i = 0; i < names.count(); i++) {
            index = m_familyNames.indexOf(names[i]);
            if (index != -1)
                goto found;
        }
        index = 0;
    found:
        CHBFontFamily *entry = m_families[index];
        int position = entry->m_styles.indexOf(style);
        if (position != -1)
            style = 0;
        else {
            position = entry->m_styles.indexOf(0);
            if (position == -1)
                position = 0;
        }
        fileName = entry->m_fileNames[position];
        int known = findFont(fileName, size, style);
        if (known == -1) {
            CHBFont *font = new CHBFont;
            font->m_id = m_nextId;
            font->m_references = 1;
            font->m_fileName = fileName;
            font->m_size = size;
            font->m_style = style;
            if (m_provider->createFont(fileName, font)) {
                m_fonts.add(font);
                m_current = m_fonts.count() - 1;
                id = font->m_id;
                m_currentId = id;
                m_nextId++;
            } else {
                trace.error(s_createFailed);
                delete font;
                id = -1;
            }
        } else {
            m_current = known;
            m_fonts[known]->m_references++;
            id = m_fonts[known]->m_id;
            m_currentId = id;
            m_provider->changeFont(font(known));
        }
    }
    return id;
}

int CHBFontManager::registerFamily(CHBString &family, const CHBString &fileName, int style)
{
    CHBTrace trace(&traceFamily);
    toLower(family);
    if (m_familyNames.indexOf(family) == -1) {
        CHBFontFamily *entry = new CHBFontFamily;
        if (!entry) {
            trace.error(s_memory);
            return 0;
        }
        if (style)
            trace.warning(s_normalFirst, family.c_str());
        m_familyNames.append(family);
        m_families.add(entry);
        entry->m_fileNames.append(fileName);
        entry->m_styles.append(style);
    } else if (!replaceStyle(family, fileName, style))
        trace.info(s_replaceFailed);
    return 1;
}
