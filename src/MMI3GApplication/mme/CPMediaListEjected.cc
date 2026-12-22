/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 _ZN8CVariantC1Ev=0x08328cc4 _ZN8CVariantD1Ev=0x08305d40 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo ejectedInfo __asm__("d_09cf778c");
extern const char msgNoMsid[] __asm__("s_095e6124");
extern const char msgRemoved[] __asm__("s_095e6168");
extern const char emptyName[] __asm__("s_095e5d6c");
extern const char msgNoSourceId[] __asm__("s_095e61b8");

struct CPMedia {
    long long m_msid;
    long long m_fid;
    int m_type;
    CHBString m_name;
    CHBString m_path;
    int m_flags;
    int m_slotFlags;
    int m_slottype;
    int m_storage;
    int m_mediatype;
    int m_controller;
    int m_52;
};

class CPMediaEntries {
public:
    int count() const { return m_count; }
    CPMedia &operator[](int index) __asm__("FUN_0876e604");

private:
    int m_count;
    int m_4[115];
};

class CVariant {
public:
    CVariant();
    ~CVariant();
    CVariant &operator=(const CVariant &value) __asm__("FUN_0832900c");
    long long toLongLong() const __asm__("FUN_0832914c");

private:
    char m_0[8];
};

class CMediaRow {
public:
    CMediaRow();
    ~CMediaRow();
    CVariant get(int column) const __asm__("FUN_08f5b5a8");

private:
    char m_0[12];
};

struct CQueryStatus {
    char m_0[4];
    CQueryStatus(const CQueryStatus &);
};

struct CQueryResult {
    int m_error;
    int isFailed() const { return m_error != 0; }
};

class CMediaResultSet {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual unsigned count();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual CQueryStatus row(unsigned index, CMediaRow &row);
};

class CPMediaList {
public:
    void onMediumEjected(const CQueryResult &result, CMediaResultSet &rows) __asm__("FUN_0876e7cc");

private:
    void notify(unsigned property) __asm__("FUN_0918cf44");

    int m_0[27];
    CPMediaEntries m_108;
};

void CPMediaList::onMediumEjected(const CQueryResult &result, CMediaResultSet &rows)
{
    CHBTrace trace(&ejectedInfo);
    if (result.isFailed() == 1) {
        trace.error(msgNoMsid, result.m_error);
        return;
    }
    if (rows.count()) {
        CMediaRow row;
        CVariant value;
        rows.row(0, row);
        value = row.get(0);
        long long fid = value.toLongLong();
        if (fid != 0) {
            for (int i = 0; i < m_108.count(); i++) {
                CPMedia &media = m_108[i];
                if (media.m_fid == fid && media.m_mediatype != 2) {
                    trace.info(msgRemoved, fid);
                    media.m_controller = 4;
                    media.m_slotFlags = 0;
                    media.m_52 = 0;
                    media.m_fid = 0;
                    media.m_type = 10;
                    media.m_flags = 0;
                    media.m_path = emptyName;
                    notify(0xc0000000);
                    break;
                }
            }
        }
    } else {
        trace.warning(msgNoSourceId);
    }
}
