/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN14CDmsStringListC1Ev=0x080642b0 _ZN14CDmsStringListD1Ev=0x0804d4b0 _ZN13CHBVariant64SC1Ex=0x08328d38 _ZN13CHBVariant64SD1Ev=0x08305d40 _ZN20CPMediaTrackInfoCopyD1Ev=0x08793954 _ZN15CDmsTransactionC2Ei=0x0879371c _ZN25CPMMEDirectedSyncDetailTrC1EP11CDsyncOwneri=0x087939a8 _ZTV25CPMMEDirectedSyncDetailTr=0x096257e4 _ZN3RowC1Ev=0x08f5b518 _ZN3RowD1Ev=0x08f5b550 _ZN7VariantC1Ev=0x08328cc4 _ZN7VariantD1Ev=0x08305d40 */
#include "CHBTrace.h"
#include "CDMSFacade.h"
#include "CPMediaSubCtrl.h"

extern const CHBTraceInfo traceTrDetailInfo __asm__("d_09cfa3e4");
extern const CHBTraceInfo traceDsyncDetailInfo __asm__("d_09cf8ef0");
extern const CHBTraceInfo traceCdcRequestDetailInfo __asm__("d_09cf9274");
extern const CHBString tableNowplaying __asm__("d_09d76a5c");
extern const char emptyStr[] __asm__("d_09625ad0");
extern const char msgTrAlreadyRunning[] __asm__("s_096261b4");
extern const char sqlTrNowplaying[] __asm__("s_09626204");
extern const char sqlTrNamed[] __asm__("s_09626298");
extern const char msgAlreadyAvail[] __asm__("s_095f9880");
extern const char msgSettingReq[] __asm__("s_095f98c4");
extern const char msgRequesting[] __asm__("s_095f9900");
extern const char msgFacadeZero[] __asm__("s_095f9934");
extern const char msgCdcRequestDetailInfo[] __asm__("s_095fe690");
extern const CHBTraceInfo traceTrResultInfo __asm__("d_09cfa3d8");
extern const char msgTrResultError[] __asm__("s_09625bac");
extern const char msgTrResultFmt[] __asm__("s_09625bf0");
extern const char msgTrResultRow[] __asm__("s_09625bf8");
extern const char msgTrResultEmpty[] __asm__("s_09625c54");
extern const char msgTrResultOther[] __asm__("s_09625b8c");

class CHBVariant64S {
public:
    CHBVariant64S(long long v);
    ~CHBVariant64S();

private:
    int m_0;
    int m_4;
};

struct CDsyncOwner {
    void fixString(CHBString &s) __asm__("FUN_087971cc");

    char m_pad[0x70];
    int m_mode;
};

struct Variant {
    char v[8];
    Variant() __asm__("FUN_08328cc4");
    ~Variant() __asm__("FUN_08305d40");
    Variant &operator=(const Variant &v) __asm__("FUN_0832900c");
    long long toInt64() const __asm__("FUN_083290cc");
    CHBString toString() const __asm__("FUN_08329238");
};

struct Row {
    char r[12];
    Row() __asm__("FUN_08f5b518");
    ~Row() __asm__("FUN_08f5b550");
    Variant get(int col) const __asm__("FUN_08f5b5a8");
};

struct Status {
    int m_code;
    int isError() const { return m_code != 0; }
};

struct RowStatus {
    char s[4];
};

struct ResultSet {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual int count();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual RowStatus row(unsigned i, Row &r);
};

int trackNumber(const long long &v) __asm__("FUN_0879ce0c");

struct CPMediaTrackInfoCopy {
    long long m_id;
    CHBString m_title;
    int m_12;
    CHBString m_artist;
    long long m_20;
    long long m_28;
    CHBString m_36;
    CHBString m_40;
    CHBString m_44;
    CHBString m_48;
    CHBString m_52;
    CHBString m_56;
    CHBString m_60;
    long long m_64;
    long long m_72;
    long long m_80;
    int m_88;

    CPMediaTrackInfoCopy() { m_id = -1; }
    ~CPMediaTrackInfoCopy();
};

class CDmsTransaction {
public:
    CDmsTransaction(int a);
    virtual ~CDmsTransaction();

    char m_pad4[12];
    int m_cookie;
};

class CPMMEDirectedSyncDetailTr : public CDmsTransaction {
public:
    CPMMEDirectedSyncDetailTr(CDsyncOwner *owner, int a);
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
    virtual void vf13();
    virtual void vf14();
    virtual int isBusy();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void finished(int ok);

    void onResult(const Status &status, ResultSet *rs) __asm__("FUN_087cd438");

    void stopQuery() __asm__("FUN_087cce88");
    void setEntryID(const long long &id) __asm__("FUN_08793a40");
    const CPMediaTrackInfoCopy &trackInfo() const __asm__("FUN_08793a56");
    int isPending() const __asm__("FUN_087937b0");
    void start(CDMSFacade *facade) __asm__("FUN_087ce488");

    CDsyncOwner *m_owner;
    long long m_entryID;
    CPMediaTrackInfoCopy m_info;
};

CPMMEDirectedSyncDetailTr::CPMMEDirectedSyncDetailTr(CDsyncOwner *owner, int a)
    : CDmsTransaction(a), m_owner(owner), m_entryID(0)
{
}

