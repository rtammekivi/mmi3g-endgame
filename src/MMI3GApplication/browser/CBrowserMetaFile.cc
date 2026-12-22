/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKcj=0x08078018 _ZN9CHBStringD1Ev=0x08077774 _ZN16SBrowserLanguageC1Ev=0x0881f644 _Znwj=0x0807e738 memset=0x0804b7cc fgets=0x080497a4 strlen=0x0804cc08 */
#define CHBSTRING_SIZED_CTOR
#include "CBrowserMediaMgr.h"

extern "C" {
void *memset(void *, int, unsigned);
unsigned strlen(const char *);
char *fgets(char *, int, CFile *);
}

const CHBString &trim(CHBString &text) __asm__("FUN_08078b58");
CHBString leftOf(const CHBString &text, const CHBStringIterator &to) __asm__("FUN_080792ec");

extern const CHBTraceInfo traceReadMetaFile __asm__("d_09cfc894");
extern const char textEmpty[] __asm__("d_096577f8");
extern const char textComment[] __asm__("d_09657870");
extern const char textEqual[] __asm__("d_09657874");
extern const char textDefaultLanguage[] __asm__("s_09657878");
extern const char textVersion[] __asm__("s_09657888");
extern const char textLabel[] __asm__("s_09657894");
extern const char textUrl[] __asm__("s_0965789c");
extern const char textDot[] __asm__("d_09657918");
extern const char msgSetMetaFileData[] __asm__("s_0965785c");
extern const char msgNoManifest[] __asm__("s_096578a4");
extern const char msgLanguageInvalid[] __asm__("s_096578c8");
extern const char msgVersionInvalid[] __asm__("s_096578e4");
extern const char msgNoLines[] __asm__("s_0965791c");
extern const char msgMetaFileInvalid[] __asm__("s_0965792c");

bool CBrowserMedium::readMetaFile(CFile *file)
{
    CHBTrace trace(&traceReadMetaFile);
    trace.info(msgSetMetaFileData);
    bool hasLanguage = false;
    bool hasVersion = false;
    bool hasUrl = false;
    char buffer[256];
    memset(buffer, 0, sizeof(buffer));
    CHBString comment(textComment);
    CHBString equal(textEqual);
    int lineIndex = -1;
    CHBString keyLanguage(textDefaultLanguage);
    CHBString suffixVersion(textVersion);
    CHBString suffixLabel(textLabel);
    CHBString suffixUrl(textUrl);
    CHBString defaultLanguage(textEmpty);
    if (file == 0) {
        trace.info(msgNoManifest);
        return false;
    }
    while (fgets(buffer, sizeof(buffer), file)) {
        CHBString text(buffer, strlen(buffer));
        SBrowserLanguage *language = 0;
        lineIndex++;
        text = trim(text);
        if (text.find(comment) == text.begin())
            continue;
        if (text.find(comment) != text.end())
            text = leftOf(text, text.find(comment));
        if (text.find(equal) == text.end())
            continue;
        CHBString key = leftOf(text, text.find(equal));
        key = trim(key);
        if (key.length() == 0)
            continue;
        CHBStringIterator position = text.find(equal);
        position++;
        CHBString value = text.mid(position);
        value = trim(value);
        if (keyLanguage == key) {
            if (!value.isEmpty()) {
                m_defaultLanguage = value;
                defaultLanguage = value;
                hasLanguage = true;
                continue;
            } else {
                trace.warning(msgLanguageInvalid);
                defaultLanguage = textEmpty;
                return false;
            }
        }
        if (key.find(defaultLanguage) != key.end()) {
            int index = m_languages.find(defaultLanguage);
            if (index != -1) {
                language = m_languages.at(index);
            } else {
                language = new SBrowserLanguage;
                m_languages.set(defaultLanguage, language);
            }
            if (key == defaultLanguage + suffixVersion) {
                if (value.length() != 0) {
                    language->m_version = value;
                    m_languages.set(defaultLanguage, language);
                    hasVersion = true;
                } else {
                    trace.warning(msgVersionInvalid);
                    return false;
                }
            } else if (key == defaultLanguage + suffixLabel) {
                if (value.length() != 0) {
                    language->m_label = value;
                    m_languages.set(defaultLanguage, language);
                } else {
                    trace.warning(msgLanguageInvalid);
                    return false;
                }
            } else if (key == defaultLanguage + suffixUrl) {
                if (value.length() != 0) {
                    language->m_url = value;
                    m_languages.set(defaultLanguage, language);
                    hasUrl = true;
                } else {
                    trace.warning(msgLanguageInvalid);
                    return false;
                }
            }
            continue;
        }
        if (value.length() != 0) {
            CHBString dot(textDot);
            CHBStringIterator end = key.find(dot);
            CHBString name = leftOf(key, end);
            int index = m_languages.find(name);
            if (index > -1) {
                language = m_languages.at(index);
            } else {
                language = new SBrowserLanguage;
                m_languages.set(name, language);
            }
            if (key == name + suffixVersion) {
                if (value.length() != 0) {
                    language->m_version = value;
                    m_languages.set(name, language);
                }
            } else if (key == name + suffixLabel) {
                if (value.length() != 0) {
                    language->m_label = value;
                    m_languages.set(name, language);
                }
            } else if (key == name + suffixUrl) {
                if (value.length() != 0) {
                    language->m_url = value;
                    m_languages.set(name, language);
                }
            }
        }
    }
    if (lineIndex == -1) {
        trace.warning(msgNoLines);
        return false;
    }
    bool valid = hasLanguage && hasVersion && hasUrl;
    m_metaFileValid = valid;
    if (!valid) {
        trace.warning(msgMetaFileInvalid);
        return false;
    }
    return valid;
}
