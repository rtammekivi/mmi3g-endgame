#pragma interface

#include "CHBString.h"
#include "CSPHOnOffClientBase.h"

class CBTAddressBytes {
public:
    int count() const { return m_count; }
    const unsigned char &operator[](int i) const __asm__("FUN_0832be04");

private:
    int m_count;
};

class CSGBluetoothVariantCodingProviderStub {
public:
    CSGBluetoothVariantCodingProviderStub(void *context);
    virtual ~CSGBluetoothVariantCodingProviderStub();
    virtual void vf2_GBluetoothVariantCodingProviderStub() __asm__("FUN_090314e4");
    virtual void vf3_GBluetoothVariantCodingProviderStub() __asm__("FUN_0903111c");
    virtual void requestGetBluetoothAddress() = 0;
    virtual void responseGetBluetoothAddress(const CHBString &address) __asm__("FUN_090312b0");
    virtual void vf6_GBluetoothVariantCodingProviderStub() = 0;
    virtual void vf7_GBluetoothVariantCodingProviderStub() = 0;

private:
    int m_data[26];
};

class CBluetoothVariantCodingProviderImpl : public CSGBluetoothVariantCodingProviderStub, public CSPHOnOffClientBase {
public:
    CBluetoothVariantCodingProviderImpl();
    CBluetoothVariantCodingProviderImpl(void *context);
    virtual ~CBluetoothVariantCodingProviderImpl();
    virtual void requestGetBluetoothAddress() __asm__("FUN_0880257c");
    virtual void vf6_GBluetoothVariantCodingProviderStub() __asm__("FUN_08802450");
    virtual void vf7_GBluetoothVariantCodingProviderStub() __asm__("FUN_0880245e");
    virtual void onBTDeviceAddressUpdate(const CBTAddressBytes &address, const int &state) __asm__("FUN_0880263c");

private:
    CHBString formatAddress(const CBTAddressBytes &address) __asm__("FUN_088024ec");

    int m_pending;
};
