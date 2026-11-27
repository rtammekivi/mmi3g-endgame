#pragma interface

class CHBString;

class CBluetoothPresCtrl;

class C_099d3010 {
public:
    C_099d3010();
    virtual ~C_099d3010();
    virtual void vf2_099d3010() __asm__("FUN_0913badc");
    virtual CInterfaceVersion getInterfaceVersion() __asm__("FUN_0913b1bc");
    virtual void setActiveConnection(const int &telDevice) __asm__("FUN_0913b83c");
    virtual void setBTDeviceAddress(const CHBString &address) __asm__("FUN_0913b7e0");
    virtual void vf6_099d3010() __asm__("FUN_0913b7a4");
    virtual void setAvailableSim(const CHBList<int> &simState) __asm__("FUN_0913b748");
    virtual void setActiveConnectionEvaluated(const int &telDevice) __asm__("FUN_0913b724");
    virtual void requestSimCardStatusChanged(const int &telDevice, const int &simState) = 0;
    virtual void requestTelPower(const int &power) = 0;
    virtual void vf11_099d3010() __asm__("FUN_0880df50");
    virtual void vf12_099d3010() __asm__("FUN_0880df5e");
    void sendUpdate(int id) __asm__("FUN_0913b4a0");
    const int &activeConnection() const { return m_data[26]; }
    const CHBString &btDeviceAddress() const { return *(const CHBString *)&m_data[27]; }
    int activeConnectionState() const { return m_data[34]; }

protected:
    int m_data[39];
};

class C_0964f67c_160 {
public:
    C_0964f67c_160();
    virtual ~C_0964f67c_160();
    virtual void processEvent(const CSGEvent &event) = 0;

private:
    int m_4[3];
};

class CBluetoothPrioManagementImpl : public C_099d3010, public C_0964f67c_160 {
public:
    CBluetoothPrioManagementImpl(void *context);
    virtual ~CBluetoothPrioManagementImpl();
    virtual CInterfaceVersion getInterfaceVersion() __asm__("FUN_0880e0bc");
    virtual void requestSimCardStatusChanged(const int &telDevice, const int &simState) __asm__("FUN_0880f178");
    virtual void requestTelPower(const int &power) __asm__("FUN_0880ebc4");
    virtual void processEvent(const CSGEvent &event) __asm__("FUN_0880e0f0");
    virtual int invalidateSimState(const int &telDevice, int flag) __asm__("FUN_0880e1ec");
    virtual int validateSimState(const int &telDevice) __asm__("FUN_0880e480");
    virtual bool isSimStateValid(const int &telDevice) __asm__("FUN_0880e55c");
    virtual bool vf_0880e57a() __asm__("FUN_0880e57a");
    virtual int connectionChangeFinished(const int &telDevice, CHBString address, int inserted, int keepInvalidated) __asm__("FUN_0880e88c");
    virtual int evaluateTelDevice() __asm__("FUN_0880f0c4");
    virtual int updateTelephoneConnection() __asm__("FUN_0880eac4");
    virtual void connectionChange(const int &telDevice, CHBString address) __asm__("FUN_0880e594");
    virtual void connectionEvaluated(const int &telDevice) __asm__("FUN_0880e770");
    void enableSimStateReporting(bool enable) __asm__("FUN_0880e378");
    int getSimState() __asm__("FUN_0880ea68");
    void setTelPower(const int &on) __asm__("FUN_0880ec08");
    const CHBString &activeTelDeviceAddress() __asm__("FUN_0880eab0");
    void setTelDeviceActive(int active) __asm__("FUN_0880ea7c");

private:
    CBluetoothPresCtrl *m_presCtrl;
    CHBTimer mTimerLocalSimDebouncing;
    CHBTimer mTimerInvalidSim;
    int mActiveTelDevice;
    CHBString mActiveTelDeviceAddr;
    int mTelDevice;
    int mTelPower;
    unsigned mSimStateReporting;
    unsigned mSimInvalid;
    CHBList<int> mSimState;
    int mLocalSimState;
};
