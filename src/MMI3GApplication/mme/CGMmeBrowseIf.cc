/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo traceRequestBrowse __asm__("d_09cdae64");
extern const CHBTraceInfo traceUpdateBrowse __asm__("d_09cdae58");
extern const CHBTraceInfo traceNotifyError __asm__("d_09cdae4c");
extern const char msgBrowseStart[] __asm__("s_09502c70");
extern const char msgBrowseEnter[] __asm__("s_09502cbc");
extern const char msgBrowseMediaStoreId[] __asm__("s_09502d30");
extern const char msgCurrentBrowseId[] __asm__("s_09502d54");
extern const char msgError[] __asm__("s_09502de4");
const char *errorTypeName(int type) __asm__("FUN_08f73d40");
const char *errorReasonName(int reason) __asm__("FUN_08f73db0");

class CGMmeBrowseImpl {
public:
    void start(const unsigned long long &msid) __asm__("FUN_083f5708");
    void enter(const unsigned long long &bid) __asm__("FUN_083f59a8");
};

class CGMmeBrowseIf {
public:
    void requestStart(const unsigned long long &msid) __asm__("FUN_083f5d70");
    void requestEnter(const unsigned long long &bid) __asm__("FUN_083f5e34");
    void updateMediaStoreId(const unsigned long long &msid) __asm__("FUN_083f5f5c");
    void updateCurrentBrowseId(const unsigned long long &bid) __asm__("FUN_083f5fc4");
    void notifyError(const int &type, const int &reason, const unsigned long long &data) __asm__("FUN_083f6140");

    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void onMediaStoreId(const unsigned long long &msid);
    virtual void onCurrentBrowseId(const unsigned long long &bid);
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void onNotifyError(const int &type, const int &reason, const unsigned long long &data);

private:
    char m_pad4[0x8c - 4];
    CGMmeBrowseImpl *m_impl;
    CHBString m_name;
};

void CGMmeBrowseIf::requestStart(const unsigned long long &msid)
{
    CHBTrace trace(&traceRequestBrowse);
    trace.info(msgBrowseStart, m_name.c_str(), msid);
    m_impl->start(msid);
}

void CGMmeBrowseIf::requestEnter(const unsigned long long &bid)
{
    CHBTrace trace(&traceRequestBrowse);
    trace.info(msgBrowseEnter, m_name.c_str(), bid);
    m_impl->enter(bid);
}

void CGMmeBrowseIf::updateMediaStoreId(const unsigned long long &msid)
{
    CHBTrace trace(&traceUpdateBrowse);
    trace.info(msgBrowseMediaStoreId, m_name.c_str(), msid);
    onMediaStoreId(msid);
}

void CGMmeBrowseIf::updateCurrentBrowseId(const unsigned long long &bid)
{
    CHBTrace trace(&traceUpdateBrowse);
    trace.info(msgCurrentBrowseId, m_name.c_str(), bid);
    onCurrentBrowseId(bid);
}

void CGMmeBrowseIf::notifyError(const int &type, const int &reason, const unsigned long long &data)
{
    CHBTrace trace(&traceNotifyError);
    trace.warning(msgError, m_name.c_str(), errorTypeName(type), errorReasonName(reason), data);
    onNotifyError(type, reason, data);
}
