#ifndef CSNCNAVLOCATIONINPUTIMPL_H
#define CSNCNAVLOCATIONINPUTIMPL_H

#include "CHBMessageAddress.h"
#include "CHBString.h"
#include "CHBTrace.h"
#include "CNavCoreRingSpeicher.h"
#include "CNavDataBuffer.h"
#include "CNavStringList.h"

#pragma interface

enum {
    LI_NAME_SIZE = 256,
    LI_TEXT_SIZE = 128
};

struct SLIListEntry {
    const SLIListEntry *next() const __asm__("FUN_08e59d40");

    int m_size;
    unsigned char m_option;
    int m_8;
    char m_text[1];
};

struct SLIList {
    const SLIListEntry *first() const __asm__("FUN_08e59d2c");

    int m_count;
    int m_option;
    SLIListEntry m_entries[1];
};

struct SLIListResult : public SNavCoreMessage {
    SLIList m_list;
};

struct SLIListStatus {
    int m_order;
    int m_first;
    int m_last;
    int m_total;
    SLIList m_list;
};

struct SLIListStatusResult : public SNavCoreMessage {
    SLIListStatus m_status;
};

struct SLISpellResult : public SNavCoreMessage {
    int m_isFullMatch;
    unsigned char m_bits[32];
    char m_unique[1];
};

struct SLISpellResult2 : public SNavCoreMessage {
    int m_isFullMatch;
    char m_valid[512];
    char m_unique[1];
};

struct SLILocationDescriptor {
    int m_0;
};

struct SLILocationList {
    int m_0;
};

struct SLIBestMatchPlus {
    int m_mode;
    int m_limit;
    int m_radius;
    int m_count;
    unsigned char m_isExact;
    SLILocationDescriptor m_location;
};

struct SLIBestMatchPlusResult : public SNavCoreMessage {
    SLIBestMatchPlus m_match;
};

struct SLIMatch {
    int m_quality;
    int m_4[33];
};

struct SLIBestMatch {
    SLILocationList m_locations;
    int m_4[32];
    SLIMatch m_matches[8];
};

struct SLIBestMatchResult : public SNavCoreMessage {
    SLIBestMatch m_match;
};

struct SLICriterion {
    int m_type;
    int m_isMandatory;
};

struct SLICriteria {
    int m_count;
    SLICriterion m_criteria[1];
};

struct SLICriteriaResult : public SNavCoreMessage {
    SLICriteria m_criteria;
};

struct SLIErrorResult : public SNavCoreMessage {
    int m_error;
    int m_failedTyp;
    char m_text[1];
};

struct SLILocationRequest {
    int m_auftragsnummer;
    int m_auftragstyp;
    int m_length;
    char m_data[1284];
};

struct SLIPlainRequest {
    int m_auftragsnummer;
    int m_auftragstyp;
    int m_length;
    char m_data[1];
};

struct SLIValueCountRequest {
    int m_auftragsnummer;
    int m_auftragstyp;
    int m_mode;
    int m_length;
    char m_data[1];
};

struct SLIValueListRequest {
    int m_auftragsnummer;
    int m_auftragstyp;
    int m_option;
    int m_isForward;
    int m_filter;
    int m_limit;
    int m_length;
    char m_data[1];
};

struct SLIBestMatchPlusRequest {
    int m_auftragsnummer;
    int m_auftragstyp;
    int m_mode;
    int m_limit;
    int m_radius;
    int m_isExact;
    int m_isSorted;
    int m_filter;
    int m_length;
    char m_data[1];
};

struct SSDSPrepareListRequest {
    int m_auftragsnummer;
    int m_auftragstyp;
    char m_name[LI_NAME_SIZE];
    int m_length;
    char m_data[1];
};

struct SSDSListInfoRequest {
    int m_auftragsnummer;
    int m_auftragstyp;
    char m_name[LI_NAME_SIZE];
    char m_language[LI_NAME_SIZE];
    int m_length;
    char m_data[1];
};

struct SSDSTextEntry {
    unsigned short m_size;
    int m_4;
    int m_8;
    char m_text[1];
};

struct SSDSText {
    int m_4;
    int m_8;
    char m_text[1];
};

struct SSDSTexts {
    int m_count;
    int m_4;
    char m_entries[896];
};

