#ifndef CSGMAPVIEWSETTINGS_H
#define CSGMAPVIEWSETTINGS_H

#pragma interface

#include "CHBString.h"

class CMostStream;
class CHBInputStream;

struct SMapViewAreaA {
    int m_data[4];
};

struct SMapViewAreaB {
    int m_data[6];
};

enum EMapViewModeA { ViewModeA_Default };

enum EMapViewModeB { ViewModeB_Default };

struct SMapViewAreaC {
    int m_data[4];
};

enum EMapViewModeC { ViewModeC_Default };

enum EMapViewModeD { ViewModeD_Default };

enum EMapViewModeE { ViewModeE_Default };

struct SMapViewAreaD {
    int m_data[2];
};

class CMapViewListA {
public:
    CMostStream &write(CMostStream &stream) const __asm__("FUN_08169334");
    CHBInputStream &read(CHBInputStream &stream) __asm__("FUN_0816957c");

private:
    int m_data[4];
};

enum EMapViewModeF { ViewModeF_Default };

struct SMapViewAreaE {
    int m_data[8];
};

enum EMapViewModeG { ViewModeG_Default };

enum EMapViewModeH { ViewModeH_Default };

struct SMapViewAreaF {
    int m_data[2];
};

struct SMapViewAreaG {
    int m_data[5];
};

enum EMapViewModeI { ViewModeI_Default };

class CMapViewListB {
public:
    CMostStream &write(CMostStream &stream) const __asm__("FUN_0816b1f8");
    CHBInputStream &read(CHBInputStream &stream) __asm__("FUN_0816badc");

private:
    int m_data[6];
};

class CMapViewListC {
public:
    CMostStream &write(CMostStream &stream) const __asm__("FUN_081697d8");
    CHBInputStream &read(CHBInputStream &stream) __asm__("FUN_08169ee0");

private:
    int m_data[5];
};

enum EMapViewModeJ { ViewModeJ_Default };

class CMapViewListD {
public:
    CMostStream &write(CMostStream &stream) const __asm__("FUN_0816b260");
    CHBInputStream &read(CHBInputStream &stream) __asm__("FUN_0816bb50");

private:
    int m_data[8];
};

class CMapViewListE {
public:
    CMostStream &write(CMostStream &stream) const __asm__("FUN_0816b2c8");
    CHBInputStream &read(CHBInputStream &stream) __asm__("FUN_0816bd00");

private:
    int m_data[11];
};

class CMapViewListF {
public:
    CMostStream &write(CMostStream &stream) const __asm__("FUN_080ec7f4");
    CHBInputStream &read(CHBInputStream &stream) __asm__("FUN_080ec98c");

private:
    int m_data[4];
};

class CMapViewListG {
public:
    CMostStream &write(CMostStream &stream) const __asm__("FUN_08169868");
    CHBInputStream &read(CHBInputStream &stream) __asm__("FUN_08169f54");

private:
    int m_data[5];
};

class CMapViewListH {
public:
    CMostStream &write(CMostStream &stream) const __asm__("FUN_0816b330");
    CHBInputStream &read(CHBInputStream &stream) __asm__("FUN_0816bd74");

private:
    int m_data[10];
};

struct SMapViewAreaH {
    int m_data[2];
};

enum EMapViewModeK { ViewModeK_Default };

class CMapViewListI {
public:
    CMostStream &write(CMostStream &stream) const __asm__("FUN_0816b398");
    CHBInputStream &read(CHBInputStream &stream) __asm__("FUN_0816be88");

private:
    int m_data[6];
};

class CMapViewListJ {
public:
    CMostStream &write(CMostStream &stream) const __asm__("FUN_08169938");
    CHBInputStream &read(CHBInputStream &stream) __asm__("FUN_0816a1ac");

private:
    int m_data[6];
};

class CMapViewListK {
public:
    CMostStream &write(CMostStream &stream) const __asm__("FUN_0816b400");
    CHBInputStream &read(CHBInputStream &stream) __asm__("FUN_0816c044");

private:
    int m_data[6];
};

