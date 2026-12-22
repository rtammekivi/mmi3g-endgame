#ifndef CBTHSPHONEBOOK_H
#define CBTHSPHONEBOOK_H

#include "CHBString.h"

class CBthsHmiCtrl;

class CBthsProfileIdList;

class CBthsIntList {
public:
    CBthsIntList();
    CBthsIntList(const CBthsIntList &other);
    CBthsIntList &operator=(const CBthsProfileIdList &other) __asm__("FUN_080d6bd4");
    ~CBthsIntList();
    int count() const { return m_count; }
    void resize(int count, const int &fill) __asm__("FUN_0814b1e0");
    void remove(int first, int last) __asm__("FUN_080dda68");
    void append(const int &value) __asm__("FUN_0806bec8");
    const int &last() const __asm__("FUN_08834b18");
    int indexOf(const int &value) const __asm__("FUN_08073e94");
    const int &operator[](int i) const __asm__("FUN_0806baf8");

    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
};

class CBthsEntryIdList {
public:
    int count() const { return m_count; }
    void resize(int count, const unsigned &fill) __asm__("FUN_0814b1e0");
    void remove(int first, int last) __asm__("FUN_080dda68");
    void append(const unsigned &id) __asm__("FUN_0806bec8");
    const unsigned &operator[](int i) const __asm__("FUN_0806baf8");

    int m_count;
    int m_capacity;
    unsigned *m_data;
    unsigned m_default;
};

class CBthsProfileIdList {
public:
    int count() const { return m_count; }
    int indexOf(const int &value) const __asm__("FUN_08073e94");
    const int &operator[](int i) const __asm__("FUN_080d3950");

    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
};

class CBthsStringList {
public:
    CBthsStringList();
    CBthsStringList(const CBthsStringList &other);
    ~CBthsStringList();
    void clear() __asm__("FUN_0806e1c4");
    int count() const { return m_count; }
    void append(const CHBString &text) __asm__("FUN_08064d54");
    const CHBString &operator[](int i) const __asm__("FUN_080643b4");

    int m_count;
    int m_capacity;
    CHBString *m_data;
    CHBString m_default;
};

class CBthsPinStateList {
public:
    CBthsPinStateList();
    CBthsPinStateList(const CBthsPinStateList &other);
    ~CBthsPinStateList();
    void resize(int count, const int &fill) __asm__("FUN_0883d6c4");
    void append(const int &state) __asm__("FUN_0883d830");

    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
};

struct SProfileSize {
    int m_id;
    int m_size;
};

class CProfileSizeList {
public:
    int count() const { return m_count; }
    const SProfileSize &operator[](int i) const __asm__("FUN_0883c050");

    int m_count;
};

struct SProfileIdentifier {
    int m_id;
    CHBString m_imei;
    CHBString m_imsi;
};

class CProfileIdentifierList {
public:
    int count() const { return m_count; }
    void clear() __asm__("FUN_0883e5e4");
    const SProfileIdentifier &operator[](int i) const __asm__("FUN_0883c018");

    int m_count;
    int m_4[4];
};

class SCategoryList {
public:
    SCategoryList();
    SCategoryList(const SCategoryList &other);
    ~SCategoryList();
    void resize(int count, const int &fill) __asm__("FUN_0883ea24");
    void append(const int &category) __asm__("FUN_0883eb90");

    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
};

class SCategoryLists {
public:
    SCategoryLists();
    ~SCategoryLists();
    void clear() __asm__("FUN_0883ef00");
    void append(const SCategoryList &categories) __asm__("FUN_0883f0a4");
    const SCategoryList &operator[](int i) const __asm__("FUN_0883c088");

    int m_count;
    int m_capacity;
    SCategoryList *m_data;
    int m_default[4];
};

class SEntryIndexList {
public:
    SEntryIndexList(const SEntryIndexList &other);
    ~SEntryIndexList();