struct SSDSTranslateListRequest {
    int m_auftragsnummer;
    int m_auftragstyp;
    SSDSTexts m_texts;
    char m_source[LI_TEXT_SIZE];
    char m_target[LI_TEXT_SIZE];
    char m_name[LI_TEXT_SIZE];
};

union SLIRequest {
    struct {
        int m_auftragsnummer;
        int m_auftragstyp;
        union {
            int m_criterion;
            char m_name[LI_NAME_SIZE];
        };
    };
    SSDSTranslateListRequest m_translate;
    int m_raw[404];
};

struct SValueListStatus {
    SValueListStatus();
    ~SValueListStatus();

    int m_sequence;
    int m_first;
    int m_last;
    int m_total;
    CNavStringList m_texts;
};

class CLIOptionList {
public:
    CLIOptionList();
    ~CLIOptionList();
    unsigned char &at(int index) __asm__("FUN_08085ef4");
    void resize(int count, const unsigned char &option) __asm__("FUN_08066840");
    void append(const unsigned char &option) __asm__("FUN_08066ae0");

private:
    int m_0[4];
};

class CLILocationList {
public:
    CLILocationList(const SLILocationList *list);
    ~CLILocationList();
    int count() const { return m_count; }

private:
    int m_0[2];
    int m_count;
    int m_12[11];
};

class CLILocationDescriptor {
public:
    CLILocationDescriptor(const SLILocationDescriptor *location);
    ~CLILocationDescriptor();

private:
    int m_0[26];
};

class CLISelectionCriterion {
public:
    CLISelectionCriterion();
    ~CLISelectionCriterion();
    virtual void v0();
    void set(int type, int isValid, unsigned char isMandatory) __asm__("FUN_08e3b660");

private:
    int m_type;
    int m_isValid;
    int m_isMandatory;
};

class CLISelectionCriterionList {
public:
    void clear() __asm__("FUN_081e3a54");
    void append(const CLISelectionCriterion &criterion) __asm__("FUN_081e3bfc");

private:
    int m_0[7];
};

class CLISelectionCriteria {
public:
    CLISelectionCriteria(int capacity);
    ~CLISelectionCriteria();

    int m_0;
    CLISelectionCriterionList m_criteria;
};

class CLocationInputObject {
public:
    CLocationInputObject();
    virtual ~CLocationInputObject();

private:
    int m_4[4];
};

class CLocationInputRingReader {
public:
    CLocationInputRingReader();
    virtual ~CLocationInputRingReader();
    virtual void readRingSpeicher();
};

class CSNCNavLocationInputStub {
public:
    CSNCNavLocationInputStub();
    virtual ~CSNCNavLocationInputStub();
    virtual void v2();
    virtual void v3();
    virtual void setStatus(int status) __asm__("FUN_08e55c48");
    virtual void setValueListStatus(const SValueListStatus &status) __asm__("FUN_08e55c1c");
    virtual void v6();
    virtual void v7();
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
    virtual void selectionCriteriaResult(const CHBMessageAddress &client, const CLISelectionCriteria &criteria);
    virtual void v21();
    virtual void v22();
    virtual void valueListGetResult(const CHBMessageAddress &client, const unsigned char &option,
                                    const unsigned char &isComplete, const CNavStringList &texts, const CLIOptionList &options);
    virtual void valueSpellGetResult(const CHBMessageAddress &client, const CHBString &unique, const CHBString &valid,
                                     const int &isFullMatch);
    virtual void v25();
    virtual void tryBestMatchResult(const CHBMessageAddress &client, const unsigned char &option,
                                    const CLILocationList &locations, const CLIOptionList &qualities);
    virtual void tryBestMatchPlusResult(const CHBMessageAddress &client, const int &mode, const int &limit, const int &radius,
                                        const int &count, const unsigned char &isExact, const CLILocationDescriptor &location);
    virtual void sendError(const CHBMessageAddress &client, const unsigned &request, const int &code, const int &detail);
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();

    void reportError(const CHBMessageAddress &client, unsigned request, int code, int detail)
    {
        sendError(client, request, code, detail);
    }

private:
    int m_4[37];
};

