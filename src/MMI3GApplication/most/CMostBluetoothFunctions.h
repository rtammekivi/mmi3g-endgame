#ifndef CMOSTBLUETOOTHFUNCTIONS_H
#define CMOSTBLUETOOTHFUNCTIONS_H

#pragma interface

#include "CHBString.h"
#include "CMostPropertyCtl.h"

extern const CMostRange tagRange __asm__("d_09a6b9f8");
extern const CMostRange shortRange __asm__("d_09a6b9e8");
extern const CMostRange bluetoothStatusRange __asm__("d_09d7ce78");
extern const CMostRange inquiryDurationRange __asm__("d_09d7ce68");
extern const CMostRange antennaStatusRange __asm__("d_09d7ce18");

class CHBParaTag : public CMostItem {
public:
    CHBParaTag(int value, const CMostRange &range);
    ~CHBParaTag();
};

class CMostShortItem : public CMostItem {
public:
    CMostShortItem(int value, const CMostRange &range);
    ~CMostShortItem();
};

class CHBParaBool {
public:
    CHBParaBool(int value);
    ~CHBParaBool();

private:
    int m_0[5];
};

class CMostBitItem {
public:
    CMostBitItem(int size, int value);
    ~CMostBitItem();

private:
    int m_0[14];
};

class CHBParaString {
public:
    CHBParaString(const CHBString &value, unsigned maxLength, int truncate, CHBString (*decode)(const char *, int),
        int (*encode)(const CHBString &, char *, int, char), char replacement);
    ~CHBParaString();

private:
    int m_0[12];
};

class CMostValueProperty : public CMostPropertyBase {
public:
    CMostValueProperty();
    ~CMostValueProperty();
    virtual void p0();

protected:
    CMostItemList m_status;
    int m_a0[5];
    CMostErrorData m_error;
    int m_c0;
    int m_c4;
    int m_c8;
    int m_cc;
    int m_d0[6];
    CMostItemList m_get;
    CMostItemList m_setGet;
    CMostItemList m_set;
    int m_124[10];
};

class CMostTextProperty : public CMostPropertyBase {
public:
    CMostTextProperty();
    ~CMostTextProperty();
    virtual void p0();

protected:
    CMostItemList m_status;
    int m_a0[5];
    CMostErrorData m_error;
    int m_c0;
    int m_c4;
    int m_c8;
    int m_cc;
    int m_d0[8];
    CHBParaString *m_parameter;
    int m_f4[2];
};

class CMostBluetoothStatusFunction : public CMostValueProperty {
public:
    CMostBluetoothStatusFunction();
    virtual void p0();

private:
    CMostSource m_unused;
    CMostSource m_unused2;
    CMostSource m_state;
};

class CMostBluetoothAddressFunction : public CMostValueProperty {
public:
    CMostBluetoothAddressFunction();
    virtual void p0();

private:
    CMostSource m_unused;
    CMostSource m_unused2;
    CMostStringItem m_address;
};

class CMostInquiryFunction : public CMostPropertyCtl {
public:
    CMostInquiryFunction();
    virtual void p0();
    virtual void c0();

private:
    CMostShortItem m_duration;
    CMostSource m_maxResponses;
    CMostShortItem m_resultCount;
    CMostSource m_unused;
    CMostSource m_unused2;
};

class CMostSetPasskeyFunction : public CMostPropertyCtl {
public:
    CMostSetPasskeyFunction();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_unused;
    CMostSource m_unused2;
    CHBParaString m_passkey;
    CMostStringItem m_address;
    CHBParaBool m_isAccepted;
    CHBParaBool m_isTrusted;
};

class CMostClassOfDeviceFunction : public CMostValueProperty {
public:
    CMostClassOfDeviceFunction();
    virtual void p0();

private:
    CMostSource m_unused;
    CMostSource m_unused2;
    CMostStringItem m_class;
};

class CMostUserFriendlyNameFunction : public CMostTextProperty {
public:
    CMostUserFriendlyNameFunction();
    virtual void p0();

private:
    CHBParaString m_name;
};

class CMostConnectServiceFunction : public CMostPropertyCtl {
public:
    CMostConnectServiceFunction();
    virtual void p0();
    virtual void c0();

private:
    CMostStringItem m_uuid;
    CMostStringItem m_address;
    CMostSource m_serviceId;
    CMostSource m_role;
};

class CMostDisconnectServiceFunction : public CMostPropertyCtl {
public:
    CMostDisconnectServiceFunction();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_connection;
    CMostSource m_serviceId;
};

