/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN21CTelephonyStorageListC1Ev=0x08988890 _ZN21CTelephonyStorageListD1Ev=0x08988d68 _ZN10CDmsVectorC1Eii=0x08334270 _ZN10CDmsVectorD1Ev=0x083341c8 _ZN8CDmsBlobD1Ev=0x083288a0 _ZN10CHBVariantC1Ei=0x08328d00 _ZN10CHBVariantC1ERK8CDmsBlob=0x08328f10 _ZN10CHBVariantD1Ev=0x08305d40 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo queryListsTrace __asm__("d_09d06b04");
extern const char msgQuery[] __asm__("s_096fd7d4");
extern const char msgDownloadInProgress[] __asm__("s_096fd7fc");
extern const char msgReloadTriggered[] __asm__("s_096fd850");
extern const char msgReloadPending[] __asm__("s_096fd880");
extern const char msgNothingLeft[] __asm__("s_096fd8b0");
extern const char msgSimDownload[] __asm__("s_096fd8cc");
extern const char msgExtractSim[] __asm__("s_096fd8dc");
extern const char msgNoPhoneLists[] __asm__("s_096fd8ec");
extern const char msgStartQuery[] __asm__("s_096fd904");
extern const char msgSkipLastDialed[] __asm__("s_096fd934");
extern const char msgSkipSim[] __asm__("s_096fd954");
extern const char msgQueryId[] __asm__("s_096fd968");
extern const char viewPhoneCallLists[] __asm__("s_096fd98c");
extern const char msgSimQuery[] __asm__("s_096fd9a4");
extern const char viewSimCallLists[] __asm__("s_096fd9b4");

struct STelephonyStorage {
    int m_storage;
    int m_id;
};

class CTelephonyStorageList {
public:
    CTelephonyStorageList();
    ~CTelephonyStorageList();
    int count() const { return m_count; }
    STelephonyStorage &operator[](int i) __asm__("FUN_089894a4");
    const STelephonyStorage &operator[](int i) const __asm__("FUN_0898946c");
    int find(const STelephonyStorage &storage) const __asm__("FUN_089889e8");
    void append(const STelephonyStorage &storage) __asm__("FUN_0898af78");
    void resize(int count, const STelephonyStorage &fill) __asm__("FUN_0898b008");
    void clear() { resize(0, STelephonyStorage()); }

private:
    int m_count;
    int m_capacity;
    STelephonyStorage *m_data;
    int m_default[2];
};

class CIntList {
public:
    void append(const int &value) __asm__("FUN_084bf96c");
    void resize(int count, const int &fill) __asm__("FUN_084bf800");
    void clear() { resize(0, int()); }

private:
    int m_0[4];
};

class CDmsBlob {
public:
    ~CDmsBlob();

private:
    int m_0;
};

class CHBVariant {
public:
    CHBVariant(int value);
    CHBVariant(const CDmsBlob &blob);
    ~CHBVariant();

private:
    int m_0[2];
};

class CDmsVector {
public:
    CDmsVector(int size, int growBy);
    ~CDmsVector();
    int append(const CHBVariant &value) __asm__("FUN_0833243c");
    CDmsBlob toBlob() const __asm__("FUN_08334150");

private:
    int m_0[4];
};

class CDmsQueryListener {
public:
    int m_0[2];
};

class CDmsDevCtrl {
public:
    virtual void v0();
    virtual void v1();
    virtual int query(CDmsQueryListener *listener, const CHBString &view, int first, int count, int sort, int filter,
                      const CHBVariant &argument, int timeout);
};

class CTelephonyCallLists {
public:
    void queryMELists(const CTelephonyStorageList &storages, int reload, const CTelephonyStorageList &reloading)
        __asm__("FUN_0898b2c0");

private:
    int m_0[93];
    CDmsQueryListener m_listener;
    int m_380[11];
    CDmsDevCtrl *m_dms;
    int m_queryId;
    int m_432;
    int m_downloadState;
    int m_440;
    CIntList m_queried;
    int m_460[7];
    CTelephonyStorageList m_pendingReloads;
    CTelephonyStorageList m_simStorages;
    int m_reloadPending;
};

void CTelephonyCallLists::queryMELists(const CTelephonyStorageList &storages, int reload,
                                       const CTelephonyStorageList &reloading)
{
    CHBTrace trace(&queryListsTrace);
    if (trace.isEnabled(64))
        trace.debug(msgQuery, storages.count());
    CTelephonyStorageList update;
    int dialedCallsAvailable = 0;
    int simQuery = 0;
    if (!m_dms)
        return;
    if (m_downloadState) {
        trace.warning(msgDownloadInProgress);
        return;
    }
    for (int i = 0; i < storages.count(); i++) {
        if (reload && reloading.find(storages[i]) != -1) {
            trace.info(msgReloadTriggered, storages[i].m_storage);
        } else if (m_reloadPending && m_pendingReloads.find(storages[i]) != -1) {
            trace.info(msgReloadPending, storages[i].m_storage);
        } else {
            update.append(storages[i]);
        }
    }
    if (update.count() == 0) {
        trace.info(msgNothingLeft);
        return;
    }
    if (&storages == &m_simStorages) {
        trace.info(msgSimDownload);
        simQuery = 1;
    } else {
        m_simStorages.clear();
        int onlySim = 1;
        for (int i = 0; i < update.count() && onlySim; i++) {
            if (update[i].m_storage == 15 || update[i].m_storage == 2 || update[i].m_storage == 3
                || update[i].m_storage == 4)
                onlySim = 0;
        }
        if (!onlySim) {
            trace.info(msgExtractSim);
            for (int i = 0; i < update.count(); i++) {
                switch (update[i].m_storage) {
                case 6:
                case 7:
                case 8:
                case 9:
                    m_simStorages.append(update[i]);
                    break;
                }
            }
        } else {
            trace.info(msgNoPhoneLists);
            simQuery = 1;
        }
    }
    trace.info(msgStartQuery);
    m_downloadState = 2;
    m_440 = 0;
    m_queried.clear();
    CDmsVector ids(update.count(), 1);
    int i;
    for (i = 0; i < update.count() && !dialedCallsAvailable; i++) {
        if (update[i].m_storage == 15)
            dialedCallsAvailable = 1;
    }
    for (i = 0; i < update.count(); i++) {
        if (update[i].m_storage == 2 && dialedCallsAvailable) {
            trace.info(msgSkipLastDialed);
        } else if (!simQuery
                   && (update[i].m_storage == 6 || update[i].m_storage == 7 || update[i].m_storage == 8
                       || update[i].m_storage == 9)) {
            trace.info(msgSkipSim, update[i].m_storage);
        } else {
            m_queried.append(update[i].m_storage);
            ids.append(CHBVariant(update[i].m_id));
            trace.info(msgQueryId, update[i].m_id);
        }
    }
    CHBVariant argument(ids.toBlob());
    CHBString view(viewPhoneCallLists);
    if (simQuery) {
        trace.info(msgSimQuery);
        view = CHBString(viewSimCallLists);
        m_simStorages.clear();
    }
    m_queryId = m_dms->query(&m_listener, view, 0, -1, 0, 0, argument, -1);
}