class CSNCNavLocationInputImpl : public CLocationInputObject, public CSNCNavLocationInputStub, public CLocationInputRingReader {
public:
    CSNCNavLocationInputImpl();
    virtual ~CSNCNavLocationInputImpl();
    virtual void requestLI_SelectionCriteriaDescription(const CHBMessageAddress &client,
                                                        const unsigned short &criterion) __asm__("FUN_081e382c");
    virtual void requestLI_SelectionCriteria(const CHBMessageAddress &client,
                                             const CNavLocationObject &location) __asm__("FUN_081e370c");
    virtual void requestLI_LocationDescriptionTransform(const CHBMessageAddress &client,
                                                        const CNavLocationObject &location) __asm__("FUN_081e35f4");
    virtual void requestLI_ValueCountGet(const CHBMessageAddress &client, const CNavLocationObject &location,
                                         const int &mode) __asm__("FUN_081e34cc");
    virtual void requestLI_ValueListGet(const CHBMessageAddress &client, const CNavLocationObject &location, const int &limit,
                                        const unsigned char &option, const unsigned char &filter) __asm__("FUN_081e3318");
    virtual void requestLI_ValueSpellGet(const CHBMessageAddress &client,
                                         const CNavLocationObject &location) __asm__("FUN_081e3200");
    virtual void requestLI_ValueDetailGet(const CHBMessageAddress &client,
                                          const CNavLocationObject &location) __asm__("FUN_081e30e8");
    virtual void requestLI_TryBestMatch(const CHBMessageAddress &client, const unsigned char &option,
                                        const CNavLocationObject &location) __asm__("FUN_081e2f9c");
    virtual void requestLI_TryBestMatchPlus(const CHBMessageAddress &client, const int &mode, const int &limit,
                                            const int &radius, const unsigned char &isExact, const unsigned char &isSorted,
                                            const int &filter, const CNavLocationObject &location) __asm__("FUN_081e2e44");
    virtual void requestSDS_PrepareList(const CHBMessageAddress &client, const CNavLocationObject &location,
                                        const CHBString &list) __asm__("FUN_081e2d04");
    virtual void requestSDS_ReleaseList(const CHBMessageAddress &client, const CHBString &list) __asm__("FUN_081e2c0c");
    virtual void requestSDS_GetListInfo(const CHBMessageAddress &client, const CNavLocationObject &location,
                                        const CHBString &list, const CHBString &language) __asm__("FUN_081e2abc");
    virtual void requestSDS_TranslateList(const CHBMessageAddress &client, const CNavStringList &texts, const CHBString &source,
                                          const CHBString &target, const CHBString &list) __asm__("FUN_081e291c");
    virtual void readRingSpeicher();

private:
    void setNotification(int isStopped) __asm__("FUN_081e1de4");
    void resetData() __asm__("FUN_081e1db4");
    int storeData(int *length, int size, const CHBString &name) __asm__("FUN_081e15bc");
    void finishRequest(const CHBMessageAddress &client, int auftragsnummer, int statFlag, unsigned request,
                       const CHBString &name) __asm__("FUN_081e283c");
    int entryCount(const SLIList *list) __asm__("FUN_081e16d8");
    void readTexts(CNavStringList &texts, const SLIList *list, int count) __asm__("FUN_081e2088");
    void readRing() __asm__("FUN_081e3cdc");
    void readLI_ValueListGetStatus(const SNavCoreMessage *message) __asm__("FUN_081e227c");
    void readLI_ValueListGet(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081e2338");
    void readLI_ValueCountGet(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081e1684");
    void readLI_ValueSpellGet(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081e17c4");
    void readLI_LocationDescriptionTransform(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081e1a0c");
    void readLI_ValueDetailGet(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081e1a50");
    void readLI_SelectionCriteria(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081e3c18");
    void readLI_SelectionCriteriaDescription(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081e1774");
    void readLI_TryBestMatch(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081e2538");
    void readLI_TryBestMatchPlus(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081e1a94");
    void readLI_GetNavDestination(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081e19c8");
    void readSDS_PrepareList(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081e1724");
    void readSDS_ReleaseList(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081e16b6");
    void readSDS_GetListInfo(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081e21d8");
    void readSDS_TranslateList(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081e2134");
    void readLI_Error(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081e1b54");

    CNavOrderVector m_auftragVector;
    int m_channel;
    CNavDataBuffer m_data;
};

extern CNavCoreRingSpeicher locationInputRingSpeicher __asm__("d_09a763a8");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int currentNavTextEncoding() __asm__("FUN_081b089c");
void copyNavText(char *target, const CHBString &source, int size) __asm__("FUN_08e46550");

#endif
