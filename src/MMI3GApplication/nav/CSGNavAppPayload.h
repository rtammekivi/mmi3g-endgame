#ifndef CSGNAVAPPPAYLOAD_H
#define CSGNAVAPPPAYLOAD_H

#pragma interface

#include "CHBString.h"

class CMostStream;
class CHBInputStream;

enum ENavPayloadModeA { PayloadModeA_Default };

class CNavPayloadListA {
public:
    CMostStream &write(CMostStream &stream) const __asm__("FUN_0817975c");
    CHBInputStream &read(CHBInputStream &stream) __asm__("FUN_0817a048");

private:
    int m_data[6];
};

struct SNavPayloadAreaA {
    int m_data[3];
};

enum ENavPayloadModeB { PayloadModeB_Default };

enum ENavPayloadModeC { PayloadModeC_Default };

enum ENavPayloadModeD { PayloadModeD_Default };

class CNavPayloadListB {
public:
    CMostStream &write(CMostStream &stream) const __asm__("FUN_080ec7f4");
    CHBInputStream &read(CHBInputStream &stream) __asm__("FUN_080ec98c");

private:
    int m_data[4];
};

struct SNavPayloadAreaB {
    int m_data[8];
};

struct SNavPayloadAreaC {
    int m_data[2];
};

struct SNavPayloadAreaD {
    int m_data[22];
};

struct SNavPayloadAreaE {
    int m_data[34];
};

struct SNavPayloadAreaF {
    int m_data[25];
};

enum ENavPayloadModeE { PayloadModeE_Default };

struct SNavPayloadAreaG {
    int m_data[6];
};

class CNavPayloadListC {
public:
    CMostStream &write(CMostStream &stream) const __asm__("FUN_081095c8");
    CHBInputStream &read(CHBInputStream &stream) __asm__("FUN_08109e5c");

private:
    int m_data[95];
};

struct SNavPayloadAreaH {
    int m_data[4];
};

class CNavPayloadListD {
public:
    CMostStream &write(CMostStream &stream) const __asm__("FUN_08109560");
    CHBInputStream &read(CHBInputStream &stream) __asm__("FUN_0810a768");

private:
    int m_data[16];
};

class CNavPayloadListE {
public:
    CMostStream &write(CMostStream &stream) const __asm__("FUN_081797c4");
    CHBInputStream &read(CHBInputStream &stream) __asm__("FUN_0817a18c");

private:
    int m_data[21];
};

struct SNavPayloadAreaI {
    int m_data[4];
};

struct SNavPayloadAreaJ {
    int m_data[6];
};

enum ENavPayloadModeF { PayloadModeF_Default };

struct SNavPayloadAreaK {
    int m_data[3];
};

enum ENavPayloadModeG { PayloadModeG_Default };

class CNavPayloadListF {
public:
    CMostStream &write(CMostStream &stream) const __asm__("FUN_0817982c");
    CHBInputStream &read(CHBInputStream &stream) __asm__("FUN_0817a420");

private:
    int m_data[137];
};

struct SNavPayloadAreaL {
    int m_data[5];
};

struct SNavPayloadAreaM {
    int m_data[7];
};

struct SNavPayloadAreaN {
    int m_data[43];
};

class CNavPayloadListG {
public:
    CMostStream &write(CMostStream &stream) const __asm__("FUN_0814f014");
    CHBInputStream &read(CHBInputStream &stream) __asm__("FUN_0814ef20");

private:
    int m_data[29];
};

class CNavPayloadListH {
public:
    CMostStream &write(CMostStream &stream) const __asm__("FUN_081798bc");
    CHBInputStream &read(CHBInputStream &stream) __asm__("FUN_0817a2d4");

private:
    int m_data[38];
};

struct SNavPayloadAreaO {
    int m_data[6];
};