    int m_0[4];
};

class SPhoneBookEntry {
public:
    SPhoneBookEntry(const SPhoneBookEntry &other);
    ~SPhoneBookEntry();

    unsigned m_id;
    int m_crc;
    int m_storage;
    CHBString m_lastName;
    CHBString m_firstName;
    int m_14;
    CBthsStringList m_numbers;
    int m_28[4];
    SCategoryLists m_categories;
};

struct SABNumber {
    SABNumber();
    ~SABNumber();

    int m_0[3];
    CHBString m_number;
    int m_category;
};

class SABNumberList {
public:
    int count() const { return m_count; }
    void insert(int index, int count, const SABNumber *numbers) __asm__("FUN_085bec90");
    SABNumber &operator[](int i) __asm__("FUN_085be094");
    const SABNumber &operator[](int i) const __asm__("FUN_085be020");

    int m_count;
    int m_capacity;
    SABNumber *m_data;
    int m_default[5];
};

struct SABName {
    void setLastName(const CHBString &name) __asm__("FUN_085bfb1c");
    void setFirstName(const CHBString &name) __asm__("FUN_085bfb70");

    int m_0;
    CHBString m_lastName;
    CHBString m_8;
    CHBString m_firstName;
    CHBString m_10;
};

class SABEntry {
public:
    SABEntry();
    SABEntry(const SABEntry &other);
    ~SABEntry();
    void clear() __asm__("FUN_085be108");
    unsigned storageType() const __asm__("FUN_085bd462");
    int preferredNumber() const __asm__("FUN_085bd40a");
    void setPreferredNumber(const int &index) __asm__("FUN_085bd3f8");
    int setNumber(const SABNumber &number, const int &index) __asm__("FUN_085be0cc");

    int m_0;
    int m_id[2];
    int m_c;
    CHBString m_10;
    int m_14;
    int m_preferred;
    SABName m_name;
    int m_30[2];
    SABNumberList m_numbers;
    int m_58[62];
};

struct SCallListEntry {
    int m_id;
    int m_4[5];
};

class SCallListEntries {
public:
    const SCallListEntry &operator[](int i) const __asm__("FUN_0883a074");

    int m_count;
    int m_capacity;
    SCallListEntry *m_data;
    int m_default[6];
};

struct CTelephonyBookData {
    int m_0[26];
    SCallListEntries m_dialed;
    SCallListEntries m_received;
    SCallListEntries m_missed;
    SCallListEntries m_service;
    SCallListEntries m_ownNumber;
    SCallListEntries m_combined;
    int m_140[3];
    int m_dialedState;
    int m_receivedState;
    int m_missedState;
    int m_serviceState;
    int m_combinedState;
    int m_ownNumberState;
};

class CTelephonyBookStub {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60();
    virtual void updateActiveProfile(const int &profile, const int &state);
    void deleteList(const int &list) __asm__("FUN_0883630c");
    void deleteListEntry(const int &list, int id) __asm__("FUN_08836340");

    int m_4[4];
    CTelephonyBookData *m_data;
    int m_18;
};

struct CAddressbookData {
    int m_0[25];
    int m_writeAllowed;
    int m_68[4];
    int m_writeAllowedState;
};

class CAddressbookStub {
public:
    int createEntry(const SABEntry &entry) __asm__("FUN_08836374");
    int updateEntry(const SABEntry &entry, int copy) __asm__("FUN_088363f4");
    int readEntry(unsigned long long id) __asm__("FUN_088363b4");
    int startView(const int &view, int count) __asm__("FUN_088364b4");
    int startViewShared(const int &view, int count) __asm__("FUN_08836640");
    int requestWindow(long long id, const int &direction) __asm__("FUN_088364f8");
    int spellerAdd(const CHBString &text) __asm__("FUN_08836584");
    int spellerAddShared(const CHBString &text) __asm__("FUN_08836710");
    int spellerRemove() __asm__("FUN_088365c4");
    int spellerRemoveShared() __asm__("FUN_08836750");
    int spellerFlush(const int &view, int count) __asm__("FUN_08836540");
    int spellerFlushShared(const int &view, int count) __asm__("FUN_088366cc");
    int writeAllowedState() const { return m_data->m_writeAllowedState; }
    const int &writeAllowed() const { return m_data->m_writeAllowed; }

