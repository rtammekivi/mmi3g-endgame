#ifndef CSGNAVAPPREQUESTPAYLOAD_H
#define CSGNAVAPPREQUESTPAYLOAD_H

#pragma interface

#include "CHBString.h"

class CMostStream;
class CHBInputStream;

enum ENavRequestModeA { RequestModeA_Default };

struct SNavRequestAreaA {
    int m_data[25];
};

class CNavRequestListA {
public:
    CMostStream &write(CMostStream &stream) const __asm__("FUN_0814f014");
    CHBInputStream &read(CHBInputStream &stream) __asm__("FUN_0814ef20");

private:
    int m_data[29];
};

struct SNavRequestAreaB {
    int m_data[34];
};

class CNavRequestListB {
public:
    CMostStream &write(CMostStream &stream) const __asm__("FUN_081798bc");
    CHBInputStream &read(CHBInputStream &stream) __asm__("FUN_0817a2d4");

private:
    int m_data[38];
};

struct SNavRequestAreaC {
    int m_data[8];
};

struct SNavRequestAreaD {
    int m_data[3];
};

enum ENavRequestModeB { RequestModeB_Default };

enum ENavRequestModeC { RequestModeC_Default };

enum ENavRequestModeD { RequestModeD_Default };

enum ENavRequestModeE { RequestModeE_Default };

struct SNavRequestAreaE {
    int m_data[6];
};

enum ENavRequestModeF { RequestModeF_Default };

struct SNavRequestAreaF {
    int m_data[2];
};

enum ENavRequestModeG { RequestModeG_Default };

class CSGNavAppRequestPayload {
public:
    int m_isSet0;
    ENavRequestModeA m_mode4;
    int m_isSet8;
    unsigned long m_value12;
    SNavRequestAreaA m_area16;
    CHBString m_name116;
    unsigned long m_value120;
    CNavRequestListA m_list124;
    SNavRequestAreaB m_area240;
    CNavRequestListB m_list376;
    SNavRequestAreaC m_area528;
    CHBString m_name560;
    SNavRequestAreaD m_area564;
    int m_isSet576;
    ENavRequestModeB m_mode580;
    ENavRequestModeC m_mode584;
    signed char m_flag588;
    ENavRequestModeD m_mode592;
    int m_isSet596;
    unsigned m_count600;
    unsigned m_count604;
    unsigned m_count608;
    unsigned m_count612;
    int m_isSet616;
    ENavRequestModeE m_mode620;
    SNavRequestAreaC m_area624;
    int m_isSet656;
    SNavRequestAreaE m_area660;
    CHBString m_name684;
    CHBString m_name688;
    int m_isSet692;
    int m_isSet696;
    unsigned long m_value700;
    CHBString m_name704;
    int m_isSet708;
    int m_isSet712;
    int m_isSet716;
    unsigned long m_value720;
    unsigned long m_value724;
    CHBString m_name728;
    int m_isSet732;
    int m_isSet736;
    int m_isSet740;
    int m_isSet744;
    unsigned long m_value748;
    int m_isSet752;
    int m_isSet756;
    ENavRequestModeF m_mode760;
    SNavRequestAreaF m_area764;
    SNavRequestAreaC m_area772;
    unsigned long m_value804;
    unsigned long m_value808;
    int m_isSet812;
    unsigned long m_value816;
    SNavRequestAreaC m_area820;
    SNavRequestAreaE m_area852;
    int m_isSet876;
    int m_isSet880;
    unsigned long m_value884;
    SNavRequestAreaA m_area888;
    int m_isSet988;
    SNavRequestAreaD m_area992;
    int m_isSet1004;
    int m_isSet1008;
    unsigned long m_value1012;
    int m_isSet1016;
    ENavRequestModeG m_mode1020;
};

