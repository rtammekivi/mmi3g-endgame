#ifndef CVCARDPARSER_H
#define CVCARDPARSER_H

#include "../addressbook/CAddressbookEntry.h"
#include "CHBList.h"

#pragma interface

enum EVCardPropertyType {
    PROPERTY_BEGIN,
    PROPERTY_END,
    PROPERTY_NAME = 6,
    PROPERTY_FORMATTED_NAME,
    PROPERTY_PHONE = 9,
    PROPERTY_TITLE = 13,
    PROPERTY_ORGANIZATION = 15,
    PROPERTY_ADDRESS,
    PROPERTY_EMAIL = 18,
    PROPERTY_URL = 27,
    PROPERTY_SOUND = 30,
    PROPERTY_EXTENSION = 37
};

enum EVCardSubType {
    SUBTYPE_LAST_NAME = 0,
    SUBTYPE_FIRST_NAME = 1,
    SUBTYPE_POST_OFFICE_BOX = 5,
    SUBTYPE_EXTENDED_ADDRESS,
    SUBTYPE_STREET,
    SUBTYPE_CITY,
    SUBTYPE_REGION,
    SUBTYPE_POSTAL_CODE,
    SUBTYPE_COUNTRY,
    SUBTYPE_ORGANIZATION
};

enum EVCardParam {
    PARAM_END = -1,
    PARAM_PREFERRED = 22,
    PARAM_WORK,
    PARAM_HOME,
    PARAM_VOICE,
    PARAM_FAX,
    PARAM_MESSAGE,
    PARAM_CELL,
    PARAM_PAGER,
    PARAM_BBS,
    PARAM_MODEM,
    PARAM_CAR,
    PARAM_ISDN,
    PARAM_VIDEO
};

enum EPhoneType {
    PHONE_TYPE_WORK = 2,
    PHONE_TYPE_HOME = 4,
    PHONE_TYPE_VOICE = 8,
    PHONE_TYPE_FAX = 16,
    PHONE_TYPE_MESSAGE = 32,
    PHONE_TYPE_CELL = 64,
    PHONE_TYPE_PAGER = 128,
    PHONE_TYPE_BBS = 256,
    PHONE_TYPE_MODEM = 512,
    PHONE_TYPE_CAR = 1024,
    PHONE_TYPE_ISDN = 2048,
    PHONE_TYPE_VIDEO = 4096
};

enum {
    MAX_PARAMS = 10,
    MAX_PHONES = 5
};

struct CVCardDataItem {
    int m_subType;
    const char *m_value;
    int m_size;
    int m_complete;
};

struct CVCardDataList {
    unsigned m_count;
    CVCardDataItem m_items[1];
};

struct CVCardParams {
    int m_values[MAX_PARAMS];
};

struct CVCardProperty {
    int m_startFlag;
    const char *m_name;
    int m_type;
    const CVCardParams *m_params;
    int m_charset;
    int m_encoding;
    const CVCardDataList *m_data;
};

typedef int (*PropertyCallback)(void *context, const CVCardProperty *property);

struct CPdiParserInterface {
    int (*init)(void *context, PropertyCallback callback, char *buffer, int version, int flags, void **handle);
    int (*close)(void **handle);
    int (*reset)(void *handle);
    int (*parse)(void *handle, const char *data, unsigned size);
    int m_16[4];
    int (*paramName)(int param, const char **name);
    int m_36;
};

CPdiParserInterface getPdiParserInterface(const char *version, int *available) __asm__("FUN_0804af0c");
CHBString left(const CHBString &text, int length) __asm__("FUN_080793a8");
int propertyReceived(void *context, const CVCardProperty *property) __asm__("FUN_088a8c18");
int hbCompare(const char *a, const char *b) __asm__("FUN_0804bcd4");

class CVCardParser {
public:
    CVCardParser(CHBList<CAddressbookEntry *> *entries, const CHBList<unsigned long long> *hashcodes);
    ~CVCardParser();
    void setMaxEntries(int maxEntries) __asm__("FUN_088a06f0");
    void reset() __asm__("FUN_088a6670");
    bool parse(const char *data, unsigned size) __asm__("FUN_088a669c");
    int status() const __asm__("FUN_088a0714");
    int isIncomplete() const __asm__("FUN_088a0700");
    int handleProperty(const CVCardProperty *property) __asm__("FUN_088a879c");

private:
    bool hasParam(const char *name, const CVCardProperty &property) __asm__("FUN_088a672c");
    void traceProperty(const char *name, const CVCardProperty &property) __asm__("FUN_088a6794");
    CHBString toString(const char *value, int charset) __asm__("FUN_088a687c");
    void readName(CAddressbookName &name, const CVCardDataList &data, const CVCardParams &params, int charset)
        __asm__("FUN_088a68c4");
    void readNameSound(CAddressbookName &name, const CVCardDataList &data, const CVCardParams &params, int charset)
        __asm__("FUN_088a6988");
    void readOrganization(CAddressbookName &name, const CVCardDataList &data, const CVCardParams &params, int charset)
        __asm__("FUN_088a6a4c");
    void readTitle(CAddressbookName &name, const CVCardDataList &data, const CVCardParams &params, int charset)
        __asm__("FUN_088a6ad4");
    void readEmail(CAddressbookUrl &url, const CVCardDataList &data, const CVCardParams &params, int charset)
        __asm__("FUN_088a6b30");
    void readUrl(CAddressbookUrl &url, const CVCardDataList &data, const CVCardParams &params, int charset)
        __asm__("FUN_088a6b8c");
    void readAddress(CAddressbookEntry &entry, const CVCardDataList &data, const CVCardParams &params, int charset)
        __asm__("FUN_088a6be8");
    void readPhone(CAddressbookEntry &entry, const CVCardDataList &data, const CVCardParams &params, int charset)
        __asm__("FUN_088a6e58");
    void readNaviLocation(CAddressbookEntry &entry, CHBString text, const CVCardParams &params)
        __asm__("FUN_088a84c0");

    CHBList<CAddressbookEntry *> *m_entries;
    CHBList<unsigned long long> *m_hashcodes;
    int m_maxEntries;
    CAddressbookEntry *m_entry;
    unsigned m_status;
    CPdiParserInterface m_interface;
    char m_buffer[160];
    void *m_handle;
    CAddressbookUrl m_url;
    CAddressbookName m_name;
    unsigned m_phoneCount;
    int m_incomplete;
};

#endif
