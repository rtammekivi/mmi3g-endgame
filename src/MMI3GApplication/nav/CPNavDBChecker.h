#ifndef CPNAVDBCHECKER_H
#define CPNAVDBCHECKER_H

#pragma interface
#include "CHBString.h"
#include "CHBTrace.h"
#include "CHBTimer.h"

class CNdrResponse {
public:
    virtual void vf00();
    virtual void vf04();
    virtual int id() const;
    virtual void vf0c();
    virtual int command() const;
    virtual void vf14();
    virtual int index() const;
};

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

    unsigned int m_bits;
};

class CNavStringList {
public:
    CHBString &at(int index) __asm__("FUN_080643b4");
    const CHBString &at(int index) const __asm__("FUN_0806c590");
    void append(const CHBString &text) __asm__("FUN_08064d54");
    void remove(int first, int last) __asm__("FUN_080b4860");
    void clear() __asm__("FUN_0806e1c4");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[3];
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

private:
    int m_0[4];
};

class CSignatureData {
public:
    CSignatureData();
    ~CSignatureData();

private:
    int m_0[4];
};

class CPNavUpdateCtrl {
public:
    void reportCheckResults(const CDBErrorList &errors) __asm__("FUN_0858e064");
    void reportInstallationResult(CDBErrorBits errors, int state) __asm__("FUN_0858f2f8");
    void reportActivationResult(CDBErrorBits errors, int state) __asm__("FUN_0858e390");
    void reportAbort() __asm__("FUN_0858e418");
    void readSignature(const CHBString &path) __asm__("FUN_0858d3ec");

    int isProductionMode() const { return m_productionMode != 0; }

private:
    char m_0[308];
    int m_model;
    char m_312[28];
    int m_productionMode;
};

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

    CPNavPacketDescriptor &at(int index) __asm__("FUN_08580270");
    const CPNavPacketDescriptor &at(int index) const __asm__("FUN_08580838");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[3];
};

struct CPacketSelection {
    int m_0;
    CNavStringList m_names;
    CNavStringList m_paths;
};

struct CDBCheckProgress {
    int m_0[3];
    int m_state;
    CNavIntList m_fscs;
    CPacketSelection m_selection;
};

class CSisValue {
public:
    CSisValue(const char *text);
    CSisValue(int count, int length);
    ~CSisValue();

    int setAt(const CSisValue &value, int index) __asm__("FUN_08f53110");

private:
    int m_0[4];
};

class CSisRequest {
public:
    CSisRequest(int id, int count, const CSisValue &value);
    ~CSisRequest();

private:
    int m_0[8];
};

class CPNavDBChecker {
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
    void setupRegionListForDtc() __asm__("FUN_085821c8");
    int automaticActivate() __asm__("FUN_08582338");
    int checkVersions() __asm__("FUN_08582794");
    int checkFsc() __asm__("FUN_08582acc");
    int checkCrc(int isCrcValid) __asm__("FUN_08582d3c");
    int checkSignature() __asm__("FUN_08582ee0");

private:
    char m_0[72];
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
    CHBTimer m_statusTimer;
    CHBTimer m_lvmTimer;
    CHBTimer m_retryTimer;
    int m_isRetryPending;
    CNavStringList m_mountedDevices;
    CNavStringList m_mountedPaths;
    int m_hasError;
    int m_428;
    CHBString m_installedRegion;
    int m_packetIndex;
    int m_isRegionListValid;
    CNavStringList m_availableRegions;
    CNavStringList m_damagedRegions;
    int m_installationState;
    CHBString m_version;
    CHBString m_name;
    CHBString m_description;
    CHBString m_device;
    CHBString m_path;
    CHBString m_crc;
    int m_isInstalledDBKnown;
    int m_isLvmRunning;
    CPNavPacketDescriptor m_firstPacket;
};

#endif
