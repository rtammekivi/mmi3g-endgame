#ifndef CTVHI01MANAGER_H
#define CTVHI01MANAGER_H

#include "CTVHI01Adapters.h"

#pragma interface

class CMostEventClient {
public:
    CMostEventClient();
    ~CMostEventClient();
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();

private:
    int m_4[3];
};

class CTVLogDev {
public:
    void connect() __asm__("FUN_08c6e434");
    void addListener(CMostEventClient *client) __asm__("FUN_08c6f1bc");
    void unregister(CMostEventClient *client) __asm__("FUN_08c6f160");
    void removeListener(CMostEventClient *client) __asm__("FUN_08c6f068");
    int setNotifications(int first, int second, int third, int fourth) __asm__("FUN_08c6f5c4");
    int clearNotifications(int first, int second, int third, int fourth) __asm__("FUN_08c6f598");
    int clearAllNotifications() __asm__("FUN_08c6f774");
};

class CTVFBlockId {
public:
    unsigned char fblockId() const { return m_fblockId; }
    unsigned char instanceId() const { return m_instanceId; }
    unsigned short address() const { return fblockId() << 8 | instanceId(); }

private:
    unsigned char m_fblockId;
    char m_1[59];
    unsigned char m_instanceId;
    char m_61[3];
};

class CTVHI01LogDev : public CTVLogDev {
public:
    CTVHI01LogDev(int key, CMostEventClient *client);
    void *operator new(unsigned size) throw() __asm__("FUN_0807e738");

    CTVSwitchSourceMethod *switchSource() __asm__("FUN_0902441e");
    CTVByteProperty *source() __asm__("FUN_0902440a");
    CTVByteProperty *audioFormat() __asm__("FUN_09024432");
    CTVFlagProperty *fixMode() __asm__("FUN_09024446");
    CTVByteProperty *avNorm() __asm__("FUN_0902445a");
    CTVStreamProperty *normAreaSubList() __asm__("FUN_0902446e");
    CTVProgramListProperty *programList() __asm__("FUN_09024482");
    CTVTuneToMethod *tuneTo() __asm__("FUN_09024496");
    CTVTunedProgramProperty *tunedProgram() __asm__("FUN_090244aa");
    CTVTerminalModeProperty *terminalMode() __asm__("FUN_090244be");
    CTVByteProperty *keyPanelStatus() __asm__("FUN_090244d2");
    CTVByteProperty *normArea() __asm__("FUN_090244e6");
    CTVStreamProperty *normList() __asm__("FUN_090244fa");
    CTVAutostoreMethod *autostore() __asm__("FUN_0902450e");
    CTVEpgModeProperty *epgMode() __asm__("FUN_09024522");
    CTVByteProperty *epgProgress() __asm__("FUN_09024536");
    CTVEpgListProperty *epgList() __asm__("FUN_0902454a");
    CTVEpgDetailsProperty *epgDetails() __asm__("FUN_0902455e");
    CTVKeyPressProperty *keyPress() __asm__("FUN_09024572");
    CTVByteProperty *presetKeyPanel() __asm__("FUN_09024586");
    CTVDDATurnProperty *ddaTurn() __asm__("FUN_0902459a");
    CTVStreamProperty *ewsList() __asm__("FUN_090245ae");
    CTVTuneUpMethod *tuneUp() __asm__("FUN_090243e4");
    CTVTuneDownMethod *tuneDown() __asm__("FUN_090243f6");
    unsigned char fblockId() const { return m_id.fblockId(); }
    unsigned char instanceId() const { return m_id.instanceId(); }
    unsigned short address() const { return m_id.address(); }

private:
    int m_0;
    CTVFBlockId m_id;
    char m_68[13452];
};

class CTVHI01ManagerBase {
public:
    CTVHI01ManagerBase(CTVHI01StubBase *stub, CTVProperty *tuner);
    virtual ~CTVHI01ManagerBase();
    virtual void vf08();
    virtual void vf0c();
    virtual int getFBlockID();
    virtual int getInstID();
    virtual int doStaticNotifications(int setNotification);
    virtual int doDynamicNotifications(int setNotification);
    virtual void vf20();
    virtual void deviceConnected();
    virtual void deviceDisconnected();

protected:
    CTVHI01StubBase *m_stub;
    CTVProperty *m_tuner;
    int m_12;
    int m_16;
};

class CTVHI01Manager : public CTVHI01ManagerBase, public CMostEventClient {
public:
    CTVHI01Manager(CTVHI01StubBase *stub, CTVProperty *tuner);
    virtual ~CTVHI01Manager();
    void operator delete(void *object) __asm__("FUN_0807e414");
    virtual int getFBlockID() __asm__("FUN_08fa6b08");
    virtual int getInstID() __asm__("FUN_08fa6b74");
    virtual int doStaticNotifications(int setNotification) __asm__("FUN_08faba44");
    virtual int doDynamicNotifications(int setNotification) __asm__("FUN_08fabcc0");
    virtual void processEvent(CTVFuncEvent *event) __asm__("FUN_08fabddc");
    virtual void processEventByFuncID(CTVFuncEvent *event) __asm__("FUN_08fabeb8");

private:
    void initAdapters() __asm__("FUN_08fa680c");
    int handleDynamicNotificationsEpgAdapter(int setNotification) __asm__("FUN_08fabb90");

    CTVHI01LogDev *m_digitalLogDev;
    CTVHI01LogDev *m_analogLogDev;
    CTVHI01LogDev *m_logDev;
    CTuneAdapter *m_tune;
    CProgramListAdapter *m_programList;
    CFixModeAdapter *m_fixMode;
    CChannelAdapter *m_channel;
    CTVNormAreaAdapter *m_normArea;
    CSourceAdapter *m_source;
    CTerminalAdapter *m_terminal;
    CEpgAdapter *m_epg;
    CMemorylistAdapter *m_memorylist;
    CTunerInfoAdapter *m_tunerInfo;
};

#endif
