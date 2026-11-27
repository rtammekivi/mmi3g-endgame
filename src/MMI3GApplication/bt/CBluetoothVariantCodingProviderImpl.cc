/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN37CSGBluetoothVariantCodingProviderStubC2EPv=0x09031084 _ZN37CSGBluetoothVariantCodingProviderStubD2Ev=0x090310b0 _ZN19CSPHOnOffClientBaseC2EPv=0x087682d0 _ZN19CSPHOnOffClientBaseD2Ev=0x0876833c _ZN35CBluetoothVariantCodingProviderImplC1EPv=0x0880246c _ZN35CBluetoothVariantCodingProviderImplD1Ev=0x087f4a34 _ZN35CBluetoothVariantCodingProviderImplD0Ev=0x088027a0 _ZTV35CBluetoothVariantCodingProviderImpl=0x09645a30 _ZdlPv=0x0807e414 _ZThn124_N35CBluetoothVariantCodingProviderImplD1Ev=0x087f4a1c _ZThn108_N35CBluetoothVariantCodingProviderImplD1Ev=0x087f4a28 */
#include "CHBTrace.h"
#include "CBluetoothVariantCodingProviderImpl.h"

enum { ONOFF_REQUEST_BT_DEVICE_ADDRESS = 0xc0000003, ADDRESS_STATE_VALID = 2 };

extern const CHBTraceInfo traceVariantCodingCtor __asm__("d_09cfbaf4");
extern char onOffContext[] __asm__("s_09645ac8");

CBluetoothVariantCodingProviderImpl::CBluetoothVariantCodingProviderImpl(void *context)
    : CSGBluetoothVariantCodingProviderStub(context), CSPHOnOffClientBase(onOffContext), m_pending(0)
{
    CHBTrace trace(&traceVariantCodingCtor);
    request(ONOFF_REQUEST_BT_DEVICE_ADDRESS, true);
}

CBluetoothVariantCodingProviderImpl::~CBluetoothVariantCodingProviderImpl()
{
}

extern const char fmtAddressByte[] __asm__("s_09645ad8");
extern const char strAddressSeparator[] __asm__("s_09645ae0");

CHBString CBluetoothVariantCodingProviderImpl::formatAddress(const CBTAddressBytes &address)
{
    CHBString result;
    for (int i = 0; i < address.count();) {
        CHBString byte;
        byte.format(fmtAddressByte, address[i++]);
        result += byte;
        if (i < address.count())
            result += strAddressSeparator;
    }
    return result;
}

extern const CHBTraceInfo traceRequestGetBluetoothAddress __asm__("d_09cfbadc");
extern const char msgRequestGetAddressNew[] __asm__("s_09645ae4");
extern const char msgRequestGetAddressCalling[] __asm__("s_09645b48");
extern const char msgRequestGetAddressResponse[] __asm__("s_09645bbc");
extern const char msgRequestGetAddressPending[] __asm__("s_09645c50");

void CBluetoothVariantCodingProviderImpl::requestGetBluetoothAddress()
{
    CHBTrace trace(&traceRequestGetBluetoothAddress);
    trace.info(msgRequestGetAddressNew);
    trace.info(msgRequestGetAddressCalling);
    const CBTAddressBytes &bytes = m_broker->getBTDeviceAddress();
    if (m_broker->btDeviceAddressState() == ADDRESS_STATE_VALID) {
        CHBString address = formatAddress(bytes);
        trace.info(msgRequestGetAddressResponse, address.c_str());
        responseGetBluetoothAddress(address);
    } else {
        trace.info(msgRequestGetAddressPending, m_broker->btDeviceAddressState());
        m_pending = 1;
    }
}

extern const CHBTraceInfo traceOnBTDeviceAddressUpdate __asm__("d_09cfbae8");
extern const char msgAddressUpdateNew[] __asm__("s_09645cd0");
extern const char msgAddressUpdateResponse[] __asm__("s_09645d24");

void CBluetoothVariantCodingProviderImpl::onBTDeviceAddressUpdate(const CBTAddressBytes &address, const int &state)
{
    CHBTrace trace(&traceOnBTDeviceAddressUpdate);
    if (state == ADDRESS_STATE_VALID) {
        CHBString text = formatAddress(address);
        trace.info(msgAddressUpdateNew, text.c_str());
        if (m_pending) {
            m_pending = 0;
            trace.info(msgAddressUpdateResponse, text.c_str());
            responseGetBluetoothAddress(text);
        }
    }
}

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");
extern const char nameVariantCodingCtor[] __asm__("s_09645db4");
extern const char nameOnBTDeviceAddressUpdate[] __asm__("s_09645e20");
extern const char nameRequestGetBluetoothAddress[] __asm__("s_09645e80");
void staticInit(int initialize, int priority) __asm__("FUN_088026d8");

void staticInit(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&traceVariantCodingCtor, nameVariantCodingCtor);
    if (int c = g)
        traceInfoInit(&traceOnBTDeviceAddressUpdate, nameOnBTDeviceAddressUpdate);
    if (int c = g)
        traceInfoInit(&traceRequestGetBluetoothAddress, nameRequestGetBluetoothAddress);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceRequestGetBluetoothAddress);
    if (int c = g)
        traceInfoFini(&traceOnBTDeviceAddressUpdate);
    if (int c = g)
        traceInfoFini(&traceVariantCodingCtor);
}
