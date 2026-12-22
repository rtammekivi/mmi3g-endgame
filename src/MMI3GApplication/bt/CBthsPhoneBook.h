#ifndef CBTHSPHONEBOOK_H
#define CBTHSPHONEBOOK_H

#include "CHBString.h"

class CBthsHmiCtrl;

class CBthsIntList {
public:
    int count() const { return m_count; }
    void resize(int count, const int &fill) __asm__("FUN_0814b1e0");
    void remove(int first, int last) __asm__("FUN_080dda68");
    const int &operator[](int i) const __asm__("FUN_0806baf8");

    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
};

class CBthsStringList {
public:
    CBthsStringList();
    ~CBthsStringList();
    int count() const { return m_count; }
    void append(const CHBString &text) __asm__("FUN_08064d54");
    const CHBString &operator[](int i) const __asm__("FUN_080643b4");

    int m_count;
    int m_capacity;
    CHBString *m_data;
    CHBString m_default;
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

    int m_0[3];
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
    const SABNumber &operator[](int i) const __asm__("FUN_085be094");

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
    int storageType() const __asm__("FUN_085bd462");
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
    void deleteList(const int &list) __asm__("FUN_0883630c");
    void deleteListEntry(const int &list, int id) __asm__("FUN_08836340");

    int m_0[5];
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
    int readEntry(int id, int flags) __asm__("FUN_088363b4");
    int writeAllowedState() const { return m_data->m_writeAllowedState; }
    const int &writeAllowed() const { return m_data->m_writeAllowed; }

    int m_0[5];
    CAddressbookData *m_data;
    int m_18;
};

struct SAddressbookProfile {
    int m_id;
    int m_4;
    CHBString m_pin;
    CBthsIntList m_c;
};

struct CProfileData;

class CProfileStub {
public:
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

class SEntryIdList {
public:
    void clear() __asm__("FUN_0883e5e4");

    int m_0[5];
};

class CBthsPhoneBook {
public:
    int readEntry(int book, int first, int count) __asm__("FUN_0883b428");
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

    CTelephonyBookStub m_telephony;
    int m_1c[7];
    CAddressbookStub m_addressbook;
    CProfileStub m_profiles;
    int m_70[19];
    int m_bc;
    SBookInfo m_dialed;
    SBookInfo m_received;
    SBookInfo m_ownNumber;
    SBookInfo m_combined;
    SBookInfo m_missed;
    SBookInfo m_service;
    int m_108[2];
    int m_readState;
    int m_114;
    int m_pageSize;
    int m_readCount;
    int m_total;
    long long m_lastId;
    long long *m_ids;
    int m_idCount;
    int m_maxEntries;
    int m_138[4];
    int m_148;
    int m_listMode;
    int m_150;
    int m_spellerReady;
    int m_158;
    int m_firstChar;
    int m_lastChar;
    int m_activeFunction;
    CBthsIntList m_pendingEntries;
    int m_178;
    SABEntry m_entry;
    int m_entryId;
    int m_entryCrc;
    CBthsStringList m_numbersToResolve;
    CHBString m_spellerMatch;
    SEntryIdList m_entryIds;
    int m_2fc;
    CBthsHmiCtrl *m_ctrl;
    int m_304[2];
};

#endif
