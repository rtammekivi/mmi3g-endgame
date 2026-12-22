#ifndef CPDRIVEIMPL_H
#define CPDRIVEIMPL_H

#pragma interface
#include "CHBTrace.h"
#include "CHBString.h"

struct CDriveState {
    CDriveState();
    ~CDriveState();

    int m_vptr;
    int m_state;
    int m_temperature;
};

struct CPickupInfo {
    CPickupInfo();
    ~CPickupInfo();

    int m_vptr;
    int m_slotPos;
    int m_discType;
};

struct CLoaderState {
    CLoaderState();
    ~CLoaderState();

    int m_vptr;
    int m_status;
    int m_slotPos;
};

struct CDriveInfo {
    int m_0[2];
    CHBString m_vendorId;
    CHBString m_productId;
    CHBString m_productVersion;
    int m_20;
    int m_numberOfSlots;
    CHBString m_swDate;
    CHBString m_swTime;
    CHBString m_swVersion;
    int m_driveType;
};

class CSlotStates {
public:
    int count() const { return m_count; }
    const int &operator[](int index) const __asm__("FUN_083c9e78");

private:
    int m_count;
    int m_4[3];
};

class CSlotNames {
public:
    int count() const { return m_count; }
    const CHBString &operator[](int index) const __asm__("FUN_085f0cc8");

private:
    int m_count;
    int m_4[3];
};

struct CSlotInfo {
    int m_0;
    int m_slotPos;
    CSlotStates m_states;
    CSlotNames m_names;
};

class CPDriveCtrl {
public:
    virtual ~CPDriveCtrl();

private:
    int m_4[4];
};

class CSPDriveStub {
public:
    virtual ~CSPDriveStub();
    virtual void slot2();
    virtual void slot3();
    virtual void updateDriveInformation(const CDriveInfo &info);
    virtual void updatePickupInformation(const CPickupInfo &info);
    virtual void updateSlotStates(const CSlotStates &states);
    virtual void updateDriveState(const CDriveState &state);
    virtual void updateLoaderState(const CLoaderState &state);
    virtual void updateSlotNames(const CSlotNames &names);

private:
    int m_4[69];
};

class CPDriveImpl : public CPDriveCtrl, public CSPDriveStub {
public:
    void handleDriveState(const int &command, int temperature, const int &status) __asm__("FUN_085f0950");
    void handleDriveInformation(const CDriveInfo &info) __asm__("FUN_085f0a70");
    void responseDiscInfo(const int &discType) __asm__("FUN_085f0bc4");
    void responseLoaderInfo(const int &status, int unused1, int unused2, const CSlotInfo &info) __asm__("FUN_085f0d0c");

private:
    int m_slotPos;
};

#endif