class CSGMapViewSettings {
public:
    signed char m_flag0;
    SMapViewAreaA m_area4;
    SMapViewAreaA m_area20;
    int m_isSet36;
    int m_isSet40;
    signed char m_flag44;
    SMapViewAreaB m_area48;
    EMapViewModeA m_mode72;
    signed char m_flag76;
    EMapViewModeB m_mode80;
    SMapViewAreaC m_area84;
    EMapViewModeC m_mode100;
    EMapViewModeD m_mode104;
    EMapViewModeE m_mode108;
    SMapViewAreaD m_area112;
    CMapViewListA m_list120;
    EMapViewModeF m_mode136;
    unsigned m_count140;
    SMapViewAreaE m_area144;
    SMapViewAreaE m_area176;
    SMapViewAreaE m_area208;
    unsigned m_count240;
    unsigned short m_id244;
    EMapViewModeG m_mode248;
    SMapViewAreaD m_area252;
    EMapViewModeH m_mode260;
    signed char m_flag264;
    int m_isSet268;
    unsigned m_count272;
    unsigned short m_id276;
    SMapViewAreaE m_area280;
    short m_level312;
    short m_level314;
    SMapViewAreaF m_area316;
    SMapViewAreaF m_area324;
    SMapViewAreaF m_area332;
    signed char m_flag340;
    unsigned long m_value344;
    unsigned long m_value348;
    SMapViewAreaF m_area352;
    unsigned m_count360;
    SMapViewAreaF m_area364;
    int m_isSet372;
    int m_isSet376;
    unsigned long m_value380;
    unsigned long m_value384;
    signed char m_flag388;
    unsigned long long m_time392;
    SMapViewAreaG m_area400;
    int m_isSet420;
    SMapViewAreaD m_area424;
    short m_level432;
    short m_level434;
    short m_level436;
    unsigned m_count440;
    EMapViewModeI m_mode444;
    int m_isSet448;
    int m_isSet452;
    unsigned short m_id456;
    unsigned short m_id458;
    CMapViewListB m_list460;
    CMapViewListC m_list484;
    EMapViewModeJ m_mode504;
    CMapViewListD m_list508;
    short m_level540;
    CMapViewListE m_list544;
    int m_isSet588;
    CMapViewListF m_list592;
    unsigned long m_value608;
    unsigned m_count612;
    unsigned short m_id616;
    unsigned m_count620;
    CMapViewListG m_list624;
    CMapViewListG m_list644;
    int m_isSet664;
    CMapViewListH m_list668;
    SMapViewAreaH m_area708;
    EMapViewModeK m_mode716;
    signed char m_flag720;
    CHBString m_name724;
    unsigned long m_value728;
    unsigned m_count732;
    unsigned long long m_time736;
    CMapViewListI m_list744;
    int m_isSet768;
    int m_isSet772;
    CMapViewListJ m_list776;
    CMapViewListK m_list800;
};

