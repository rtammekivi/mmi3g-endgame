/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo traceRequestDvd __asm__("d_09cdaddc");
extern const CHBTraceInfo traceUpdateDvd __asm__("d_09cdadc4");
extern const CHBTraceInfo traceNotifyError __asm__("d_09cdadb8");
extern const char msgDefaultLanguage[] __asm__("s_095024c0");
extern const char msgParentalLevel[] __asm__("s_09502550");
extern const char msgSetChapterInTitle[] __asm__("s_095025ac");
extern const char msgGetRegionCode[] __asm__("s_095025e8");
extern const char msgUpdateDefaultLanguage[] __asm__("s_0950275c");
extern const char msgUpdateParentalMode[] __asm__("s_09502780");
extern const char msgError[] __asm__("s_095028bc");
const char *dvdErrorTypeName(int type) __asm__("FUN_08f73d40");
const char *dvdErrorReasonName(int reason) __asm__("FUN_08f73db0");

struct CDvdLanguage {
    char m_c[2];
};

struct CDvdParentalMode {
    int m_level;
    char m_country[2];
};

class CGMmeDvdImpl {
public:
    void setDefaultLanguage(const CDvdLanguage &lang) __asm__("FUN_083f2f54");
    void setParentalLevel(const int &level, const CDvdLanguage &country) __asm__("FUN_083f3118");
    void setChapterInTitle(const int &title, const int &chapter) __asm__("FUN_083f3340");
    void getRegionCode(const unsigned long long &msid) __asm__("FUN_083f33d8");
};

class CGMmeDvdIf {
public:
    void requestDefaultLanguage(const CDvdLanguage &lang) __asm__("FUN_083f4414");
    void requestParentalLevel(const int &level, const CDvdLanguage &country) __asm__("FUN_083f45ac");
    void requestSetChapterInTitle(const int &title, const int &chapter) __asm__("FUN_083f4698");
    void requestGetRegionCode(const unsigned long long &msid) __asm__("FUN_083f470c");
    void updateDefaultLanguage(const CDvdLanguage &lang) __asm__("FUN_083f49fc");
    void updateParentalMode(const CDvdParentalMode &mode) __asm__("FUN_083f4a64");
    void notifyError(const int &type, const int &reason, const unsigned long long &data) __asm__("FUN_083f4dbc");

    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void onDefaultLanguage(const CDvdLanguage &lang);
    virtual void onParentalMode(const CDvdParentalMode &mode);
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void onNotifyError(const int &type, const int &reason, const unsigned long long &data);

private:
    char m_pad4[0x144 - 4];
    CGMmeDvdImpl *m_impl;
    CHBString m_name;
};

void CGMmeDvdIf::requestDefaultLanguage(const CDvdLanguage &lang)
{
    CHBTrace trace(&traceRequestDvd);
    trace.info(msgDefaultLanguage, m_name.c_str(), lang.m_c[0], lang.m_c[1]);
    m_impl->setDefaultLanguage(lang);
}

void CGMmeDvdIf::requestParentalLevel(const int &level, const CDvdLanguage &country)
{
    CHBTrace trace(&traceRequestDvd);
    trace.info(msgParentalLevel, m_name.c_str(), level, country.m_c[0], country.m_c[1]);
    m_impl->setParentalLevel(level, country);
}

void CGMmeDvdIf::requestSetChapterInTitle(const int &title, const int &chapter)
{
    CHBTrace trace(&traceRequestDvd);
    trace.info(msgSetChapterInTitle, m_name.c_str(), title, chapter);
    m_impl->setChapterInTitle(title, chapter);
}

void CGMmeDvdIf::requestGetRegionCode(const unsigned long long &msid)
{
    CHBTrace trace(&traceRequestDvd);
    trace.info(msgGetRegionCode, m_name.c_str(), msid);
    m_impl->getRegionCode(msid);
}

void CGMmeDvdIf::updateDefaultLanguage(const CDvdLanguage &lang)
{
    CHBTrace trace(&traceUpdateDvd);
    trace.info(msgUpdateDefaultLanguage, m_name.c_str(), lang.m_c[0], lang.m_c[1]);
    onDefaultLanguage(lang);
}

void CGMmeDvdIf::updateParentalMode(const CDvdParentalMode &mode)
{
    CHBTrace trace(&traceUpdateDvd);
    trace.info(msgUpdateParentalMode, m_name.c_str(), mode.m_level, mode.m_country[0], mode.m_country[1]);
    onParentalMode(mode);
}

void CGMmeDvdIf::notifyError(const int &type, const int &reason, const unsigned long long &data)
{
    CHBTrace trace(&traceNotifyError);
    trace.warning(msgError, m_name.c_str(), dvdErrorTypeName(type), dvdErrorReasonName(reason), data);
    onNotifyError(type, reason, data);
}
