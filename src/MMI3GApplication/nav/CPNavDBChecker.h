#ifndef CPNAVDBCHECKER_H
#define CPNAVDBCHECKER_H

#pragma interface
#include "CHBString.h"
#include "CHBTrace.h"
#include "CHBTimer.h"
#include "CNavStringList.h"

class CDBErrorBits {
public:
    enum Bit {
        eFscFailed,
        eSignatureFailed,
        eVersionCheckFailed,
        eMediumMissing,
        eSisRequestFailed,
        eRegionCheckFailed,
        eDowngrade,
        eUpgrade,
        eVariantCheckFailed,
        eCrcCheckFailed,
        ePacketChainIncomplete
    };

    int isSet(int bit) const { return (m_bits >> bit) & 1; }
    int isClear(int bit) const { return ((m_bits >> bit) & 1) == 0; }
    int has(const int bit) const { return (m_bits >> bit) & 1; }

    unsigned int m_bits;
};

class CNavIntList {
public:
    int &at(int index) __asm__("FUN_08073230");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[3];
};

class CDBErrorList {
public:
    CDBErrorList();
    ~CDBErrorList();

    void append(const CDBErrorBits &errors) __asm__("FUN_0806bec8");

    const CDBErrorBits &at(int index) const __asm__("FUN_080d3950");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[3];
};

class CSignatureData {
public:
    CSignatureData();
    ~CSignatureData();
    void resize(int size, const unsigned char &value) __asm__("FUN_08066840");
    void append(const unsigned char &value) __asm__("FUN_08066ae0");

    int size() const { return m_size; }

private:
    int m_size;
    int m_4[3];
};

class CSisValue {
public:
    CSisValue(const char *text);
    CSisValue(int count, int length);
    CSisValue(const CSisValue &value);
    ~CSisValue();

    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual int type() const;
    virtual void vf24();
    virtual void vf28();
    virtual int count() const;
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6c();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7c();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8c();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual CSisValue element(int index) const;

    int setAt(const CSisValue &value, int index) __asm__("FUN_08f53110");
    int getText(int size, char *text) const __asm__("FUN_08f51eac");

private:
    int m_4[3];
};

class CNdrResponse {
public:
    virtual void vf00();
    virtual void vf04();
    virtual int id() const;
    virtual void vf0c();
    virtual int command() const;
    virtual void vf14();
    virtual int index() const;
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6c();
    virtual void vf70();
    virtual void vf74();
    virtual const CSisValue &value() const;
    virtual void vf7c();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual int isValid() const;
};

class CSignatureChecker {
public:
    void request(unsigned id, int isEnabled) __asm__("FUN_08728488");
    int requestCheck(const CHBString &path, const CSignatureData &data, int a, int b) __asm__("FUN_0857e6e4");

private:
    int m_0;
};

class CPNavUpdateCtrl;

struct CPacketSetInfo {
    CPacketSetInfo();

    const int &index() const { return m_index; }
    const int &count() const { return m_count; }

    CHBString m_type;
    int m_index;
    int m_count;
    CHBString m_nextPackage;
};

struct CPacketState {
    int model() const { return m_model; }
    int m_model;
    CDBErrorBits m_errors;
};

class CPNavPacketDescriptor {
public:
    CPNavPacketDescriptor();
    ~CPNavPacketDescriptor();
    CPNavPacketDescriptor &operator=(const CPNavPacketDescriptor &other) __asm__("FUN_0857ebd8");

    int hasError(int bit) const { return (m_state.m_errors.m_bits >> bit) & 1; }
    void parseDBDescriptor(const CHBString &descriptor) __asm__("FUN_0857fc08");

    CHBString m_name;
    CHBString m_version;
    CHBString m_device;
    CHBString m_size;
    CHBString m_region;
    CHBString m_requiredVersion;
    CHBString m_customer;
    CHBString m_type;
    CHBString m_condition;
    CHBString m_description;
    CHBString m_fsc;
    CPacketSetInfo m_set;
    CHBString m_path;
    CPacketState m_state;
};

class CPacketList {
public:
    CPacketList &operator=(const CPacketList &other) __asm__("FUN_08581474");
    void clear() __asm__("FUN_0858121c");
    void append(const CPNavPacketDescriptor &packet) __asm__("FUN_085813c4");

    CPNavPacketDescriptor &at(int index) __asm__("FUN_08580270");
    const CPNavPacketDescriptor &at(int index) const __asm__("FUN_08580838");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[3];
};

struct CPacketSelection {
    CPacketSelection();
    ~CPacketSelection();

    CPacketSelection &operator=(const CPacketSelection &other) __asm__("FUN_08607d54");

    CHBString m_component;
    CNavStringList m_names;
    CNavStringList m_paths;
};

struct CDBCheckProgress {
    int m_0[3];
    int m_state;
    CNavIntList m_fscs;
    CPacketSelection m_selection;
};

class CSisRequest {
public:
    CSisRequest(int id, int count, const CSisValue &value);
    ~CSisRequest();

private:
    int m_0[8];
};

struct CInstalledDB {
    CHBString m_version;
    CHBString m_name;
    CHBString m_description;
    CHBString m_device;
    CHBString m_path;
    CHBString m_crc;
};

class CPNavDBChecker {
    friend class CPNavUpdateCtrl;

public:
    enum Mode { eCheck = 1, eAutomatic, eActivation, eAborted };
    enum Compatibility { eUpgrade, eDowngrade, eUnchanged, eUnknown };