void CPMMEDirectedSyncDetailTr::onResult(const Status &status, ResultSet *rs)
{
    CHBTrace trace(&traceTrResultInfo);
    if ((m_cookie == (int)rs) & (rs != 0)) {
        if (status.isError())
            trace.error(msgTrResultError, m_entryID, status.m_code);
        if (rs->count()) {
            Row row;
            Variant v;
            rs->row(0, row);
            v = row.get(0);
            m_info.m_id = v.toInt64();
            v = row.get(1);
            m_info.m_title = v.toString();
            m_owner->fixString(m_info.m_title);
            v = row.get(2);
            m_info.m_artist = v.toString();
            v = row.get(3);
            m_info.m_20 = v.toInt64();
            v = row.get(4);
            m_info.m_36 = v.toString();
            v = row.get(5);
            m_info.m_40 = v.toString();
            v = row.get(6);
            m_info.m_44 = v.toString();
            v = row.get(7);
            m_info.m_48 = v.toString();
            v = row.get(8);
            m_info.m_56.format(msgTrResultFmt, v.toInt64());
            v = row.get(9);
            m_info.m_64 = v.toInt64();
            v = row.get(10);
            m_info.m_72 = v.toInt64();
            v = row.get(11);
            m_info.m_88 = v.toInt64();
            v = row.get(12);
            m_info.m_80 = v.toInt64();
            v = row.get(13);
            m_info.m_60 = v.toString();
            v = row.get(14);
            m_info.m_12 = trackNumber(v.toInt64());
            if (trace.isEnabled(64))
                trace.debug(msgTrResultRow, m_info.m_id, m_entryID, m_info.m_title.c_str(), m_info.m_artist.c_str());
        } else {
            trace.warning(msgTrResultEmpty, m_entryID);
        }
        if (m_entryID == m_info.m_id)
            finished(1);
    } else {
        trace.error(msgTrResultOther);
    }
}

int CPMMEDirectedSyncDetailTr::isPending() const
{
    return m_cookie != 0;
}

void CPMMEDirectedSyncDetailTr::start(CDMSFacade *facade)
{
    CHBTrace trace(&traceTrDetailInfo);
    if (isBusy()) {
        trace.error(msgTrAlreadyRunning);
        return;
    }
    m_info.m_title = emptyStr;
    m_info.m_12 = 0;
    m_info.m_artist = emptyStr;
    m_info.m_28 = 0;
    m_info.m_20 = 0;
    m_info.m_36 = emptyStr;
    m_info.m_40 = emptyStr;
    m_info.m_44 = emptyStr;
    m_info.m_48 = emptyStr;
    m_info.m_52 = emptyStr;
    m_info.m_56 = emptyStr;
    m_info.m_60 = emptyStr;
    m_info.m_64 = 0;
    m_info.m_72 = 0;
    m_info.m_80 = 0;
    m_info.m_88 = 0;
    CHBVariant64S v(m_entryID);
    CHBString query(sqlTrNowplaying);
    CDmsStringList deps;
    deps.append(tableNowplaying);
    if (m_owner->m_mode == 1)
        query = sqlTrNamed;
    ((CPMMEDirectedSyncDetailTr *)&m_cookie)->stopQuery();
    m_cookie = facade->selectQuery(this, query, 0, -1, deps, 0, 0, -1);
}

class CPMMEDirectedSyncCtrl {
public:
    void requestDetailInfo(const long long &entryID) __asm__("FUN_08793fa4");

    char m_pad0[0x40];
    struct {
        CPMediaPlayerResponses *m_responses;
        CDMSFacade *m_dmsFacade;
    } m_40;
    char m_pad48[0xc4 - 0x48];
    int m_mode;
    char m_padc8[0x33c - 0xc8];
    CPMMEDirectedSyncDetailTr m_tr;
};

void CPMMEDirectedSyncCtrl::requestDetailInfo(const long long &entryID)
{
    CHBTrace trace(&traceDsyncDetailInfo);
    if (m_40.m_dmsFacade != 0) {
        if (m_mode == 1) {
            m_tr.setEntryID(entryID);
            m_tr.start(m_40.m_dmsFacade);
        } else {
            CPMediaTrackInfoCopy info = m_tr.trackInfo();
            if (info.m_id == entryID) {
                trace.info(msgAlreadyAvail, info.m_id);
                m_40.m_responses->responseTrackInfo(*(const CPMediaTrackInfo *)&info);
            }
            if (m_tr.isPending()) {
                trace.info(msgSettingReq, entryID);
                m_tr.setEntryID(entryID);
            } else {
                trace.info(msgRequesting, entryID);
                m_tr.setEntryID(entryID);
                m_tr.start(m_40.m_dmsFacade);
            }
        }
    } else {
        trace.error(msgFacadeZero);
    }
}

class CPCDCPlayerPresCtrl {
public:
    void requestDetailInfo(const long long &entryID) __asm__("FUN_0879b078");

    char m_pad0[48];
    CPMMEDirectedSyncCtrl m_directedSyncCtrl;
};

void CPCDCPlayerPresCtrl::requestDetailInfo(const long long &entryID)
{
    CHBTrace trace(&traceCdcRequestDetailInfo);
    trace.info(msgCdcRequestDetailInfo, entryID);
    m_directedSyncCtrl.requestDetailInfo(entryID);
}
