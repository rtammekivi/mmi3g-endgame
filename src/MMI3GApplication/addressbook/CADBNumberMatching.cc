/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: .text.FUN_0888764c=0x0888764c .text.FUN_08887668=0x08887668 .text.FUN_088876ac=0x088876ac .text.FUN_088876f0=0x088876f0 _ZGVZN18CADBNumberMatching22homeProfileDataChangedEvE15selectPhoneData=0x09cff7cc _ZGVZN18CADBNumberMatching23queryForNextPhoneNumberEvE15selectPhoneData=0x09cff7e4 _ZGVZN18CADBNumberMatching23queryForNextPhoneNumberEvE26selectPhoneDataHomeProfile=0x09cff7dc _ZGVZN18CADBNumberMatching23queryForNextPhoneNumberEvE7unknown=0x09cff7d4 _ZN10CHBVariantC1ERK14CHBVariantList=0x08328f10 _ZN10CHBVariantC1Ev=0x08328cc4 _ZN10CHBVariantD1Ev=0x08305d40 _ZN11CStringListD1Ev=0x0804d4b0 _ZN12CPhoneNumberC1Ev=0x09072fbc _ZN12CPhoneNumberD1Ev=0x08887684 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN16CPhoneNumberListD1Ev=0x08887738 _ZN18CADBNumberMatchingD0Ev=0x08887790 _ZN18CADBNumberMatchingD1Ev=0x08887800 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN23CHBDmsSqlClientListenerD2Ev=0x08f5b1f4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZTV18CADBNumberMatching=0x0968484c _ZZN18CADBNumberMatching22homeProfileDataChangedEvE15selectPhoneData=0x09cff810 _ZZN18CADBNumberMatching23queryForNextPhoneNumberEvE15selectPhoneData=0x09cff7ec _ZZN18CADBNumberMatching23queryForNextPhoneNumberEvE26selectPhoneDataHomeProfile=0x09cff7f0 _ZZN18CADBNumberMatching23queryForNextPhoneNumberEvE7unknown=0x09cff7f4 _ZdlPv=0x0807e414 _Znwj=0x0807e738 __tcf_0=0x0888764c __tcf_1=0x08887668 __tcf_2=0x088876ac __tcf_3=0x088876f0 atexit=0x0804bfac */
#pragma interface

#include "CHBTrace.h"
#include "CAddressbookQueries.h"

extern const CHBTraceInfo traceCADBNumberMatchingQueryForNextPhoneNumber __asm__("d_09cff7a8");
extern const CHBTraceInfo traceResolvePhoneNumbers __asm__("d_09cff7b4");
extern const char s_096848e0[];
extern const char s_096848e4[];
extern const char s_096848e8[];
extern const char s_096848fc[];
extern const char s_096848b0[];
extern const char s_096848c4[];

class CPhoneNumber {
public:
    CPhoneNumber();
    ~CPhoneNumber();
    CPhoneNumber &operator=(const CPhoneNumber &other) __asm__("FUN_0888794c");

private:
    long long m_id;
    int m_type;
    CHBString m_name;
    int m_16;
    CHBString m_number;
    int m_24;
};

class CPhoneNumberList {
public:
    ~CPhoneNumberList();
    void append(const CPhoneNumber &number) __asm__("FUN_08887d0c");
    void clear() __asm__("FUN_08887b64");

private:
    int m_count;
    int m_capacity;
    CPhoneNumber *m_items;
    CPhoneNumber m_default;
};

class CStringList {
public:
    ~CStringList();
    int count() const { return m_count; }
    const CHBString &operator[](int index) const __asm__("FUN_080643b4");
    const CHBString &at(int index) const __asm__("FUN_0806c590");
    void append(const CHBString &value) __asm__("FUN_08064d54");
    void clear() __asm__("FUN_0806e1c4");
    void remove(int from, int to) __asm__("FUN_080b4860");

private:
    int m_count;
    int m_4[3];
};

struct SHomeProfiles {
    enum { Valid = 2 };

    const int &getHome(int &state) const
    {
        state = m_homeState;
        return m_home;
    }
    const int &getActive(int &state) const
    {
        state = m_activeState;
        return m_active;
    }

    char m_0[100];
    int m_home;
    int m_active;
    char m_108[68];
    int m_homeState;
    int m_activeState;
};

class CProfileClient {
public:
    const SHomeProfiles *profiles() const { return m_profiles; }

private:
    int m_0[5];
    SHomeProfiles *m_profiles;
};

class CAddressbookPresCtrl {
public:
    const CProfileClient &profileClient() const { return m_profileClient; }
    void finalizeResolvePhoneNumbersResult(const CPhoneNumberList &numbers, const int &error) __asm__("FUN_0887e788");

private:
    char m_0[276];
    CProfileClient m_profileClient;
};

unsigned phoneNumberHash(const char *number) __asm__("FUN_085caabc");
bool readPhoneNumber(CHBDmsSqlView *view, CPhoneNumber &number) __asm__("FUN_0887cd40");

