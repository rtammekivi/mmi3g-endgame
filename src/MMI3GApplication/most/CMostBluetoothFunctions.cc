/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZTV28CMostBluetoothStatusFunction=0x09972d58 _ZN28CMostBluetoothStatusFunctionC1Ev=0x08fea278 _ZTV29CMostBluetoothAddressFunction=0x09972dd0 _ZN29CMostBluetoothAddressFunctionC1Ev=0x08fea4ac _ZTV20CMostInquiryFunction=0x09972e48 _ZN20CMostInquiryFunctionC1Ev=0x08fea6ec _ZTV23CMostSetPasskeyFunction=0x09973090 _ZN23CMostSetPasskeyFunctionC1Ev=0x08feaf40 _ZTV26CMostClassOfDeviceFunction=0x09973128 _ZN26CMostClassOfDeviceFunctionC1Ev=0x08feb32c _ZTV29CMostUserFriendlyNameFunction=0x099731a0 _ZN29CMostUserFriendlyNameFunctionC1Ev=0x08feb598 _ZTV27CMostConnectServiceFunction=0x09973308 _ZN27CMostConnectServiceFunctionC1Ev=0x08febccc _ZTV30CMostDisconnectServiceFunction=0x099733a0 _ZN30CMostDisconnectServiceFunctionC1Ev=0x08fec018 _ZTV26CMostConnectDeviceFunction=0x099734b8 _ZN26CMostConnectDeviceFunctionC1Ev=0x08fec2b4 _ZTV29CMostDisconnectDeviceFunction=0x09973550 _ZN29CMostDisconnectDeviceFunctionC1Ev=0x08fec564 _ZTV27CMostServiceRequestFunction=0x099735e8 _ZN27CMostServiceRequestFunctionC1Ev=0x08fec814 _ZTV28CMostServiceResponseFunction=0x09973660 _ZN28CMostServiceResponseFunctionC1Ev=0x08fecb6c _ZTV31CMostSetBluetoothEnableFunction=0x099736f8 _ZN31CMostSetBluetoothEnableFunctionC1Ev=0x08fecf90 _ZTV31CMostCheckAntennaStatusFunction=0x09973790 _ZN31CMostCheckAntennaStatusFunctionC1Ev=0x08fed2cc _ZTV23CMostLinkPolicyFunction=0x099738a0 _ZN23CMostLinkPolicyFunctionC1Ev=0x08fed75c _ZTV26CMostSetDeviceNameFunction=0x09973990 _ZN26CMostSetDeviceNameFunctionC1Ev=0x08fedea4 _ZTV22CMostAddDeviceFunction=0x09973a28 _ZN22CMostAddDeviceFunctionC1Ev=0x08fee1e0 _ZTV29CMostSetDefaultDeviceFunction=0x09973ac0 _ZN29CMostSetDefaultDeviceFunctionC1Ev=0x08fee474 _ZTV30CMostKickDefaultDeviceFunction=0x09973b58 _ZN30CMostKickDefaultDeviceFunctionC1Ev=0x08fee788 _ZTV27CMostSetDeviceTrustFunction=0x09973bf0 _ZN27CMostSetDeviceTrustFunctionC1Ev=0x08feea30 _ZTV27CMostServiceListGetFunction=0x09973d00 _ZN27CMostServiceListGetFunctionC1Ev=0x08feeef8 _ZTV36CMostConnectBTPhoneConnectorFunction=0x09973e90 _ZN36CMostConnectBTPhoneConnectorFunctionC1Ev=0x08fef558 _ZTV39CMostDisconnectBTPhoneConnectorFunction=0x09973f28 _ZN39CMostDisconnectBTPhoneConnectorFunctionC1Ev=0x08fef840 _ZTV35CMostBTPhoneConnectorStatusFunction=0x09973fc0 _ZN35CMostBTPhoneConnectorStatusFunctionC1Ev=0x08fefadc _ZTV33CMostCancelAuthenticationFunction=0x09972f60 _ZN33CMostCancelAuthenticationFunctionC1Ev=0x08feaa80 _ZTV33CMostRemoveAuthenticationFunction=0x09972ff8 _ZN33CMostRemoveAuthenticationFunctionC1Ev=0x08feac90 _ZN16CMostPropertyCtlC2Ev=0x080ab738 _ZN18CMostValuePropertyC2Ev=0x08098884 _ZN17CMostTextPropertyC2Ev=0x084f4cc0 _ZN11CMostSourceC1EiRK10CMostRange=0x0809ca50 _ZN15CMostStringItemC1Ei=0x0809b8c0 _ZN10CHBParaTagC1EiRK10CMostRange=0x0809cc98 _ZN14CMostShortItemC1EiRK10CMostRange=0x0809cb14 _ZN11CHBParaBoolC1Ei=0x0809e614 _ZN12CMostBitItemC1Eii=0x08c58670 _ZN13CHBParaStringC1ERK9CHBStringjiPFS0_PKciEPFiS2_PcicEc=0x08c57028 */
#include "CMostBluetoothFunctions.h"

