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
    void set(int bit) { m_bits |= 1 << bit; }
    void add(const CDBErrorBits &other) { m_bits |= other.m_bits; }

    unsigned int m_bits;
};

class CNavStringList {
public:
    CHBString &at(int index) __asm__("FUN_080643b4");
    const CHBString &at(int index) const __asm__("FUN_0806c590");
    void remove(int first, int last) __asm__("FUN_080b4860");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[3];
};

class CNavUpdateSettings {
public:
    int isProductionMode() const { return m_productionMode != 0; }

private:
    char m_0[340];
    int m_productionMode;
};

struct CPacketSetInfo {
    CPacketSetInfo();

    CHBString m_type;
    int m_index;
    int m_count;
    CHBString m_nextPackage;
};

class CPNavPacketDescriptor {
public:
    CPNavPacketDescriptor();
    CPNavPacketDescriptor &operator=(const CPNavPacketDescriptor &other) __asm__("FUN_0857ebd8");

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
    int m_model;
    CDBErrorBits m_errors;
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
    int m_16[4];
    CPacketSelection m_selection;
};

class CSisString {
public:
    CSisString(const char *text);
    ~CSisString();

private:
    int m_0[4];
};

class CSisStringArray {
public:
    CSisStringArray(int count, int length);
    ~CSisStringArray();

    void setAt(const CSisString &text, int index) __asm__("FUN_08f53110");

private:
    int m_0[4];
};

class CSisRequest {
public:
    CSisRequest(int id, int count, const CSisStringArray &strings);
    ~CSisRequest();

private:
    int m_0[8];
};

class CPNavDBChecker {
public:
    enum Compatibility { eUpgrade, eDowngrade, eUnchanged, eUnknown };

    void write(const CSisRequest &request) __asm__("FUN_0853c49c");
    int initLvm() __asm__("FUN_0857e754");
    void onLvmTimerExpired() __asm__("FUN_0857ea74");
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
    int waitForActivation(int isInstalled) __asm__("FUN_08580bf4");
    void unmount(int index) __asm__("FUN_08580e60");
    void unmountAll() __asm__("FUN_08580f24");
    int finishFinalize(int isFinalized) __asm__("FUN_085814b4");

private:
    char m_0[76];
    CPacketList m_packets;
    char m_92[68];
    CNavUpdateSettings *m_settings;
    char m_164[16];
    CPacketList m_checkedPackets;
    char m_196[56];
    CDBCheckProgress m_progress;
    int m_retryCount;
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
    char m_440[36];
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