class CADBNumberMatching : public CHBDmsSqlClientListener {
public:
    virtual ~CADBNumberMatching();
    void resolvePhoneNumbers(const CStringList &numbers) __asm__("FUN_08888174");

private:
    unsigned wildcards(const unsigned &hash) __asm__("FUN_088876c8");
    void queryForNextPhoneNumber() __asm__("FUN_08887d28");
    void phoneDataChanged() __asm__("FUN_08887fa8");
    void homeProfileDataChanged() __asm__("FUN_0888803c");

    CHBDmsSqlClient *m_dms;
    CAddressbookPresCtrl *m_presCtrl;
    CStringList m_numbers;
    CHBDmsSqlView *m_view;
    CHBDmsSqlView *m_homeProfileView;
    CPhoneNumberList m_results;
    int m_homeProfile;
    CHBVariant *m_arguments;
};

unsigned CADBNumberMatching::wildcards(const unsigned &hash)
{
    unsigned digit = 15;
    unsigned result = 0;
    for (int i = 0; i < 7; i++) {
        if ((digit & hash) != digit)
            result |= digit;
        digit <<= 4;
    }
    return result;
}

CADBNumberMatching::~CADBNumberMatching()
{
    if (m_dms) {
        m_dms->disconnect(0, 0);
        m_dms = 0;
    }
    releaseView(m_view);
    releaseView(m_homeProfileView);
}

CPhoneNumber &CPhoneNumber::operator=(const CPhoneNumber &other)
{
    m_id = other.m_id;
    m_type = other.m_type;
    m_name = other.m_name;
    m_16 = other.m_16;
    m_number = other.m_number;
    m_24 = other.m_24;
    return *this;
}

void CADBNumberMatching::queryForNextPhoneNumber()
{
    CHBTrace trace(&traceCADBNumberMatchingQueryForNextPhoneNumber);
    static const CHBString selectPhoneData(s_096848b0);
    static const CHBString selectPhoneDataHomeProfile(s_096848c4);
    static const CPhoneNumber unknown;
    if (m_numbers.count() == 0) {
        m_presCtrl->finalizeResolvePhoneNumbersResult(m_results, 0);
    } else {
        CHBString number(m_numbers[0]);
        unsigned hash = phoneNumberHash(number.c_str());
        if (hash == 0xfffffff) {
            m_results.append(unknown);
            m_numbers.remove(0, 0);
            queryForNextPhoneNumber();
        } else {
            CHBVariantListBuilder builder(8, 1);
            CHBVariant value;
            unsigned mask = wildcards(hash);
            value = hash & 0xfffff;
            builder.add(value);
            value = mask;
            builder.add(value);
            value = hash;
            builder.add(value);
            value = mask;
            builder.add(value);
            delete m_arguments;
            m_arguments = new CHBVariant(builder.list());
            if (m_homeProfile)
                m_homeProfileView = m_dms->createView(this, selectPhoneDataHomeProfile, 0, -1, 0, 0, m_arguments, -1);
            else
                m_view = m_dms->createView(this, selectPhoneData, 0, -1, 0, 0, m_arguments, -1);
        }
    }
}

void CADBNumberMatching::phoneDataChanged()
{
    CPhoneNumber number;
    if (m_view->state() != 2) {
        m_view->release();
        m_view = 0;
        return;
    }
    readPhoneNumber(m_view, number);
    m_results.append(number);
    m_view->release();
    m_view = 0;
    m_numbers.remove(0, 0);
    queryForNextPhoneNumber();
}

void CADBNumberMatching::homeProfileDataChanged()
{
    static const CHBString selectPhoneData(s_096848b0);
    CPhoneNumber number;
    if (m_homeProfileView->state() != 2) {
        m_homeProfileView->release();
        m_homeProfileView = 0;
        return;
    }
    bool found = readPhoneNumber(m_homeProfileView, number);
    m_homeProfileView->release();
    m_homeProfileView = 0;
    if (m_homeProfile && !found) {
        if (m_arguments)
            m_view = m_dms->createView(this, selectPhoneData, 0, -1, 0, 0, m_arguments, -1);
    } else {
        m_results.append(number);
        m_numbers.remove(0, 0);
        queryForNextPhoneNumber();
    }
}

void CADBNumberMatching::resolvePhoneNumbers(const CStringList &numbers)
{
    CHBTrace trace(&traceResolvePhoneNumbers);
    const CProfileClient &client = m_presCtrl->profileClient();
    int state;
    int home = client.profiles()->getHome(state);
    m_homeProfile = 1;
    if (state == SHomeProfiles::Valid) {
        int active = client.profiles()->getActive(state);
        if (state == SHomeProfiles::Valid)
            m_homeProfile = home != active;
    }
    trace.info(s_096848e8, m_homeProfile ? s_096848e0 : s_096848e4);
    m_numbers.clear();
    m_results.clear();
    if (trace.isEnabled(64))
        trace.debug(s_096848fc, numbers.count());
    for (int i = 0; i < numbers.count(); i++)
        m_numbers.append(numbers.at(i));
    queryForNextPhoneNumber();
}