class CSGNavAppPayload {
public:
    int m_isSet0;
    ENavPayloadModeA m_mode4;
    int m_isSet8;
    CNavPayloadListA m_list12;
    CNavPayloadListA m_list36;
    SNavPayloadAreaA m_area60;
    int m_isSet72;
    int m_isSet76;
    ENavPayloadModeB m_mode80;
    unsigned long m_value84;
    ENavPayloadModeC m_mode88;
    ENavPayloadModeD m_mode92;
    signed char m_flag96;
    CNavPayloadListB m_list100;
    SNavPayloadAreaB m_area116;
    int m_isSet148;
    int m_isSet152;
    int m_isSet156;
    int m_isSet160;
    int m_isSet164;
    int m_isSet168;
    int m_isSet172;
    CHBString m_name176;
    unsigned long m_value180;
    SNavPayloadAreaC m_area184;
    int m_isSet192;
    int m_isSet196;
    int m_isSet200;
    unsigned long m_value204;
    unsigned long m_value208;
    int m_isSet212;
    int m_isSet216;
    CHBString m_name220;
    SNavPayloadAreaD m_area224;
    unsigned long m_value312;
    int m_isSet316;
    int m_isSet320;
    int m_isSet324;
    SNavPayloadAreaE m_area328;
    CHBString m_name464;
    SNavPayloadAreaB m_area468;
    unsigned long m_value500;
    SNavPayloadAreaB m_area504;
    int m_isSet536;
    int m_isSet540;
    int m_isSet544;
    int m_isSet548;
    int m_isSet552;
    int m_isSet556;
    SNavPayloadAreaF m_area560;
    ENavPayloadModeE m_mode660;
    int m_isSet664;
    CHBString m_name668;
    SNavPayloadAreaD m_area672;
    unsigned long m_value760;
    SNavPayloadAreaE m_area764;
    CHBString m_name900;
    SNavPayloadAreaG m_area904;
    CNavPayloadListC m_list928;
    int m_isSet1308;
    int m_isSet1312;
    SNavPayloadAreaH m_area1316;
    CNavPayloadListD m_list1332;
    CNavPayloadListC m_list1396;
    CNavPayloadListE m_list1776;
    CNavPayloadListC m_list1860;
    unsigned long m_value2240;
    signed char m_flag2244;
    unsigned long m_value2248;
    unsigned long m_value2252;
    unsigned long m_value2256;
    SNavPayloadAreaI m_area2260;
    SNavPayloadAreaJ m_area2276;
    SNavPayloadAreaJ m_area2300;
    unsigned long m_value2324;
    CNavPayloadListC m_list2328;
    SNavPayloadAreaE m_area2708;
    CNavPayloadListC m_list2844;
    SNavPayloadAreaG m_area3224;
    CHBString m_name3248;
    SNavPayloadAreaA m_area3252;
    ENavPayloadModeF m_mode3264;
    SNavPayloadAreaK m_area3268;
    int m_isSet3280;
    SNavPayloadAreaF m_area3284;
    SNavPayloadAreaA m_area3384;
    unsigned long m_value3396;
    unsigned long m_value3400;
    ENavPayloadModeG m_mode3404;
    CNavPayloadListF m_list3408;
    SNavPayloadAreaL m_area3956;
    SNavPayloadAreaM m_area3976;
    SNavPayloadAreaB m_area4004;
    SNavPayloadAreaN m_area4036;
    unsigned long m_value4208;
    CNavPayloadListG m_list4212;
    SNavPayloadAreaF m_area4328;
    CNavPayloadListH m_list4428;
    SNavPayloadAreaE m_area4580;
    unsigned long m_value4716;
    unsigned long m_value4720;
    SNavPayloadAreaF m_area4724;
    CHBString m_name4824;
    SNavPayloadAreaO m_area4828;
    unsigned long m_value4852;
    SNavPayloadAreaO m_area4856;
    unsigned long m_value4880;
    unsigned m_count4884;
};