    int m_0[5];
    CAddressbookData *m_data;
    int m_18;
};

struct SAddressbookProfile {
    int m_id;
    CHBString m_name;
    CHBString m_pin;
    CBthsProfileIdList m_trusted;
};

class CAddressbookProfileList {
public:
    int count() const { return m_count; }
    const SAddressbookProfile &operator[](int i) const __asm__("FUN_0883bc3c");

    int m_count;
    int m_capacity;
    SAddressbookProfile *m_data;
    int m_default[7];
};

struct CProfileData {
    int m_0[25];
    int m_active;
    int m_home;
    CAddressbookProfileList m_profiles;
    int m_94[7];
    int m_activeState;
    int m_homeState;
    int m_profilesState;
};

struct SABViewEntry {
    SABViewEntry(const SABViewEntry &other);
    int firstCharacter() const __asm__("FUN_09073316");
    unsigned storageType() const __asm__("FUN_0907335c");

    long long m_id;
    int m_8[2];
    CHBString m_name;
    int m_14[4];
};

class SABViewEntryList {
public:
    int count() const { return m_count; }
    const SABViewEntry &operator[](int i) const __asm__("FUN_0883bbec");
    const SABViewEntry &last() const __asm__("FUN_0883bc24");

    int m_count;
};

struct SBookEntry {
    SBookEntry();
    ~SBookEntry();

    int m_0[7];
};

struct SNewBookEntry {
    int m_book;
    int m_identifier;
    int m_8;
    const char *m_number;
    const char *m_name;
    int m_category;
};

class CProfileStub {
public:
    const CProfileData &data() const { return *m_data; }
    int profilesState() const { return m_data->m_profilesState; }
    int activeState() const { return m_data->m_activeState; }
    int homeState() const { return m_data->m_homeState; }
    const int &active(int &state) const
    {
        state = m_data->m_activeState;
        return m_data->m_active;
    }
    const int &home(int &state) const
    {
        state = m_data->m_homeState;
        return m_data->m_home;
    }
    const CAddressbookProfileList &profiles(int &state) const
    {
        state = m_data->m_profilesState;
        return m_data->m_profiles;
    }
    int activateProfile(int id) __asm__("FUN_0883678c");

    int m_0[5];
    CProfileData *m_data;
    int m_18;
};

struct SBookInfo {
    int m_count;
    int m_state;
    int m_identifier;
};

struct SResolvedNumber {
    int m_0[3];
    CHBString m_name;
    int m_10[3];
};

class SResolvedNumberList {
public:
    int count() const { return m_count; }
    const SResolvedNumber &operator[](int i) const __asm__("FUN_0883c2e0");

    int m_count;
};

