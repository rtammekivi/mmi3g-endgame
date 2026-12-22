/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 strcasecmp=0x0804a764 */
#include "CProfileManagerPresCtrl.h"

extern const CHBTraceInfo traceResponseReadBuffer __asm__("d_09cffbbc");
extern const char s_0968b1a4[];
extern const char s_0968b1a8[];
extern const char s_0968b1b0[];
extern const char s_0968b1b8[];
extern const char s_0968b1c0[];
extern const char s_0968b1c8[];
extern const char s_0968b1d0[];
extern const char s_0968b1d8[];
extern const char s_0968b1e0[];
extern const char s_0968b1e4[];
extern const char s_0968b388[];
extern const char s_0968b38c[];

extern const CProfileManagerPresCtrl::Callback localeSetCallback __asm__("d_0968b1e8");
extern const CProfileManagerPresCtrl::Callback requestVersionCallback __asm__("d_0968b3b0");
extern const CHBString emptyString __asm__("d_09a6b4c0");
extern "C" int strcasecmp(const char *a, const char *b);

void setSortLanguage(const char *locale) __asm__("FUN_085ca660");

void splitLocale(const CHBString &locale, CHBString &language, CHBString &country)
{
    CHBStringIterator separator = locale.find(s_0968b1a4);
    language = locale.left(separator);
    country = locale.mid(separator + 1);
}

void CProfileManagerPresCtrl::startWithLocale(const CHBString &locale, Callback next)
{
    m_locale = locale;
    if (strcasecmp(s_0968b1a8, m_locale.c_str()) == 0 || strcasecmp(s_0968b1b0, m_locale.c_str()) == 0
        || strcasecmp(s_0968b1b8, m_locale.c_str()) == 0)
        setRegion(2);
    else if (strcasecmp(s_0968b1c0, m_locale.c_str()) == 0 || strcasecmp(s_0968b1c8, m_locale.c_str()) == 0)
        setRegion(4);
    else if (strcasecmp(s_0968b1d0, m_locale.c_str()) == 0 || strcasecmp(s_0968b1d8, m_locale.c_str()) == 0)
        setRegion(3);
    else
        setRegion(1);
    setSortLanguage(m_locale.c_str());
    CHBString language(s_0968b1e0);
    CHBString country(s_0968b1e4);
    if (keyboard() == 1 || keyboard() == 2)
        splitLocale(m_locale, language, country);
    m_afterSetLocale = next;
    CDatabaseStartupClient::setLocale(language, country);
}

void CProfileManagerPresCtrl::setLocale(const CHBString &locale)
{
    startWithLocale(locale, localeSetCallback);
}

void CProfileManagerPresCtrl::responseReadBuffer(int result, long long key, const CPersistenceBuffer &buffer)
{
    CHBTrace trace(&traceResponseReadBuffer);
    int valid = result == 0 && key == 0x20639;
    if (valid) {
        CPersistenceClient::connect(0x80000003, 0);
        CHBString character;
        m_locale = emptyString;
        for (int i = 0; i < buffer.count(); i++) {
            character.format(s_0968b388, buffer[i]);
            m_locale.append(character);
        }
        if (trace.isEnabled(64))
            trace.debug(s_0968b38c, m_locale.c_str());
        startWithLocale(m_locale, requestVersionCallback);
    }
}