CMostBluetoothStatusFunction::CMostBluetoothStatusFunction()
    : m_unused(0, byteRange), m_unused2(0, byteRange), m_state(0, bluetoothStatusRange)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0x200;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(1);
    m_status.append(&m_state);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_error.set(1, 0);
}

CMostBluetoothAddressFunction::CMostBluetoothAddressFunction()
    : m_unused(0, byteRange), m_unused2(0, byteRange), m_address(6)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0x201;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(1);
    m_status.append(&m_address);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_error.set(1, 0);
}

CMostInquiryFunction::CMostInquiryFunction()
    : m_duration(128, inquiryDurationRange), m_maxResponses(0, byteRange), m_resultCount(-32768, shortRange),
      m_unused(0, byteRange), m_unused2(0, byteRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x210;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9806;
    m_status.setCount(1);
    m_status.append(&m_resultCount);
    m_set.setCount(0);
    m_get.setCount(2);
    m_get.append(&m_duration);
    m_get.append(&m_maxResponses);
    m_result.setCount(1);
    m_error.set(1, 0);
}

CMostSetPasskeyFunction::CMostSetPasskeyFunction()
    : m_unused(0, byteRange), m_unused2(0, byteRange), m_passkey(CHBString(), 16, 0, 0, 0, '?'), m_address(6),
      m_isAccepted(0), m_isTrusted(0)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x224;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9006;
    m_status.setCount(1);
    m_set.setCount(0);
    m_get.setCount(4);
    m_get.append(&m_passkey);
    m_get.append(&m_address);
    m_get.append(&m_isAccepted);
    m_get.append(&m_isTrusted);
    m_result.setCount(1);
    m_error.set(1, 0);
}

CMostClassOfDeviceFunction::CMostClassOfDeviceFunction()
    : m_unused(0, byteRange), m_unused2(0, byteRange), m_class(3)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0x401;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9007;
    m_status.setCount(1);
    m_status.append(&m_class);
    m_set.setCount(1);
    m_set.append(&m_class);
    m_setGet.setCount(1);
    m_setGet.append(&m_class);
    m_get.setCount(1);
    m_error.set(1, 0);
}

CMostUserFriendlyNameFunction::CMostUserFriendlyNameFunction()
    : m_name(CHBString(), 248, 0, 0, 0, '?')
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_c4 = 0;
    m_cc = 0;
    m_functionId = 0x402;
    m_opTypes = 0x9003;
    m_status.append(&m_name);
    m_parameter = &m_name;
    m_error.set(1, 0);
}

CMostConnectServiceFunction::CMostConnectServiceFunction()
    : m_uuid(16), m_address(6), m_serviceId(0, byteRange), m_role(0, byteRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x433;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9804;
    m_status.setCount(1);
    m_set.setCount(0);
    m_get.setCount(4);
    m_get.append(&m_role);
    m_get.append(&m_serviceId);
    m_get.append(&m_address);
    m_get.append(&m_uuid);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CMostDisconnectServiceFunction::CMostDisconnectServiceFunction()
    : m_connection(0, byteRange), m_serviceId(0, byteRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x434;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9804;
    m_status.setCount(1);
    m_set.setCount(0);
    m_get.setCount(2);
    m_get.append(&m_serviceId);
    m_get.append(&m_connection);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CMostConnectDeviceFunction::CMostConnectDeviceFunction()
    : m_unused(0, byteRange), m_unused2(0, byteRange), m_address(6)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x441;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9804;
    m_status.setCount(1);
    m_set.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_address);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CMostDisconnectDeviceFunction::CMostDisconnectDeviceFunction()
    : m_unused(0, byteRange), m_unused2(0, byteRange), m_address(6)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x442;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9804;
    m_status.setCount(1);
    m_set.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_address);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CMostServiceRequestFunction::CMostServiceRequestFunction()
    : m_unused(0, byteRange), m_unused2(0, byteRange), m_address(6), m_uuid(16), m_services(1, 0)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0x444;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(3);
    m_status.append(&m_address);
    m_status.append(&m_uuid);
    m_status.append(&m_services);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_error.set(3, 0);
}

CMostServiceResponseFunction::CMostServiceResponseFunction()
    : m_response(0, tagRange), m_unused(0, byteRange), m_unused2(0, byteRange), m_address(6), m_services(1, 0)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x445;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9804;
    m_status.setCount(2);
    m_status.append(&m_address);
    m_status.append(&m_services);
    m_set.setCount(0);
    m_get.setCount(3);
    m_get.append(&m_response);
    m_get.append(&m_address);
    m_get.append(&m_services);
    m_result.setCount(0);
    m_error.set(2, 0);
}