class CBthsPhoneBook {
public:
    int readEntry(unsigned book, int first, int count) __asm__("FUN_0883b428");
    int removeEntries(SEntryIndexList indices) __asm__("FUN_0883d3e8");
    int writeEntry(SPhoneBookEntry entry) __asm__("FUN_0883d4a8");
    int insertEntry(SPhoneBookEntry entry) __asm__("FUN_0883c0c0");
    void start() __asm__("FUN_0883e728");
    void stop() __asm__("FUN_08836898");
    void updatePhoneBookState() __asm__("FUN_08836990");
    void updateDialedState() __asm__("FUN_08836a70");
    void updateReceivedState() __asm__("FUN_08836afc");
    void updateMissedState() __asm__("FUN_08836b88");
    void updateServiceState() __asm__("FUN_08836c14");
    void updateOwnNumberState() __asm__("FUN_08836ca0");
    void updateCombinedState() __asm__("FUN_08836d2c");
    int lastDialedNumber(CHBString &number) __asm__("FUN_0883b800");
    int deleteBook(unsigned book, int identifier, int userData) __asm__("FUN_08836f80");
    int deleteBookEntry(unsigned book, int identifier, int index, int userData) __asm__("FUN_0883b60c");
    void updateEntry(int res, const SABEntry &entry) __asm__("FUN_0883b854");
    void sendEntries() __asm__("FUN_0883c318");
    int categoriesToBitfield(SCategoryList categories, int &preferred) __asm__("FUN_08839d50");
    SCategoryList categoriesFromBitfield(unsigned bits, int preferred) __asm__("FUN_0883ebac");
    void initialize() __asm__("FUN_0883e620");
    void responseResolvePhoneNumbers(const SResolvedNumberList &entries, const int &res) __asm__("FUN_0883d254");

    int setProfile(int profile, const CHBString &pin) __asm__("FUN_0883bc74");
    void responseSpellerResult(const int &res, const SABViewEntryList &entries, int more, int total,
                               const CHBString &match)
        __asm__("FUN_0883ca9c");
    void responseViewResult(const int &res, const SABViewEntryList &entries) __asm__("FUN_0883cdc4");
    void responseGetEntryResult(const int &res, const SABEntry &entry) __asm__("FUN_0883f0cc");
    void sendList(unsigned mode, const SABViewEntryList &entries, int found) __asm__("FUN_0883c4a0");
    void explore() __asm__("FUN_088377e0");
    void collectProfileInfo(const CProfileSizeList &sizes) __asm__("FUN_0883d84c");
    int searchSpeller(int mode, const CHBString &text) __asm__("FUN_08837bb8");
    int createEntry(const SNewBookEntry &entry) __asm__("FUN_0883baa0");
    int entryCrc(const SABEntry &entry) __asm__("FUN_08839ee4");
    int readDialed(int first, int count) __asm__("FUN_0883b0e4");
    int readReceived(int first, int count) __asm__("FUN_0883ad44");
    int readMissed(int first, int count) __asm__("FUN_0883aa98");
    int readService(int first, int count) __asm__("FUN_0883a6f8");
    int readOwnNumber(int first, int count) __asm__("FUN_0883a44c");
    int readCombined(int first, int count) __asm__("FUN_0883a0ac");
    int readPhoneBook(int first, int count) __asm__("FUN_08837ab8");

    CTelephonyBookStub m_telephony;
    int m_1c[7];
    CAddressbookStub m_addressbook;
    CProfileStub m_profiles;
    int m_70[19];
    int m_identifier;
    SBookInfo m_dialed;
    SBookInfo m_received;
    SBookInfo m_ownNumber;
    SBookInfo m_combined;
    SBookInfo m_missed;
    SBookInfo m_service;
    int m_108[2];
    unsigned m_readState;
    int m_entryCount;
    unsigned m_pageSize;
    unsigned m_readCount;
    unsigned m_total;
    long long m_lastId;
    long long *m_ids;
    int m_idCount;
    int m_maxEntries;
    int m_138[4];
    int m_collecting;
    int m_listMode;
    int m_searchCount;
    int m_spellerReady;
    int m_searching;
    int m_firstChar;
    int m_lastChar;
    int m_activeFunction;
    CBthsEntryIdList m_pendingEntries;
    int m_178;
    SABEntry m_entry;
    int m_updateCrc;
    int m_entryCrc;
    CBthsStringList m_numbersToResolve;
    CHBString m_spellerMatch;
    CProfileIdentifierList m_profileIdentifiers;
    int m_2fc;
    CBthsHmiCtrl *m_ctrl;
    SBookEntry *m_entries;
    int m_308;
};

#endif
