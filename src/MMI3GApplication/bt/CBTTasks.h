#pragma interface

#include "CHBString.h"
#include "CEnumName.h"

class CSGBluetooth;
class CBluetoothPresCtrl;

class CHBTimer;

class CSGEvent {
public:
    int m_0[5];
    const CHBTimer *timer;
    int resultType;
    int code;
};

class CBTTask {
public:
    CBTTask();
    virtual ~CBTTask();
    virtual bool taskStart();
    virtual bool taskAbort(int running);
    virtual void taskTerminate();
    virtual bool processEvent(const CSGEvent &event);
    virtual bool handleEvent(const CSGEvent &event);
    virtual int timeout() __asm__("FUN_088028e6");
    virtual int type() __asm__("FUN_088028f8");
    virtual const char *toString() __asm__("FUN_08802908");
    virtual CHBString address() const __asm__("FUN_08802994");
    virtual int vf11();
    virtual int vf12();
    static void *operator new(unsigned size) throw();

protected:
    CSGBluetooth *m_proxy;
    CBluetoothPresCtrl *m_presCtrl;
    unsigned m_id;

public:
    unsigned id() const __asm__("FUN_08802984");
    void init(CSGBluetooth *proxy, CBluetoothPresCtrl *presCtrl, unsigned id) __asm__("FUN_08802884");
};

class CBTTaskRemoveAuthentication : public CBTTask {
public:
    CBTTaskRemoveAuthentication(const CHBString &address, const CHBString &name, int notifySuccess, int notifyFail);
    virtual bool taskStart();
    virtual bool processEvent(const CSGEvent &event) __asm__("FUN_0880346c");
    virtual void taskTerminate() __asm__("FUN_088033dc");
    virtual int timeout() __asm__("FUN_08802a20");
    virtual const char *toString() __asm__("FUN_088032bc");
    virtual CHBString address() const __asm__("FUN_08802a34");

private:
    CHBString m_address;
    CHBString m_name;
    int m_notifySuccess;
    int m_notifyFail;
};

class CBTTaskSwitchBTState : public CBTTask {
public:
    CBTTaskSwitchBTState(const int &state);
    virtual bool taskStart();
    virtual void taskTerminate() __asm__("FUN_0880370c");
    virtual bool processEvent(const CSGEvent &event) __asm__("FUN_08803790");
    virtual const char *toString() __asm__("FUN_08803620");

private:
    int m_state;
};

class CBTTaskAccessibleMode : public CBTTask {
public:
    CBTTaskAccessibleMode(const int &mode);
    virtual bool taskStart() __asm__("FUN_088039b8");
    virtual bool processEvent(const CSGEvent &event) __asm__("FUN_08803a70");
    virtual const char *toString() __asm__("FUN_08803960");

private:
    int m_mode;
};

class CBTTaskUserFriendlyName : public CBTTask {
public:
    CBTTaskUserFriendlyName(const CHBString &name);
    virtual bool taskStart() __asm__("FUN_08803b18");
    virtual bool processEvent(const CSGEvent &event) __asm__("FUN_08803bd0");
    virtual const char *toString() __asm__("FUN_08803ad0");

private:
    CHBString m_name;
};

class CBTTaskRequestCompleteList : public CBTTask {
public:
    CBTTaskRequestCompleteList();
    virtual bool taskStart();
    virtual bool processEvent(const CSGEvent &event) __asm__("FUN_08803ce4");
    virtual const char *toString() __asm__("FUN_08803c1c");
};

class CBTTaskDisconnectService : public CBTTask {
public:
    CBTTaskDisconnectService(const CHBString &address, const int &service);
    virtual bool taskStart();
    virtual void taskTerminate() __asm__("FUN_08803edc");
    virtual bool processEvent(const CSGEvent &event) __asm__("FUN_08803f78");
    virtual const char *toString() __asm__("FUN_08803d0c");
    virtual CHBString address() const __asm__("FUN_08802b08");

private:
    CHBString m_address;
    int m_service;
    unsigned char m_instance;
};

class CBTTaskConnectService : public CBTTask {
public:
    CBTTaskConnectService(const CHBString &address, const int &service, int p28, int p32, int p48);
    virtual bool taskStart();
    virtual bool taskAbort(int running) __asm__("FUN_0880448c");
    virtual void taskTerminate() __asm__("FUN_08804600");
    virtual bool processEvent(const CSGEvent &event);
    virtual const char *toString() __asm__("FUN_0880411c");
    virtual CHBString address() const __asm__("FUN_08802b6c");

private:
    CHBString m_address;
    int m_service;
    char m_instance;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
    int m_44;
    int m_48;
};

class CBTTaskAcceptService : public CBTTask {
public:
    CBTTaskAcceptService(const CHBString &address, const int &service, const bool &p24, int accept);
    virtual bool taskStart();
    virtual void taskTerminate() __asm__("FUN_08805368");
    virtual bool processEvent(const CSGEvent &event);
    virtual const char *toString() __asm__("FUN_088050e8");
    virtual CHBString address() const __asm__("FUN_08802bd4");

private:
    CHBString m_address;
    int m_service;
    unsigned char m_instance;
    int m_accept;
};

class CBTTaskSendHCICommand : public CBTTask {
public:
    CBTTaskSendHCICommand(const CHBString &command);
    virtual bool taskStart() __asm__("FUN_088057ac");
    virtual bool handleEvent(const CSGEvent &event) __asm__("FUN_08805838");
    virtual const char *toString() __asm__("FUN_08805764");

private:
    CHBString m_command;
};

class CBTTaskAutopairing : public CBTTask {
public:
    CBTTaskAutopairing(int handle, const CHBString &address);
    virtual bool taskStart() __asm__("FUN_08805528");
    virtual void taskTerminate() __asm__("FUN_088055f8");

private:
    CHBString m_address;
    int m_handle;
};

class CBTTaskRestoreFactorySettings : public CBTTask {
public:
    CBTTaskRestoreFactorySettings();
    virtual bool taskStart() __asm__("FUN_088056b8");
    virtual const char *toString() __asm__("FUN_08805678");
};

class CBTTaskInquiry : public CBTTask {
public:
    CBTTaskInquiry(const unsigned &length, const int &responses, const int &mode);
    virtual bool taskStart();
    virtual bool taskAbort(int running) __asm__("FUN_08802f1c");
    virtual bool processEvent(const CSGEvent &event);
    virtual void taskTerminate() __asm__("FUN_08802ff0");
    virtual const char *toString() __asm__("FUN_08802d88");

private:
    int m_length;
    int m_responses;
    int m_mode;
    int m_aborted;
};
