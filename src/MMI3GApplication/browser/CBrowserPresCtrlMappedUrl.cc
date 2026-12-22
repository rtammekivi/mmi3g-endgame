/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 */
#define CHBSTRING_IMPL
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceCurrentLanguage __asm__("d_09cfc680");
extern const char msgNoLanguageSet[] __asm__("s_09652778");
extern const char emptyText[] __asm__("s_096527bc");
extern const CHBTraceInfo traceGetMappedUrl __asm__("d_09cfc668");
extern const char msgGetMappedUrl[] __asm__("s_096527c0");
extern const char msgNoTemplate[] __asm__("s_096527dc");
extern const char templatePrefix[] __asm__("s_09652808");
extern const char keyProtocol[] __asm__("s_09652824");
extern const char keyMountPath[] __asm__("s_09652830");
extern const char keyLanguage[] __asm__("s_0965283c");
extern const char msgCompleteUrl[] __asm__("s_09652848");
extern const char slash[] __asm__("s_09652868");
extern const char msgMapped[] __asm__("s_0965286c");
extern const char *unsetLanguage __asm__("d_09a3ba84");
extern const char *defaultLanguage __asm__("d_09a3ba88");

class CBrowserMedium {
public:
    int isValid() const __asm__("FUN_0881f7a8");
    CHBString defaultLanguage() const __asm__("FUN_0881f7fc");
    int hasLanguage(CHBString language) const __asm__("FUN_08820074");
};

class CBrowserMediaMgr {
public:
    CBrowserMedium *currentMedium() __asm__("FUN_088225c4");
    const char *protocolOfUrl(CHBString url) __asm__("FUN_08820fd0");

private:
    int m_0[33];
};

class CBrowserActivation {
public:
    const char *name() const __asm__("FUN_0881f348");

private:
    int m_0[3];
};

class CBrowserPresCtrl {
public:
    CHBString protocol() __asm__("FUN_088123a0");
    CHBString mountPath() __asm__("FUN_08812188");
    CHBString currentLanguage() __asm__("FUN_08812218");
    CHBString getMappedUrl(const CHBString &url) __asm__("FUN_08812430");

private:
    int m_0[170];
    CHBString m_language;
    CHBString m_mappedBase;
    int m_688[37];
    CHBString m_urlTemplate;
    int m_840[27];
    CBrowserMediaMgr m_mediaMgr;
    CBrowserActivation m_activation;
};

CHBString CBrowserPresCtrl::currentLanguage()
{
    CHBTrace trace(&traceCurrentLanguage);
    if (m_language == unsetLanguage) {
        trace.warning(msgNoLanguageSet);
        if (m_mediaMgr.currentMedium()->isValid())
            return m_mediaMgr.currentMedium()->defaultLanguage();
        else
            return CHBString(defaultLanguage);
    } else {
        if (m_mediaMgr.currentMedium()->hasLanguage(m_language)) {
            return m_language;
        } else {
            CHBString language = m_mediaMgr.currentMedium()->defaultLanguage();
            if (language != emptyText)
                return language;
            else
                return CHBString(defaultLanguage);
        }
    }
}

CHBString CBrowserPresCtrl::getMappedUrl(const CHBString &url)
{
    CHBTrace trace(&traceGetMappedUrl);
    if (trace.isEnabled(64)) {
        const char *name = m_activation.name();
        trace.debug(msgGetMappedUrl, name, url.c_str());
    }
    if (m_urlTemplate.length() == 0) {
        trace.warning(msgNoTemplate);
        return url;
    }
    CHBString mapping = CHBString(templatePrefix) + m_urlTemplate;
    CHBString protocolKey(keyProtocol);
    CHBString mountPathKey(keyMountPath);
    CHBString languageKey(keyLanguage);
    CHBString base(mapping);
    base = base.replaceAll(protocolKey, protocol());
    base = base.replaceAll(mountPathKey, mountPath());
    base = base.replaceAll(languageKey, currentLanguage());
    CHBString path;
    if (url.find(m_mappedBase) == url.begin()) {
        path = url.mid(url.length() - m_mappedBase.length());
    } else {
        if (m_mediaMgr.protocolOfUrl(url)) {
            if (trace.isEnabled(64))
                trace.debug(msgCompleteUrl, url.c_str());
            return url;
        }
        path = url;
    }
    if (base.mid(1) != slash)
        base.append(slash);
    m_mappedBase = base;
    CHBString mapped;
    mapped = base + path;
    if (trace.isEnabled(64))
        trace.debug(msgMapped, mapped.c_str());
    return mapped;
}
