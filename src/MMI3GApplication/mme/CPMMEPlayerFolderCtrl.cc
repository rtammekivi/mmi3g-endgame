/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ex=0x08328da4 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN14CDmsStringListC1Ev=0x080642b0 _ZN14CDmsStringListD1Ev=0x0804d4b0 */
#include "CHBTrace.h"
#include "CDMSFacade.h"
#include "CPMediaSubCtrl.h"

extern const CHBTraceInfo traceSelectDetailInfo __asm__("d_09cfa0b4");
extern const CHBTraceInfo traceRequestDetailInfo __asm__("d_09cf9e20");
extern const CHBString tableNowplaying __asm__("d_09d76a5c");
extern const char sqlNowplaying[] __asm__("s_0961124c");
extern const char msgNoDmsFacade[] __asm__("s_096104e4");
extern const char msgStopDetailInfo[] __asm__("s_096112e0");
extern const char msgSameEntryID[] __asm__("s_0961131c");

class CHBVariant64 {
public:
    CHBVariant64(long long v);
    ~CHBVariant64();

private:
    int m_0;
    int m_4;
};

class CPMMEPlayerFolderCtrl {
public:
    void stopQuery(int *cookie) __asm__("FUN_0879cea0");
    void selectDetailInfo(const long long &entryID) __asm__("FUN_087bcb04");
    void requestDetailInfo(const long long &entryID) __asm__("FUN_087bcbf8");

    char m_pad0[0x37c];
    struct {
        int m_pad[7];
        long long m_entryID;
    } m_37c;
    char m_pad3a0[0x408 - 0x3a0];
    CDMSFacade *m_dmsFacade;
    CPMediaPlayerResponses *m_responses;
    char m_pad410[0x47c - 0x410];
    struct {
        int m_0;
        int m_4;
        int m_8;
        int m_detailCookie;
    } m_47c;
    char m_pad48c[0x644 - 0x48c];
    CPMediaTrackInfo m_detailInfo;
};

void CPMMEPlayerFolderCtrl::selectDetailInfo(const long long &entryID)
{
    CHBTrace trace(&traceSelectDetailInfo);
    if (m_47c.m_detailCookie == 0) {
        CHBVariant64 v(entryID);
        CHBString query(sqlNowplaying);
        CDmsStringList deps;
        deps.append(tableNowplaying);
        if (m_dmsFacade != 0)
            m_47c.m_detailCookie = m_dmsFacade->selectQuery((char *)this + 4, query, 0, -1, deps, 0, 0, -1);
        else
            trace.error(msgNoDmsFacade);
    }
}

void CPMMEPlayerFolderCtrl::requestDetailInfo(const long long &entryID)
{
    CHBTrace trace(&traceRequestDetailInfo);
    if (m_37c.m_entryID != entryID) {
        if (m_47c.m_detailCookie != 0) {
            trace.info(msgStopDetailInfo, m_37c.m_entryID, entryID);
            stopQuery(&m_47c.m_detailCookie);
        }
        m_37c.m_entryID = entryID;
        long long id = entryID;
        selectDetailInfo(id);
    } else {
        trace.info(msgSameEntryID);
        m_responses->responseTrackInfo(m_detailInfo);
    }
}