    int write(const CSisRequest &request) __asm__("FUN_0853c49c");
    int initLvm() __asm__("FUN_0857e754");
    void selectNextCheck() __asm__("FUN_0857ea74");
    void stopTimers() __asm__("FUN_0857eab4");
    void responseStatus(CNdrResponse &response) __asm__("FUN_0857eb1c");
    const char *stateName(int state) __asm__("FUN_0857ec8c");
    void displayErrorBits(CDBErrorBits errors) __asm__("FUN_0857ed08");
    void startSisTimer(int milliseconds) __asm__("FUN_0857eee8");
    static void nextToken(CHBString &text, CHBString &token, const char *separator) __asm__("FUN_0857ef68");
    void parseInfoOfInstalledDB(const CHBString &info) __asm__("FUN_0857f00c");
    int isVersionCompatible(const CHBString &version, const CHBString &required) __asm__("FUN_0857f124");
    int isDownOrUpgrade(const CHBString &version) __asm__("FUN_0857f344");
    void decodeProgress(const char *progress) __asm__("FUN_0857f660");
    void writePersistence(int key, const CHBString &value, int isSynchronous) __asm__("FUN_0857f868");
    void setSisVersion(const CHBString &crc) __asm__("FUN_0857f9ec");
    void activatePacket(const CPNavPacketDescriptor &packet, const CHBString &version, const CHBString &device)
        __asm__("FUN_0857f924");
    void removeLastPathElement(CHBString &path) __asm__("FUN_085800b0");
    CDBErrorBits errorBits() __asm__("FUN_085802a8");
    int isMounted(const CHBString &path, CHBString &device) __asm__("FUN_085803bc");
    void setSisStringArray(int id, const CNavStringList &strings) __asm__("FUN_08580494");
    int compatibilityCheck(const CPNavPacketDescriptor &packet, const CNavStringList &requiredVersions)
        __asm__("FUN_085805e0");
    int getIndexByName(const CPacketList &packets, const CPacketSelection &selection) __asm__("FUN_08580870");
    int getNextElementInChain(const CPacketList &packets, int &index, int &isChainComplete)
        __asm__("FUN_085809cc");
    void mergeChainedPackagesErrorBits() __asm__("FUN_08580af0");
    void startQuickCrcCheck(const CPNavPacketDescriptor &packet, const CHBString &version, const CHBString &device)
        __asm__("FUN_0857f988");
    int waitForActivation(int isInstalled) __asm__("FUN_08580bf4");
    void unmount(int index) __asm__("FUN_08580e60");
    void unmountAll() __asm__("FUN_08580f24");
    int finishFinalize(int isFinalized) __asm__("FUN_085814b4");
    void sendResultToParent() __asm__("FUN_0858171c");
    void setUpdateState(int state) __asm__("FUN_085818f0");
    void abortCheck() __asm__("FUN_085819d0");
    int lvmMount(const CHBString &path, CHBString &device) __asm__("FUN_08581b38");
    int start() __asm__("FUN_08581cb4");
    void readStringArray(const CSisValue &value, CNavStringList &list, char *buffer) __asm__("FUN_08582110");
    void setSignatureDataReady(const CSignatureData &data) __asm__("FUN_08583088");
    int analyseCheckedPackages(int isCheckOk) __asm__("FUN_085832a8");
    void stateMachine(int isOk) __asm__("FUN_08583500");
    void reset(int mode) __asm__("FUN_08583610");
    void startCheck(const CPacketSelection &selection) __asm__("FUN_085837f0");
    void onFinalizeUpdate(const CPacketSelection &selection) __asm__("FUN_0858392c");
    void reportSisStatus(CNdrResponse &response) __asm__("FUN_08583a1c");
    void responseCheckSignature(int isValid, const CHBString &path) __asm__("FUN_08583e50");
    void processEvent(const CNavTimerEvent &event) __asm__("FUN_08584170");
    void startAutomaticCheck(const CHBString &path, const CHBString &component) __asm__("FUN_0858372c");
    int updateState() const { return m_progress.m_state; }
    const CInstalledDB &installedDB() const { return m_installedDB; }
    CSignatureChecker &signatureChecker() { return m_signatureChecker; }
    void setupRegionListForDtc() __asm__("FUN_085821c8");
    int automaticActivate() __asm__("FUN_08582338");
    int checkVersions() __asm__("FUN_08582794");
    int checkFsc() __asm__("FUN_08582acc");
    int checkCrc(int isCrcValid) __asm__("FUN_08582d3c");
    int checkSignature() __asm__("FUN_08582ee0");
    CPacketList &packets() { return m_packets; }
    void setInstalledRegion(const CHBString &region) { m_installedRegion = region; }
    const CHBString &installedPath() const { return m_installedDB.m_path; }

private:
    char m_0[28];
    CSignatureChecker m_signatureChecker;
    char m_32[40];
    int m_mode;
    CPacketList m_packets;
    char m_92[68];
    CPNavUpdateCtrl *m_parent;
    CNavStringList m_requiredVersions;
    CPacketList m_checkedPackets;
    char m_196[56];
    CDBCheckProgress m_progress;
    int m_checkIndex;
    CHBTimer m_progressTimer;
    CHBTimer m_packagesTimer;
    CHBTimer m_lvmTimer;
    CHBTimer m_retryTimer;
    int m_retryCount;
    CNavStringList m_mountedDevices;
    CNavStringList m_mountedPaths;
    int m_hasError;
    int m_isWaitingForPackages;
    CHBString m_installedRegion;
    int m_packetIndex;
    int m_isRegionListValid;
    CNavStringList m_availableRegions;
    CNavStringList m_damagedRegions;
    int m_installationState;
    CInstalledDB m_installedDB;
    int m_isInstalledDBKnown;
    int m_isLvmRunning;
    CPNavPacketDescriptor m_firstPacket;
    int m_isCheckEnabled;
};

#endif
