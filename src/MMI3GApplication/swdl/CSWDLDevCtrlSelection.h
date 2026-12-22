#ifndef CSWDLDEVCTRLSELECTION_H
#define CSWDLDEVCTRLSELECTION_H

#pragma interface

#include "CASWDLMetaInfoReader.h"
#include "CSWDLDevCtrlBase.h"
#include "CSwdlTimer.h"

struct CSwdlDomain {
    int m_0;
    CHBString m_name;
    int m_type;
    CHBString m_component;
    int m_10;
    CHBString m_version;
    int m_versionNumber;
    int m_1c[2];
};

class CSwdlDomainList {
public:
    int count() const { return m_count; }
    CSwdlDomain &operator[](int i) __asm__("FUN_0860ebac");

private:
    int m_count;
    int m_capacity;
    CSwdlDomain *m_data;
    CSwdlDomain m_default;
};

struct CSwdlDomainVersions {
    CHBString m_domain;
    CSwdlStringList m_components;
    CSwdlStringList m_versions;
};

class CASWDLVersion;

class CSwdlDomainMap {
public:
    int indexOf(const CHBString &domain) const __asm__("FUN_08613e98");
    void insert(const CHBString &domain, const CASWDLVersion &version) __asm__("FUN_0861c4a4");

private:
    int m_0[29];
};

class CSPHSwdlSelectionStub {
public:
    virtual void v0();

    void acceptGetMedia() __asm__("FUN_08630a74");
    void responseGetMedia(const CSwdlUnsignedList &media) __asm__("FUN_08630ec0");
    void acceptCheckConsistency() __asm__("FUN_08630614");
    void responseCheckConsistency(const int &result) __asm__("FUN_0862fc2c");
    void acceptSelectMedium() __asm__("FUN_086304bc");
    void acceptStartDownload() __asm__("FUN_08630860");

private:
    int m_4[78];
};

class CSPSwdlConfigClient {
public:
    void requestConfiguration() __asm__("FUN_0869c5d8");

private:
    int m_0[37];
};

class CSPSwdlPresCtrlClient {
public:
    void setState(const int &state, int force) __asm__("FUN_08609f48");
    void setCancelable(int enabled) __asm__("FUN_08609f7c");
    void setActive(int enabled) __asm__("FUN_08609fb0");

private:
    int m_0[59];
};

class CSPSwdlClientClient {
public:
    void requestPrepare(const CHBString &domain) __asm__("FUN_086bf098");

private:
    int m_0[97];
};

class CSWDLDevCtrlSelection : public CSWDLDevCtrlBase {
public:
    static void checkFlashWritable() __asm__("FUN_0860c12c");
    void retryReadMetaInfo(int ready) __asm__("FUN_08613874");
    void readMetaInfo() __asm__("FUN_086135dc");
    void onMetaInfo(int valid) __asm__("FUN_08613404");
    void requestGetMedia() __asm__("FUN_08612728");
    void requestCheckConsistency() __asm__("FUN_08610b24");
    void requestSelectMedium(const int &medium) __asm__("FUN_0861390c");
    void requestStartUpdate() __asm__("FUN_086185ac");
    void requestStartDownload(int allowed) __asm__("FUN_08616d68");
    void requestSetVersion(const CHBString &name, const int &major, const int &minor, const int &patch)
        __asm__("FUN_0861c518");

private:
    void setDomainVersion(const CHBString &domain, const CASWDLVersion &version)
    {
        m_domainMap.insert(domain, version);
    }
    void setMediumPath(const CSwdlString &path) { m_reader.setPath(path); }
    CSwdlStringList changedFiles() __asm__("FUN_08610838");
    void collectComponents(CSwdlDomainVersions &versions) __asm__("FUN_08610e7c");
    void collectUsedComponents(CSwdlDomainVersions &versions) __asm__("FUN_08610d98");
    CHBString versionText(const int &version) __asm__("FUN_0860b9e4");
    CHBString deviceText(const CSwdlUnsignedList &devices) __asm__("FUN_0860d848");
    void reportWrongMedium() __asm__("FUN_08612ed4");
    void showPopup(int popup, int argument, const CHBString &text) __asm__("FUN_08613020");
    int prepareNextDomain() __asm__("FUN_086140bc");
    int areDomainsStarted() __asm__("FUN_0861443c");
    int collectDomains() __asm__("FUN_08614660");
    int prepareDomains() __asm__("FUN_08613ef8");
    void beginDownload() __asm__("FUN_08616bc8");
    int selectDefaults() __asm__("FUN_08617f14");
    int isValueMissing(const CSwdlString &section, const CSwdlString &key, const CSwdlString &value)
        __asm__("FUN_08617478");
    int isRegionMissing(const CSwdlString &section) __asm__("FUN_086175ac");
    int isVariantMissing(const CSwdlString &section) __asm__("FUN_08617678");
    void reportCopyProgress(const CHBString &text) __asm__("FUN_08618bc0");
    void setCopyState(int state, int, const CHBString &file, int, const CHBString &count) __asm__("FUN_086186e4");

    int m_14[5];
    CSPHSwdlSelectionStub m_stub;
    CSPSwdlConfigClient m_config;
    CSPSwdlPresCtrlClient m_presCtrl;
    CSPSwdlClientClient m_client;
    CASWDLMetaInfoReader m_reader;
    int m_508[32];
    CSwdlTimer m_popupTimer;
    CSwdlTimer m_timer598;
    CSwdlTimer m_timer5a8;
    CSwdlTimer m_timer5b8;
    CSwdlTimer m_domainTimer;
    CSwdlTimer m_focusTimer;
    CSwdlTimer m_timer5e8;
    CSwdlTimer m_timer5f8;
    unsigned char m_phase;
    int m_selections;
    int m_610[4];
    unsigned char m_retries;
    int m_624;
    CSwdlStringList m_mediumPaths;
    int m_638;
    int m_hasFocus;
    int m_640;
    CSwdlUnsignedList m_missingDevices;
    int m_654;
    int m_popup;
    int m_popupArgument;
    CHBString m_popupText;
    int m_rebooting;
    CSwdlDomainMap m_domainMap;
    int m_domainIndex;
    CSwdlStringList m_domainNames;
    CSwdlDomainList m_domains;
    int m_720[5];
    int m_734;
    int m_738[3];
    int m_744;
    int m_748[3];
    int m_downloadPending;
    int m_resumePending;
    int m_75c;
    int m_760;
    int m_764[10];
    int m_boloRequested;
};

#endif
