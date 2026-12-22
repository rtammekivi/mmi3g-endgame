#ifndef CPNAVDBCHECKEROBJECT_H
#define CPNAVDBCHECKEROBJECT_H

#pragma interface
#include "CHBString.h"
#include "CHBTrace.h"
#include "CNavStringList.h"

class CNavCheckerParent;

class CNavCheckerNdrClientProxy {
public:
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
    virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
    virtual void slot8(); virtual void slot9(); virtual void slot10();

protected:
    int m_4[3];
};

class CNavCheckerNdrClientListener {
public:
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();

protected:
    int m_4[2];
};

class CNavCheckerNdrClient : public CNavCheckerNdrClientProxy, public CNavCheckerNdrClientListener {
public:
    CNavCheckerNdrClient(const char *name);
    void registerClient(unsigned int id, const CHBString &name) __asm__("FUN_0853c4dc");
    ~CNavCheckerNdrClient();
};

class CNavCheckerSelectionClientProxy {
public:
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
    virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
    virtual void slot8(); virtual void slot9(); virtual void slot10(); virtual void slot11();
    virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
    virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
    virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
    virtual void slot24(); virtual void slot25(); virtual void slot26(); virtual void slot27();
    virtual void slot28(); virtual void slot29(); virtual void slot30(); virtual void slot31();
    virtual void slot32(); virtual void slot33(); virtual void slot34(); virtual void slot35();
    virtual void slot36(); virtual void slot37(); virtual void slot38(); virtual void slot39();
    virtual void slot40(); virtual void slot41(); virtual void slot42(); virtual void slot43();
    virtual void slot44(); virtual void slot45(); virtual void slot46(); virtual void slot47();
    virtual void slot48(); virtual void slot49(); virtual void slot50(); virtual void slot51();
    virtual void slot52(); virtual void slot53(); virtual void slot54(); virtual void slot55();
    virtual void slot56(); virtual void slot57(); virtual void slot58(); virtual void slot59();
    virtual void slot60(); virtual void slot61(); virtual void slot62(); virtual void slot63();
    virtual void slot64(); virtual void slot65(); virtual void slot66(); virtual void slot67();
    virtual void slot68(); virtual void slot69();

protected:
    int m_4[3];
};

class CNavCheckerSelectionClientListener {
public:
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();

protected:
    int m_4[2];
};

class CNavCheckerSelectionClient : public CNavCheckerSelectionClientProxy, public CNavCheckerSelectionClientListener {
public:
    CNavCheckerSelectionClient(const char *name);
    ~CNavCheckerSelectionClient();
};

class CNavCheckerTimerListener {
public:
    CNavCheckerTimerListener();
    ~CNavCheckerTimerListener();
    virtual void slot0(); virtual void slot1(); virtual void slot2();

protected:
    int m_4[3];
};

class CNavCheckerPackets {
public:
    CNavCheckerPackets();
    ~CNavCheckerPackets();

private:
    int m_0[21];
};

class CNavCheckerFscs {
public:
    CNavCheckerFscs();
    ~CNavCheckerFscs();

private:
    int m_0[4];
};

class CNavCheckerSelection {
public:
    CNavCheckerSelection();
    ~CNavCheckerSelection();

private:
    int m_0[9];
};

class CHBPeriodicTimer {
public:
    CHBPeriodicTimer(CNavCheckerTimerListener *listener);
    ~CHBPeriodicTimer();

private:
    int m_0[4];
};

class CNavCheckerDatabase {
public:
    CNavCheckerDatabase();
    ~CNavCheckerDatabase();

private:
    int m_0[6];
};

class CNavCheckerDescriptor {
public:
    CNavCheckerDescriptor();
    ~CNavCheckerDescriptor();

private:
    int m_0[18];
};

class CPNavDBCheckerObject : public CNavCheckerNdrClient,
        public CNavCheckerSelectionClient,
        public CNavCheckerTimerListener {
public:
    CPNavDBCheckerObject(CNavCheckerParent *parent, const char *name);
    virtual ~CPNavDBCheckerObject();
    void writePersistence(int key, const CHBString &value, int isSynchronous) __asm__("FUN_0857f868");
    void setSisStringArray(int id, const CNavStringList &strings) __asm__("FUN_08580494");

private:
    int m_mode;
    CNavCheckerPackets m_packets;
    CNavCheckerParent * m_parent;
    CNavStringList m_requiredVersions;
    CNavCheckerPackets m_checkedPackets;
    int m_progressState;
    CNavCheckerFscs m_fscs;
    CNavCheckerSelection m_selection;
    int m_checkIndex;
    CHBPeriodicTimer m_progressTimer;
    CHBPeriodicTimer m_packagesTimer;
    CHBPeriodicTimer m_lvmTimer;
    CHBPeriodicTimer m_retryTimer;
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
    CNavCheckerDatabase m_installedDB;
    int m_504[1];
    int m_isLvmRunning;
    CNavCheckerDescriptor m_firstPacket;
};

#endif