CMostStream &operator<<(CMostStream &stream, const CSGNavAppPayload &settings) __asm__("FUN_08179924");
CHBInputStream &operator>>(CHBInputStream &stream, CSGNavAppPayload &settings) __asm__("FUN_0817a498");
CMostStream &operator<<(CMostStream &stream, const int &value) __asm__("FUN_0805edb2");
CMostStream &operator<<(CMostStream &stream, const ENavPayloadModeA &value) __asm__("FUN_0817907e");
CMostStream &operator<<(CMostStream &stream, const SNavPayloadAreaA &value) __asm__("FUN_0833ea28");
CMostStream &operator<<(CMostStream &stream, const ENavPayloadModeB &value) __asm__("FUN_081092ca");
CMostStream &operator<<(CMostStream &stream, const unsigned long &value) __asm__("FUN_0805e9f6");
CMostStream &operator<<(CMostStream &stream, const ENavPayloadModeC &value) __asm__("FUN_08109306");
CMostStream &operator<<(CMostStream &stream, const ENavPayloadModeD &value) __asm__("FUN_08108e12");
CMostStream &operator<<(CMostStream &stream, const signed char &value) __asm__("FUN_0805e97e");
CMostStream &operator<<(CMostStream &stream, const SNavPayloadAreaB &value) __asm__("FUN_08344ab0");
CMostStream &operator<<(CMostStream &stream, const CHBString &value) __asm__("FUN_08077954");
CMostStream &operator<<(CMostStream &stream, const SNavPayloadAreaC &value) __asm__("FUN_08146f78");
CMostStream &operator<<(CMostStream &stream, const SNavPayloadAreaD &value) __asm__("FUN_08141eb0");
CMostStream &operator<<(CMostStream &stream, const SNavPayloadAreaE &value) __asm__("FUN_0833f2cc");
CMostStream &operator<<(CMostStream &stream, const SNavPayloadAreaF &value) __asm__("FUN_08344f78");
CMostStream &operator<<(CMostStream &stream, const ENavPayloadModeE &value) __asm__("FUN_0813ecfa");
CMostStream &operator<<(CMostStream &stream, const SNavPayloadAreaG &value) __asm__("FUN_083412bc");
CMostStream &operator<<(CMostStream &stream, const SNavPayloadAreaH &value) __asm__("FUN_08108f3e");
CMostStream &operator<<(CMostStream &stream, const SNavPayloadAreaI &value) __asm__("FUN_08108dd6");
CMostStream &operator<<(CMostStream &stream, const SNavPayloadAreaJ &value) __asm__("FUN_0833fdec");
CMostStream &operator<<(CMostStream &stream, const ENavPayloadModeF &value) __asm__("FUN_08108d5e");
CMostStream &operator<<(CMostStream &stream, const SNavPayloadAreaK &value) __asm__("FUN_08108d9a");
CMostStream &operator<<(CMostStream &stream, const ENavPayloadModeG &value) __asm__("FUN_081790ba");
CMostStream &operator<<(CMostStream &stream, const SNavPayloadAreaL &value) __asm__("FUN_08109072");
CMostStream &operator<<(CMostStream &stream, const SNavPayloadAreaM &value) __asm__("FUN_081090ae");
CMostStream &operator<<(CMostStream &stream, const SNavPayloadAreaN &value) __asm__("FUN_08339d4c");
CMostStream &operator<<(CMostStream &stream, const SNavPayloadAreaO &value) __asm__("FUN_0807d92c");
CMostStream &operator<<(CMostStream &stream, const unsigned &value) __asm__("FUN_0806232e");
CHBInputStream &operator>>(CHBInputStream &stream, int &value) __asm__("FUN_0805ed94");
CHBInputStream &operator>>(CHBInputStream &stream, ENavPayloadModeA &value) __asm__("FUN_08179060");
CHBInputStream &operator>>(CHBInputStream &stream, SNavPayloadAreaA &value) __asm__("FUN_0833e9f0");
CHBInputStream &operator>>(CHBInputStream &stream, ENavPayloadModeB &value) __asm__("FUN_081092ac");
CHBInputStream &operator>>(CHBInputStream &stream, unsigned long &value) __asm__("FUN_0805e9d8");
CHBInputStream &operator>>(CHBInputStream &stream, ENavPayloadModeC &value) __asm__("FUN_081092e8");
CHBInputStream &operator>>(CHBInputStream &stream, ENavPayloadModeD &value) __asm__("FUN_08108df4");
CHBInputStream &operator>>(CHBInputStream &stream, signed char &value) __asm__("FUN_0805e960");
CHBInputStream &operator>>(CHBInputStream &stream, SNavPayloadAreaB &value) __asm__("FUN_08344a24");
CHBInputStream &operator>>(CHBInputStream &stream, CHBString &value) __asm__("FUN_0807809c");
CHBInputStream &operator>>(CHBInputStream &stream, SNavPayloadAreaC &value) __asm__("FUN_08146f48");
CHBInputStream &operator>>(CHBInputStream &stream, SNavPayloadAreaD &value) __asm__("FUN_08141e6c");
CHBInputStream &operator>>(CHBInputStream &stream, SNavPayloadAreaE &value) __asm__("FUN_0833f22c");
CHBInputStream &operator>>(CHBInputStream &stream, SNavPayloadAreaF &value) __asm__("FUN_08344f30");
CHBInputStream &operator>>(CHBInputStream &stream, ENavPayloadModeE &value) __asm__("FUN_0813ecdc");
CHBInputStream &operator>>(CHBInputStream &stream, SNavPayloadAreaG &value) __asm__("FUN_083415cc");
CHBInputStream &operator>>(CHBInputStream &stream, SNavPayloadAreaH &value) __asm__("FUN_08108f20");
CHBInputStream &operator>>(CHBInputStream &stream, SNavPayloadAreaI &value) __asm__("FUN_08108db8");
CHBInputStream &operator>>(CHBInputStream &stream, SNavPayloadAreaJ &value) __asm__("FUN_083400b4");
CHBInputStream &operator>>(CHBInputStream &stream, ENavPayloadModeF &value) __asm__("FUN_08108d40");
CHBInputStream &operator>>(CHBInputStream &stream, SNavPayloadAreaK &value) __asm__("FUN_08108d7c");
CHBInputStream &operator>>(CHBInputStream &stream, ENavPayloadModeG &value) __asm__("FUN_0817909c");
CHBInputStream &operator>>(CHBInputStream &stream, SNavPayloadAreaL &value) __asm__("FUN_08109054");
CHBInputStream &operator>>(CHBInputStream &stream, SNavPayloadAreaM &value) __asm__("FUN_08109090");
CHBInputStream &operator>>(CHBInputStream &stream, SNavPayloadAreaN &value) __asm__("FUN_08339d04");
CHBInputStream &operator>>(CHBInputStream &stream, SNavPayloadAreaO &value) __asm__("FUN_0807daf4");
CHBInputStream &operator>>(CHBInputStream &stream, unsigned &value) __asm__("FUN_08062310");

#endif
