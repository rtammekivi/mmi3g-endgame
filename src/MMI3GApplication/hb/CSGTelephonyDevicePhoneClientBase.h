#ifndef CSGTELEPHONYDEVICEPHONECLIENTBASE_H
#define CSGTELEPHONYDEVICEPHONECLIENTBASE_H

#pragma interface

#include "CHBClientBase.h"

class CSGTelephonyDevicePhoneClientBaseBroker;

class CHBClient_084d79c4 {
public:
    CHBClient_084d79c4();
    virtual ~CHBClient_084d79c4();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSGTelephonyDevicePhoneClientBase : public CHBClient_084d79c4, public CHBListener_093d4d2c {
public:
    CSGTelephonyDevicePhoneClientBase(void *context);
    virtual ~CSGTelephonyDevicePhoneClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08fe1790");
    virtual int vf3() __asm__("FUN_08fe0ed4");
    virtual int vf4() __asm__("FUN_08fe0ee8");
    virtual int vf5() __asm__("FUN_08fe0efc");
    virtual int vf6() __asm__("FUN_08fe0f10");
    virtual int vf7() __asm__("FUN_08fe0f24");
    virtual int vf8() __asm__("FUN_08fe0f38");
    virtual int vf9() __asm__("FUN_08fe0f4c");
    virtual int vf10() __asm__("FUN_08fe0f60");
    virtual int vf11() __asm__("FUN_08fe0f74");
    virtual int vf12() __asm__("FUN_08fe0f88");
    virtual int vf13() __asm__("FUN_08fe0f9c");
    virtual int vf14() __asm__("FUN_08fe0fb0");
    virtual int vf15() __asm__("FUN_08fe0fc4");
    virtual int vf16() __asm__("FUN_08fe0fd8");
    virtual int vf17() __asm__("FUN_08fe0fec");
    virtual int vf18() __asm__("FUN_08fe1000");
    virtual int vf19() __asm__("FUN_08fe1014");
    virtual void responseError(const int &error) __asm__("FUN_08fe1028");
    virtual void responseAntennaState(const int &error, const unsigned &state) __asm__("FUN_08fe103c");
    virtual int vf22() __asm__("FUN_08fe1050");
    virtual int vf23() __asm__("FUN_08fe1064");
    virtual int vf24() __asm__("FUN_08fe1078");
    virtual int vf25() __asm__("FUN_08fe108c");
    virtual int vf26() __asm__("FUN_08fe10a0");
    virtual int vf27() __asm__("FUN_08fe10b4");
    virtual int vf28() __asm__("FUN_08fe10c8");
    virtual int vf29() __asm__("FUN_08fe10dc");
    virtual int vf30() __asm__("FUN_08fe10f0");
    virtual int vf31() __asm__("FUN_08fe1104");
    virtual int vf32() __asm__("FUN_08fe1118");
    virtual int vf33() __asm__("FUN_08fe112c");
    virtual int vf34() __asm__("FUN_08fe1140");
    virtual int vf35() __asm__("FUN_08fe1154");
    virtual int vf36() __asm__("FUN_08fe1168");
    virtual int vf37() __asm__("FUN_08fe117c");
    virtual int vf38() __asm__("FUN_08fe1190");
    virtual int vf39() __asm__("FUN_08fe11a4");
    virtual int vf40() __asm__("FUN_08fe11b8");
    virtual int vf41() __asm__("FUN_08fe11cc");
    virtual int vf42() __asm__("FUN_08fe11e0");
    virtual int vf43() __asm__("FUN_08fe11f4");
    virtual int vf44() __asm__("FUN_08fe1208");
    virtual int vf45() __asm__("FUN_08fe121c");
    virtual int vf46() __asm__("FUN_08fe1230");
    virtual int vf47() __asm__("FUN_08fe1244");
    virtual int vf48() __asm__("FUN_08fe1258");
    virtual int vf49() __asm__("FUN_08fe126c");
    virtual int vf50() __asm__("FUN_08fe1280");
    virtual int vf51() __asm__("FUN_08fe1294");
    virtual int vf52() __asm__("FUN_08fe12a8");
    virtual int vf53() __asm__("FUN_08fe12bc");
    virtual int vf54() __asm__("FUN_08fe12d0");
    virtual int vf55() __asm__("FUN_08fe12e4");
    virtual int vf56() __asm__("FUN_08fe12f8");
    virtual int vf57() __asm__("FUN_08fe130c");
    virtual int vf58() __asm__("FUN_08fe1320");
    virtual int vf59() __asm__("FUN_08fe1334");
    virtual int vf60() __asm__("FUN_08fe1348");
    virtual int vf61() __asm__("FUN_08fe135c");
    virtual int vf62() __asm__("FUN_08fe1370");
    virtual int vf63() __asm__("FUN_08fe1384");
    virtual int vf64() __asm__("FUN_08fe1398");
    virtual int vf65() __asm__("FUN_08fe13ac");
    virtual int vf66() __asm__("FUN_08fe13c0");
    virtual int vf67() __asm__("FUN_08fe13d4");
    virtual int vf68() __asm__("FUN_08fe13e8");
    virtual int vf69() __asm__("FUN_08fe13fc");
    virtual int vf70() __asm__("FUN_08fe1410");
    virtual int vf71() __asm__("FUN_08fe1424");
    virtual int vf72() __asm__("FUN_08fe1438");
    virtual int vf73() __asm__("FUN_08fe144c");
    virtual int vf74() __asm__("FUN_08fe1460");
    virtual int vf75() __asm__("FUN_08fe1474");
    virtual int vf76() __asm__("FUN_08fe1488");
    virtual int vf77() __asm__("FUN_08fe149c");
    virtual int vf78() __asm__("FUN_08fe14b0");
    virtual int vf79() __asm__("FUN_08fe14c4");
    virtual int vf80() __asm__("FUN_08fe14d8");
    virtual int vf81() __asm__("FUN_08fe14ec");
    virtual int vf82() __asm__("FUN_08fe1500");
    virtual int vf83() __asm__("FUN_08fe1514");
    virtual int vf84() __asm__("FUN_08fe1528");
    virtual int vf85() __asm__("FUN_08fe153c");
    virtual int vf86() __asm__("FUN_08fe1550");
    virtual int vf87() __asm__("FUN_08fe1564");
    virtual int vf88() __asm__("FUN_08fe1578");
    virtual int vf89() __asm__("FUN_08fe158c");
    virtual int vf90() __asm__("FUN_08fe15a0");
    virtual int vf91() __asm__("FUN_08fe15b4");
    virtual int vf92() __asm__("FUN_08fe15c8");
    virtual int vf93() __asm__("FUN_08fe15dc");
    virtual int vf94() __asm__("FUN_08fe15f0");
    virtual int vf95() __asm__("FUN_08fe1604");
    virtual int vf96() __asm__("FUN_08fe1618");
    virtual int vf97() __asm__("FUN_08fe162c");
    virtual int vf98() __asm__("FUN_08fe1640");
    virtual int vf99() __asm__("FUN_08fe1654");
    virtual int vf100() __asm__("FUN_08fe1668");
    virtual int vf101() __asm__("FUN_08fe167c");
    virtual int vf102() __asm__("FUN_08fe1690");
    virtual int vf103() __asm__("FUN_08fe16a4");
    virtual int vf104() __asm__("FUN_08fe16b8");
    virtual int vf105() __asm__("FUN_08fe16cc");
    virtual int vf106() __asm__("FUN_08fe16e0");
    virtual int vf107() __asm__("FUN_08fe16f4");
    virtual int vf108() __asm__("FUN_08fe1708");
    virtual int vf109() __asm__("FUN_08fe171c");
    virtual int vf110() __asm__("FUN_08fe1730");
    virtual int vf111() __asm__("FUN_08fe1744");
    virtual void notify1() __asm__("FUN_08fe1764");
    virtual void notify2() __asm__("FUN_08fe1780");

    int requestAntennaState() __asm__("FUN_0895c3d0");

private:
    CSGTelephonyDevicePhoneClientBaseBroker *m_broker;
    int m_24;
};

#endif