CMostStream &operator<<(CMostStream &stream, const CSGMapViewSettings &settings) __asm__("FUN_0816b468");
CHBInputStream &operator>>(CHBInputStream &stream, CSGMapViewSettings &settings) __asm__("FUN_0816c0b8");
CMostStream &operator<<(CMostStream &stream, const signed char &value) __asm__("FUN_0805e97e");
CMostStream &operator<<(CMostStream &stream, const SMapViewAreaA &value) __asm__("FUN_08d664b8");
CMostStream &operator<<(CMostStream &stream, const int &value) __asm__("FUN_0805edb2");
CMostStream &operator<<(CMostStream &stream, const SMapViewAreaB &value) __asm__("FUN_08d31610");
CMostStream &operator<<(CMostStream &stream, const EMapViewModeA &value) __asm__("FUN_08168ed6");
CMostStream &operator<<(CMostStream &stream, const EMapViewModeB &value) __asm__("FUN_08168e9a");
CMostStream &operator<<(CMostStream &stream, const SMapViewAreaC &value) __asm__("FUN_08d6680c");
CMostStream &operator<<(CMostStream &stream, const EMapViewModeC &value) __asm__("FUN_08168daa");
CMostStream &operator<<(CMostStream &stream, const EMapViewModeD &value) __asm__("FUN_0816ac3e");
CMostStream &operator<<(CMostStream &stream, const EMapViewModeE &value) __asm__("FUN_08168e5e");
CMostStream &operator<<(CMostStream &stream, const SMapViewAreaD &value) __asm__("FUN_083406c4");
CMostStream &operator<<(CMostStream &stream, const EMapViewModeF &value) __asm__("FUN_08168d6e");
CMostStream &operator<<(CMostStream &stream, const unsigned &value) __asm__("FUN_0806232e");
CMostStream &operator<<(CMostStream &stream, const SMapViewAreaE &value) __asm__("FUN_08344ab0");
CMostStream &operator<<(CMostStream &stream, const unsigned short &value) __asm__("FUN_0810f3ba");
CMostStream &operator<<(CMostStream &stream, const EMapViewModeG &value) __asm__("FUN_08168de6");
CMostStream &operator<<(CMostStream &stream, const EMapViewModeH &value) __asm__("FUN_0816ac02");
CMostStream &operator<<(CMostStream &stream, const short &value) __asm__("FUN_0805e9ba");
CMostStream &operator<<(CMostStream &stream, const SMapViewAreaF &value) __asm__("FUN_08d66394");
CMostStream &operator<<(CMostStream &stream, const unsigned long &value) __asm__("FUN_0805e9f6");
CMostStream &operator<<(CMostStream &stream, const unsigned long long &value) __asm__("FUN_0810f3f6");
CMostStream &operator<<(CMostStream &stream, const SMapViewAreaG &value) __asm__("FUN_08d67400");
CMostStream &operator<<(CMostStream &stream, const EMapViewModeI &value) __asm__("FUN_0816abc6");
CMostStream &operator<<(CMostStream &stream, const EMapViewModeJ &value) __asm__("FUN_0816ac7a");
CMostStream &operator<<(CMostStream &stream, const SMapViewAreaH &value) __asm__("FUN_0816acc0");
CMostStream &operator<<(CMostStream &stream, const EMapViewModeK &value) __asm__("FUN_08168e22");
CMostStream &operator<<(CMostStream &stream, const CHBString &value) __asm__("FUN_08077954");
CHBInputStream &operator>>(CHBInputStream &stream, signed char &value) __asm__("FUN_0805e960");
CHBInputStream &operator>>(CHBInputStream &stream, SMapViewAreaA &value) __asm__("FUN_08d664f8");
CHBInputStream &operator>>(CHBInputStream &stream, int &value) __asm__("FUN_0805ed94");
CHBInputStream &operator>>(CHBInputStream &stream, SMapViewAreaB &value) __asm__("FUN_08d31660");
CHBInputStream &operator>>(CHBInputStream &stream, EMapViewModeA &value) __asm__("FUN_08168eb8");
CHBInputStream &operator>>(CHBInputStream &stream, EMapViewModeB &value) __asm__("FUN_08168e7c");
CHBInputStream &operator>>(CHBInputStream &stream, SMapViewAreaC &value) __asm__("FUN_08d6684c");
CHBInputStream &operator>>(CHBInputStream &stream, EMapViewModeC &value) __asm__("FUN_08168d8c");
CHBInputStream &operator>>(CHBInputStream &stream, EMapViewModeD &value) __asm__("FUN_0816ac20");
CHBInputStream &operator>>(CHBInputStream &stream, EMapViewModeE &value) __asm__("FUN_08168e40");
CHBInputStream &operator>>(CHBInputStream &stream, SMapViewAreaD &value) __asm__("FUN_08340694");
CHBInputStream &operator>>(CHBInputStream &stream, EMapViewModeF &value) __asm__("FUN_08168d50");
CHBInputStream &operator>>(CHBInputStream &stream, unsigned &value) __asm__("FUN_08062310");
CHBInputStream &operator>>(CHBInputStream &stream, SMapViewAreaE &value) __asm__("FUN_08344a24");
CHBInputStream &operator>>(CHBInputStream &stream, unsigned short &value) __asm__("FUN_0810f39c");
CHBInputStream &operator>>(CHBInputStream &stream, EMapViewModeG &value) __asm__("FUN_08168dc8");
CHBInputStream &operator>>(CHBInputStream &stream, EMapViewModeH &value) __asm__("FUN_0816abe4");
CHBInputStream &operator>>(CHBInputStream &stream, short &value) __asm__("FUN_0805e99c");
CHBInputStream &operator>>(CHBInputStream &stream, SMapViewAreaF &value) __asm__("FUN_08d663c4");
CHBInputStream &operator>>(CHBInputStream &stream, unsigned long &value) __asm__("FUN_0805e9d8");
CHBInputStream &operator>>(CHBInputStream &stream, unsigned long long &value) __asm__("FUN_0810f3d8");
CHBInputStream &operator>>(CHBInputStream &stream, SMapViewAreaG &value) __asm__("FUN_08d673b8");
CHBInputStream &operator>>(CHBInputStream &stream, EMapViewModeI &value) __asm__("FUN_0816aba8");
CHBInputStream &operator>>(CHBInputStream &stream, EMapViewModeJ &value) __asm__("FUN_0816ac5c");
CHBInputStream &operator>>(CHBInputStream &stream, SMapViewAreaH &value) __asm__("FUN_0816ac98");
CHBInputStream &operator>>(CHBInputStream &stream, EMapViewModeK &value) __asm__("FUN_08168e04");
CHBInputStream &operator>>(CHBInputStream &stream, CHBString &value) __asm__("FUN_0807809c");

#endif