CMostSetBluetoothEnableFunction::CMostSetBluetoothEnableFunction()
    : m_isEnabled(0), m_enable(0), m_unused(0, byteRange), m_unused2(0, byteRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xc01;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9804;
    m_status.setCount(1);
    m_status.append(&m_isEnabled);
    m_set.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_enable);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CMostCheckAntennaStatusFunction::CMostCheckAntennaStatusFunction()
    : m_state(0, antennaStatusRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xc02;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(1);
    m_status.append(&m_state);
    m_set.setCount(0);
    m_get.setCount(1);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CMostLinkPolicyFunction::CMostLinkPolicyFunction()
    : m_supported(4, 0), m_active(4, 0), m_unused(0, byteRange), m_unused2(0, byteRange)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0xc05;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9003;
    m_status.setCount(2);
    m_status.append(&m_supported);
    m_status.append(&m_active);
    m_set.setCount(2);
    m_set.append(&m_supported);
    m_set.append(&m_active);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_error.set(2, 0);
}

CMostSetDeviceNameFunction::CMostSetDeviceNameFunction()
    : m_unused(0, byteRange), m_unused2(0, byteRange), m_address(6), m_name(CHBString(), 248, 0, 0, 0, '?')
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xc07;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9804;
    m_status.setCount(1);
    m_set.setCount(0);
    m_get.setCount(2);
    m_get.append(&m_address);
    m_get.append(&m_name);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CMostAddDeviceFunction::CMostAddDeviceFunction()
    : m_address(6), m_unused(0, byteRange), m_unused2(0, byteRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xc08;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(1);
    m_set.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_address);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CMostSetDefaultDeviceFunction::CMostSetDefaultDeviceFunction()
    : m_unused(0, byteRange), m_unused2(0, byteRange), m_address(6), m_deviceType(0, tagRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xc09;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(1);
    m_set.setCount(0);
    m_get.setCount(2);
    m_get.append(&m_address);
    m_get.append(&m_deviceType);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CMostKickDefaultDeviceFunction::CMostKickDefaultDeviceFunction()
    : m_deviceType(0, tagRange), m_unused(0, byteRange), m_unused2(0, byteRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xc0a;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(1);
    m_set.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_deviceType);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CMostSetDeviceTrustFunction::CMostSetDeviceTrustFunction()
    : m_unused(0, byteRange), m_unused2(0, byteRange), m_address(6), m_isTrusted(0)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xc0b;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9804;
    m_status.setCount(1);
    m_set.setCount(0);
    m_get.setCount(2);
    m_get.append(&m_address);
    m_get.append(&m_isTrusted);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CMostServiceListGetFunction::CMostServiceListGetFunction()
    : m_services(60), m_address(6)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xc0f;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(2);
    m_status.append(&m_address);
    m_status.append(&m_services);
    m_set.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_address);
    m_result.setCount(0);
    m_error.set(2, 0);
}

CMostConnectBTPhoneConnectorFunction::CMostConnectBTPhoneConnectorFunction()
    : m_connector(0, tagRange), m_deviceType(0, tagRange), m_address(6)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xc12;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9804;
    m_status.setCount(1);
    m_set.setCount(0);
    m_get.setCount(3);
    m_get.append(&m_address);
    m_get.append(&m_deviceType);
    m_get.append(&m_connector);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CMostDisconnectBTPhoneConnectorFunction::CMostDisconnectBTPhoneConnectorFunction()
    : m_connector(0, tagRange), m_deviceType(0, tagRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xc13;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9804;
    m_status.setCount(1);
    m_set.setCount(0);
    m_get.setCount(2);
    m_get.append(&m_deviceType);
    m_get.append(&m_connector);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CMostBTPhoneConnectorStatusFunction::CMostBTPhoneConnectorStatusFunction()
    : m_address(6), m_unused(0, byteRange), m_unused2(0, byteRange), m_services(60)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0xc14;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9000;
    m_status.setCount(2);
    m_status.append(&m_address);
    m_status.append(&m_services);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(0);
    m_error.set(2, 0);
}

CMostCancelAuthenticationFunction::CMostCancelAuthenticationFunction()
    : m_address(6)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x221;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9804;
    m_status.setCount(1);
    m_set.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_address);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CMostRemoveAuthenticationFunction::CMostRemoveAuthenticationFunction()
    : m_unused(0, byteRange), m_unused2(0, byteRange), m_address(6)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x223;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9804;
    m_status.setCount(1);
    m_set.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_address);
    m_result.setCount(0);
    m_error.set(1, 0);
}