class CMostConnectDeviceFunction : public CMostPropertyCtl {
public:
    CMostConnectDeviceFunction();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_unused;
    CMostSource m_unused2;
    CMostStringItem m_address;
};

class CMostDisconnectDeviceFunction : public CMostPropertyCtl {
public:
    CMostDisconnectDeviceFunction();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_unused;
    CMostSource m_unused2;
    CMostStringItem m_address;
};

class CMostServiceRequestFunction : public CMostValueProperty {
public:
    CMostServiceRequestFunction();
    virtual void p0();

private:
    CMostSource m_unused;
    CMostSource m_unused2;
    CMostStringItem m_address;
    CMostStringItem m_uuid;
    CMostBitItem m_services;
};

class CMostServiceResponseFunction : public CMostPropertyCtl {
public:
    CMostServiceResponseFunction();
    virtual void p0();
    virtual void c0();

private:
    CHBParaTag m_response;
    CMostSource m_unused;
    CMostSource m_unused2;
    CMostStringItem m_address;
    CMostBitItem m_services;
};

class CMostSetBluetoothEnableFunction : public CMostPropertyCtl {
public:
    CMostSetBluetoothEnableFunction();
    virtual void p0();
    virtual void c0();

private:
    CHBParaBool m_isEnabled;
    CHBParaBool m_enable;
    CMostSource m_unused;
    CMostSource m_unused2;
};

class CMostCheckAntennaStatusFunction : public CMostPropertyCtl {
public:
    CMostCheckAntennaStatusFunction();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_state;
};

class CMostLinkPolicyFunction : public CMostValueProperty {
public:
    CMostLinkPolicyFunction();
    virtual void p0();

private:
    CMostBitItem m_supported;
    CMostBitItem m_active;
    CMostSource m_unused;
    CMostSource m_unused2;
};

class CMostSetDeviceNameFunction : public CMostPropertyCtl {
public:
    CMostSetDeviceNameFunction();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_unused;
    CMostSource m_unused2;
    CMostStringItem m_address;
    CHBParaString m_name;
};

class CMostAddDeviceFunction : public CMostPropertyCtl {
public:
    CMostAddDeviceFunction();
    virtual void p0();
    virtual void c0();

private:
    CMostStringItem m_address;
    CMostSource m_unused;
    CMostSource m_unused2;
};

class CMostSetDefaultDeviceFunction : public CMostPropertyCtl {
public:
    CMostSetDefaultDeviceFunction();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_unused;
    CMostSource m_unused2;
    CMostStringItem m_address;
    CHBParaTag m_deviceType;
};

class CMostKickDefaultDeviceFunction : public CMostPropertyCtl {
public:
    CMostKickDefaultDeviceFunction();
    virtual void p0();
    virtual void c0();

private:
    CHBParaTag m_deviceType;
    CMostSource m_unused;
    CMostSource m_unused2;
};

class CMostSetDeviceTrustFunction : public CMostPropertyCtl {
public:
    CMostSetDeviceTrustFunction();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_unused;
    CMostSource m_unused2;
    CMostStringItem m_address;
    CHBParaBool m_isTrusted;
};

class CMostServiceListGetFunction : public CMostPropertyCtl {
public:
    CMostServiceListGetFunction();
    virtual void p0();
    virtual void c0();

private:
    CMostStringItem m_services;
    CMostStringItem m_address;
};

class CMostConnectBTPhoneConnectorFunction : public CMostPropertyCtl {
public:
    CMostConnectBTPhoneConnectorFunction();
    virtual void p0();
    virtual void c0();

private:
    CHBParaTag m_connector;
    CHBParaTag m_deviceType;
    CMostStringItem m_address;
};

class CMostDisconnectBTPhoneConnectorFunction : public CMostPropertyCtl {
public:
    CMostDisconnectBTPhoneConnectorFunction();
    virtual void p0();
    virtual void c0();

private:
    CHBParaTag m_connector;
    CHBParaTag m_deviceType;
};

class CMostBTPhoneConnectorStatusFunction : public CMostValueProperty {
public:
    CMostBTPhoneConnectorStatusFunction();
    virtual void p0();

private:
    CMostStringItem m_address;
    CMostSource m_unused;
    CMostSource m_unused2;
    CMostStringItem m_services;
};

class CMostCancelAuthenticationFunction : public CMostPropertyCtl {
public:
    CMostCancelAuthenticationFunction();
    virtual void p0();
    virtual void c0();

private:
    CMostStringItem m_address;
};

class CMostRemoveAuthenticationFunction : public CMostPropertyCtl {
public:
    CMostRemoveAuthenticationFunction();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_unused;
    CMostSource m_unused2;
    CMostStringItem m_address;
};

#endif