CMostStream &operator<<(CMostStream &stream, const CSGNavAppRequestPayload &settings) __asm__("FUN_0817bb84");
CHBInputStream &operator>>(CHBInputStream &stream, CSGNavAppRequestPayload &settings) __asm__("FUN_0817bf74");
CMostStream &operator<<(CMostStream &stream, const int &value) __asm__("FUN_0805edb2");
CMostStream &operator<<(CMostStream &stream, const ENavRequestModeA &value) __asm__("FUN_0817907e");
CMostStream &operator<<(CMostStream &stream, const unsigned long &value) __asm__("FUN_0805e9f6");
CMostStream &operator<<(CMostStream &stream, const SNavRequestAreaA &value) __asm__("FUN_08344f78");
CMostStream &operator<<(CMostStream &stream, const CHBString &value) __asm__("FUN_08077954");
CMostStream &operator<<(CMostStream &stream, const SNavRequestAreaB &value) __asm__("FUN_0833f2cc");
CMostStream &operator<<(CMostStream &stream, const SNavRequestAreaC &value) __asm__("FUN_08344ab0");
CMostStream &operator<<(CMostStream &stream, const SNavRequestAreaD &value) __asm__("FUN_0833ea28");
CMostStream &operator<<(CMostStream &stream, const ENavRequestModeB &value) __asm__("FUN_081092ca");
CMostStream &operator<<(CMostStream &stream, const ENavRequestModeC &value) __asm__("FUN_0810c4ba");
CMostStream &operator<<(CMostStream &stream, const signed char &value) __asm__("FUN_0805e97e");
CMostStream &operator<<(CMostStream &stream, const ENavRequestModeD &value) __asm__("FUN_0817b86e");
CMostStream &operator<<(CMostStream &stream, const unsigned &value) __asm__("FUN_0806232e");
CMostStream &operator<<(CMostStream &stream, const ENavRequestModeE &value) __asm__("FUN_08108e12");
CMostStream &operator<<(CMostStream &stream, const SNavRequestAreaE &value) __asm__("FUN_0807d92c");
CMostStream &operator<<(CMostStream &stream, const ENavRequestModeF &value) __asm__("FUN_0817b832");
CMostStream &operator<<(CMostStream &stream, const SNavRequestAreaF &value) __asm__("FUN_083406c4");
CMostStream &operator<<(CMostStream &stream, const ENavRequestModeG &value) __asm__("FUN_0810c47e");
CHBInputStream &operator>>(CHBInputStream &stream, int &value) __asm__("FUN_0805ed94");
CHBInputStream &operator>>(CHBInputStream &stream, ENavRequestModeA &value) __asm__("FUN_08179060");
CHBInputStream &operator>>(CHBInputStream &stream, unsigned long &value) __asm__("FUN_0805e9d8");
CHBInputStream &operator>>(CHBInputStream &stream, SNavRequestAreaA &value) __asm__("FUN_08344f30");
CHBInputStream &operator>>(CHBInputStream &stream, CHBString &value) __asm__("FUN_0807809c");
CHBInputStream &operator>>(CHBInputStream &stream, SNavRequestAreaB &value) __asm__("FUN_0833f22c");
CHBInputStream &operator>>(CHBInputStream &stream, SNavRequestAreaC &value) __asm__("FUN_08344a24");
CHBInputStream &operator>>(CHBInputStream &stream, SNavRequestAreaD &value) __asm__("FUN_0833e9f0");
CHBInputStream &operator>>(CHBInputStream &stream, ENavRequestModeB &value) __asm__("FUN_081092ac");
CHBInputStream &operator>>(CHBInputStream &stream, ENavRequestModeC &value) __asm__("FUN_0810c49c");
CHBInputStream &operator>>(CHBInputStream &stream, signed char &value) __asm__("FUN_0805e960");
CHBInputStream &operator>>(CHBInputStream &stream, ENavRequestModeD &value) __asm__("FUN_0817b850");
CHBInputStream &operator>>(CHBInputStream &stream, unsigned &value) __asm__("FUN_08062310");
CHBInputStream &operator>>(CHBInputStream &stream, ENavRequestModeE &value) __asm__("FUN_08108df4");
CHBInputStream &operator>>(CHBInputStream &stream, SNavRequestAreaE &value) __asm__("FUN_0807daf4");
CHBInputStream &operator>>(CHBInputStream &stream, ENavRequestModeF &value) __asm__("FUN_0817b814");
CHBInputStream &operator>>(CHBInputStream &stream, SNavRequestAreaF &value) __asm__("FUN_08340694");
CHBInputStream &operator>>(CHBInputStream &stream, ENavRequestModeG &value) __asm__("FUN_0810c460");

#endif
