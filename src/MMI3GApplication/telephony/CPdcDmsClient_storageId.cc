/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9THBVectorI23CPhonebookStorageDeviceEixEi=0x0899d804 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN10CHBVariantC1Ev=0x08328cc4 _ZN10CHBVariantC1Ei=0x08328d00 _ZN10CHBVariantC1Ej=0x08328d14 _ZN10CHBVariantC1ERK14CHBVariantList=0x08328f10 _ZN10CHBVariantD1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 */

#include "CPhonebookDownloadCtrl.h"

extern const CHBTraceInfo d_09d07650 __asm__("d_09d07650");
extern const char s_0970adbc[] __asm__("s_0970adbc");
extern const char s_0970ade0[] __asm__("s_0970ade0");
extern const char s_0970adf4[] __asm__("s_0970adf4");
extern const char s_0970ae18[] __asm__("s_0970ae18");
extern const char s_0970ae48[] __asm__("s_0970ae48");
extern const char s_0970ae64[] __asm__("s_0970ae64");
extern const char s_0970ae88[] __asm__("s_0970ae88");
extern const char s_0970aea4[] __asm__("s_0970aea4");
extern const char s_0970aebc[] __asm__("s_0970aebc");
extern const char s_0970aed4[] __asm__("s_0970aed4");
extern const char s_0970aeec[] __asm__("s_0970aeec");

enum {
    TRACE_DEBUG = 64
};

class CHBVariantList {
public:
    ~CHBVariantList();

private:
    int m_0[2];
};

class CHBVariant {
public:
    CHBVariant();
    CHBVariant(int value);
    CHBVariant(unsigned value);
    CHBVariant(const CHBVariantList &list);
    ~CHBVariant();
    CHBVariant &operator=(const CHBVariant &other) __asm__("FUN_0832900c");

private:
    int m_0[2];
};

class CHBVariantListBuilder {
public:
    CHBVariantListBuilder(int capacity, int increment);
    ~CHBVariantListBuilder();
    void clear() __asm__("FUN_087d5d6c");
    CHBVariantListBuilder &add(const CHBVariant &value) __asm__("FUN_0833243c");
    CHBVariantList list() const __asm__("FUN_08334150");

private:
    int m_0[4];
};

class CPdcDmsTransaction {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void execute(const CHBString &query, int flags, const CHBVariant &parameters);
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void start();
};

class CPdcDmsFacade {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual CPdcDmsTransaction *createTransaction(CPdcDmsClient *client, int flags);
};

void CPdcDmsClient::updateDev2StorageID()
{
    CHBTrace trace(&d_09d07650);
    int meStorage = 0;
    int simStorage = 0;
    CHBVariantListBuilder builder(1, 1);
    CHBVariant parameters;
    CPhonebookStorageDeviceList &storages = m_ctrl->getAvailableStorages();
    for (int i = 0; i < storages.count(); i++) {
        if (storages[i].m_storage == STORAGE_ME)
            meStorage = storages[i].m_deviceId;
        if (storages[i].m_storage == STORAGE_SIM)
            simStorage = storages[i].m_deviceId;
    }
    bool started = false;
    if (m_transaction)
        trace.error(s_0970adbc);
    else if (m_facade)
        started = true;
    if (started) {
        trace.info(s_0970ade0);
        m_transaction = m_facade->createTransaction(this, 0);
        if (!m_transaction) {
            trace.error(s_0970adf4);
            started = false;
        }
    } else {
        trace.error(s_0970ae18);
    }
    if (started) {
        CHBString query;
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_0970ae48, m_ctrl->getProfileManager().getStorageId(PROFILE_ME_OLD));
        builder.clear();
        builder.add(CHBVariant(m_ctrl->getProfileManager().getStorageId(PROFILE_ME_OLD)));
        parameters = CHBVariant(builder.list());
        query = s_0970ae64;
        m_transaction->execute(query, 0, parameters);
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_0970ae88, m_ctrl->getProfileManager().getStorageId(PROFILE_SIM_OLD));
        builder.clear();
        builder.add(CHBVariant(m_ctrl->getProfileManager().getStorageId(PROFILE_SIM_OLD)));
        parameters = CHBVariant(builder.list());
        query = s_0970ae64;
        m_transaction->execute(query, 0, parameters);
        if (m_ctrl->getProfileManager().getStorageId(PROFILE_ME_NEW)) {
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(s_0970aea4, m_ctrl->getProfileManager().getStorageId(PROFILE_ME_NEW), meStorage);
            builder.clear();
            builder.add(CHBVariant(meStorage));
            builder.add(CHBVariant(m_ctrl->getProfileManager().getStorageId(PROFILE_ME_NEW)));
            builder.add(CHBVariant(1));
            parameters = CHBVariant(builder.list());
            query = s_0970aebc;
            m_transaction->execute(query, 0, parameters);
        }
        if (m_ctrl->getProfileManager().getStorageId(PROFILE_SIM_NEW)) {
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(s_0970aed4, m_ctrl->getProfileManager().getStorageId(PROFILE_SIM_NEW), simStorage);
            builder.clear();
            builder.add(CHBVariant(simStorage));
            builder.add(CHBVariant(m_ctrl->getProfileManager().getStorageId(PROFILE_SIM_NEW)));
            builder.add(CHBVariant(0));
            parameters = CHBVariant(builder.list());
            query = s_0970aebc;
            m_transaction->execute(query, 0, parameters);
        }
    }
    if (started) {
        trace.info(s_0970aeec);
        m_transaction->start();
    }
}
