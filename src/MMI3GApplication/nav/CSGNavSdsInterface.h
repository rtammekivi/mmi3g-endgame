#ifndef CSGNAVSDSINTERFACE_H
#define CSGNAVSDSINTERFACE_H

#pragma interface

#include "CHBNetServiceInterfaces.h"

class CHBStringList {
public:
    CHBStringList &operator=(const CHBStringList &other) __asm__("FUN_080b1208");

private:
    int m_0[4];
};

class CNavLocation {
public:
    CNavLocation &operator=(const CNavLocation &other) __asm__("FUN_0834498c");

private:
    int m_0[8];
};

class CNavDatabaseId {
public:
    CNavDatabaseId &operator=(const CNavDatabaseId &other) __asm__("FUN_080b1208");

private:
    int m_0[4];
};

struct CNavStopoverStatus {
    int m_currentDestinationIndex;
    int m_finalDestinationIndex;
};

struct CSGNavSdsData {
    const int &selectionLevel() const { return m_selectionLevel; }
    const int &callResult() const { return m_callResult; }
    const int &guidanceStatus() const { return m_guidanceStatus; }
    const CNavStopoverStatus &stopoverStatus() const { return m_stopoverStatus; }
    const int &poiStatus() const { return m_poiStatus; }
    const CNavLocation &currentLD() const { return m_currentLD; }
    const int &locationResult() const { return m_locationResult; }
    const CHBStringList &fileTypes() const { return m_fileTypes; }
    const CHBStringList &languages() const { return m_languages; }
    const int &fileSize() const { return m_fileSize; }
    const CHBString &format() const { return m_format; }
    const CHBString &fileName() const { return m_fileName; }
    const int &destinationResult() const { return m_destinationResult; }
    const int &destinationStatus() const { return m_destinationStatus; }
    const CHBString &destinationType() const { return m_destinationType; }
    const CHBString &destinationValue() const { return m_destinationValue; }
    const int &fileStatus() const { return m_fileStatus; }
    const CHBString &fileType() const { return m_fileType; }
    const int &fileTransfer() const { return m_fileTransfer; }
    const CHBString &countryContent() const { return m_countryContent; }
    const int &itemCheck() const { return m_itemCheck; }
    const int &poiFilterResult() const { return m_poiFilterResult; }
    const int &poiAttributeResult() const { return m_poiAttributeResult; }

    int m_selectionLevel;
    int m_callResult;
    int m_guidanceStatus;
    CNavStopoverStatus m_stopoverStatus;
    int m_poiStatus;
    CNavLocation m_currentLD;
    int m_locationResult;
    CHBStringList m_fileTypes;
    CHBStringList m_languages;
    int m_fileSize;
    CHBString m_format;
    CHBString m_fileName;
    int m_destinationResult;
    int m_destinationStatus;
    CHBString m_destinationType;
    CHBString m_destinationValue;
    int m_fileStatus;
    CHBString m_fileType;
    int m_fileTransfer;
    CHBString m_countryContent;
    int m_itemCheck;
    int m_poiFilterResult;
    int m_poiAttributeResult;
};

struct CSGNavSdsMessage : public CHBInterfaceMessage {
    const CSGNavSdsData &data() const { return m_data; }

    CSGNavSdsData m_data;
};

struct CSGNavSdsParameters {
    int m_0[20];
    CHBString m_fileName;
    int m_84[3];
    CHBString m_columns;
    int m_100[3];
    CHBString m_coding;
    CNavDatabaseId m_databaseId;
    CHBString m_language;
};

struct CSGNavSdsRequest : public CHBInterfaceMessage {
    CSGNavSdsParameters m_parameters;
};

class CSGNavSdsProxy : public CHBInterfaceProxy {
public:
    void handleMessage(const CSGNavSdsMessage &message) __asm__("FUN_08dd0314");
    int requestFileFromDBID(void *listener, const CHBString &coding, const CNavDatabaseId &id, const CHBString &language,
                            const CHBString &fileName, const CHBString &columns) __asm__("FUN_08dd06c4");

private:
    CSGNavSdsRequest *createRequest(int id) __asm__("FUN_08dcfb90");

    int m_selectionLevel;
    int m_callResult;
    int m_guidanceStatus;
    CNavStopoverStatus m_stopoverStatus;
    int m_poiStatus;
    CNavLocation m_currentLD;
    int m_states[23];
    int m_locationResult;
    CHBStringList m_fileTypes;
    CHBStringList m_languages;
    int m_fileSize;
    CHBString m_format;
    CHBString m_fileName;
    int m_destinationResult;
    int m_destinationStatus;
    CHBString m_destinationType;
    CHBString m_destinationValue;
    int m_fileStatus;
    CHBString m_fileType;
    int m_fileTransfer;
    CHBString m_countryContent;
    int m_itemCheck;
    int m_poiFilterResult;
    int m_poiAttributeResult;
};

#endif
