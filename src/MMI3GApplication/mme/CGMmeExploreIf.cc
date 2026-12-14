/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo traceRequestExplore __asm__("d_09cdacd4");
extern const CHBTraceInfo traceResponseExplore __asm__("d_09cdacc8");
extern const char msgExploreStart[] __asm__("s_09501f88");
extern const char msgExploreEnd[] __asm__("s_09501fbc");
extern const char msgExploreEnterFolder[] __asm__("s_09501fe8");
extern const char msgExploreEnterSubFolder[] __asm__("s_09502028");
extern const char msgExploreGetEntries[] __asm__("s_0950206c");
extern const char msgResponseStart[] __asm__("s_095020c4");
extern const char msgResponseEnterFolder[] __asm__("s_09502138");
extern const char msgResponseEnterSubFolder[] __asm__("s_09502184");
extern const char msgResponseGetEntries[] __asm__("s_095021e8");
extern const char msgEntry[] __asm__("s_09502228");
const char *exploreResultName(int result) __asm__("FUN_08f75d40");

struct CExploreEntry {
    int m_index;
    int m_type;
    CHBString m_name;
};

class CExploreEntryList {
public:
    int count() const { return m_count; }
    const CExploreEntry &at(int i) const __asm__("FUN_083f28d0");

private:
    int m_count;
};

class CGMmeExploreImpl {
public:
    void start(const unsigned long long &msid, const CHBString &path, int mode) __asm__("FUN_083f1ae8");
    void end(const int &session) __asm__("FUN_083f17f4");
    void enterFolder(const int &session, const CHBString &path, int mode) __asm__("FUN_083f0de0");
    void enterSubFolder(const int &session, int index, int mode) __asm__("FUN_083f0abc");
    void getEntries(const int &session, const int &start, const int &length, const int &metadata) __asm__("FUN_083f1f2c");
};

class CGMmeExploreIf {
public:
    void requestStart(const unsigned long long &msid, const CHBString &path, const int &mode) __asm__("FUN_083f219c");
    void requestEnd(const int &session) __asm__("FUN_083f221c");
    void requestEnterFolder(const int &session, const CHBString &path, const int &mode) __asm__("FUN_083f227c");
    void requestEnterSubFolder(const int &session, const int &index, const int &mode) __asm__("FUN_083f22f8");
    void requestGetEntries(const int &session, const int &start, const int &length, const int &metadata) __asm__("FUN_083f2370");
    void responseStart(const int &session, const int &entries, const int &result) __asm__("FUN_083f23fc");
    void responseEnterFolder(const int &session, const int &entries, const int &result, const int &mode) __asm__("FUN_083f24fc");
    void responseEnterSubFolder(const int &session, const CHBString &path, const CHBString &name, const int &entries,
                                const int &result, const int &mode) __asm__("FUN_083f2588");
    void responseGetEntries(const int &session, const CExploreEntryList &entries, const int &result) __asm__("FUN_083f2908");

    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void onResponseStart(const int &session, const int &entries, const int &result, const int &mode);
    virtual void vf10();
    virtual void onResponseEnterFolder(const int &session, const int &entries, const int &result, const int &mode);
    virtual void onResponseEnterSubFolder(const int &session, const CHBString &path, const CHBString &name,
                                          const int &entries, const int &result, const int &mode);
    virtual void onResponseGetEntries(const int &session, const CExploreEntryList &entries, const int &result);

private:
    char m_pad4[108 - 4];
    CGMmeExploreImpl *m_impl;
    CHBString m_name;
};

void CGMmeExploreIf::requestStart(const unsigned long long &msid, const CHBString &path, const int &mode)
{
    CHBTrace trace(&traceRequestExplore);
    trace.info(msgExploreStart, m_name.c_str(), msid, path.c_str());
    m_impl->start(msid, path, mode);
}

void CGMmeExploreIf::requestEnd(const int &session)
{
    CHBTrace trace(&traceRequestExplore);
    trace.info(msgExploreEnd, m_name.c_str(), session);
    m_impl->end(session);
}

void CGMmeExploreIf::requestEnterFolder(const int &session, const CHBString &path, const int &mode)
{
    CHBTrace trace(&traceRequestExplore);
    trace.info(msgExploreEnterFolder, m_name.c_str(), session, path.c_str());
    m_impl->enterFolder(session, path, mode);
}

void CGMmeExploreIf::requestEnterSubFolder(const int &session, const int &index, const int &mode)
{
    CHBTrace trace(&traceRequestExplore);
    trace.info(msgExploreEnterSubFolder, m_name.c_str(), session, index);
    m_impl->enterSubFolder(session, index, mode);
}

void CGMmeExploreIf::requestGetEntries(const int &session, const int &start, const int &length, const int &metadata)
{
    CHBTrace trace(&traceRequestExplore);
    trace.info(msgExploreGetEntries, m_name.c_str(), session, start, length, metadata);
    m_impl->getEntries(session, start, length, metadata);
}

void CGMmeExploreIf::responseStart(const int &session, const int &entries, const int &result)
{
    CHBTrace trace(&traceResponseExplore);
    trace.info(msgResponseStart, m_name.c_str(), session, entries, exploreResultName(result));
    onResponseStart(session, entries, result, 0);
}

void CGMmeExploreIf::responseEnterFolder(const int &session, const int &entries, const int &result, const int &mode)
{
    CHBTrace trace(&traceResponseExplore);
    trace.info(msgResponseEnterFolder, m_name.c_str(), session, entries, exploreResultName(result));
    onResponseEnterFolder(session, entries, result, mode);
}

void CGMmeExploreIf::responseEnterSubFolder(const int &session, const CHBString &path, const CHBString &name,
                                            const int &entries, const int &result, const int &mode)
{
    CHBTrace trace(&traceResponseExplore);
    trace.info(msgResponseEnterSubFolder, m_name.c_str(), session, path.c_str(), name.c_str(), entries,
               exploreResultName(result));
    onResponseEnterSubFolder(session, path, name, entries, result, mode);
}

void CGMmeExploreIf::responseGetEntries(const int &session, const CExploreEntryList &entries, const int &result)
{
    CHBTrace trace(&traceResponseExplore);
    trace.info(msgResponseGetEntries, m_name.c_str(), session, exploreResultName(result));
    if (trace.isEnabled(8)) {
        for (int i = 0; i < entries.count(); i++) {
            const CExploreEntry &e = entries.at(i);
            trace.info(msgEntry, e.m_index, e.m_type, e.m_name.c_str());
        }
    }
    onResponseGetEntries(session, entries, result);
}
