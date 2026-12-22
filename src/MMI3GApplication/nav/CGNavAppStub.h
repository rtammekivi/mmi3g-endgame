#ifndef CGNAVAPPSTUB_H
#define CGNAVAPPSTUB_H

#pragma interface

#include "CGNavStubBase.h"
#include "CNavLocation.h"
#include "CHBString.h"

struct CGNavAppAttributeA {
    CGNavAppAttributeA();
    ~CGNavAppAttributeA();
    CGNavAppAttributeA &operator=(const CGNavAppAttributeA &other) __asm__("FUN_08170154");
    int m_data[6];
};

struct CGNavAppAttributeB {
    CGNavAppAttributeB();
    ~CGNavAppAttributeB();
    CGNavAppAttributeB &operator=(const CGNavAppAttributeB &other) __asm__("FUN_0833e998");
    int m_data[3];
};

struct CGNavAppAttributeC {
    CGNavAppAttributeC();
    ~CGNavAppAttributeC();
    CGNavAppAttributeC &operator=(const CGNavAppAttributeC &other) __asm__("FUN_080d6bd4");
    int m_data[4];
};

struct CGNavAppAttributeD {
    CGNavAppAttributeD();
    ~CGNavAppAttributeD();
    CGNavAppAttributeD &operator=(const CGNavAppAttributeD &other) __asm__("FUN_0834498c");
    int m_data[8];
};

struct CGNavAppAttributeF {
    CGNavAppAttributeF();
    ~CGNavAppAttributeF();
    CGNavAppAttributeF &operator=(const CGNavAppAttributeF &other) __asm__("FUN_08147918");
    int m_data[2];
};

struct CGNavAppAttributeG {
    CGNavAppAttributeG();
    ~CGNavAppAttributeG();
    CGNavAppAttributeG &operator=(const CGNavAppAttributeG &other) __asm__("FUN_08140ab4");
    int m_data[22];
};

struct CGNavAppAttributeH {
    CGNavAppAttributeH();
    ~CGNavAppAttributeH();
    CGNavAppAttributeH &operator=(const CGNavAppAttributeH &other) __asm__("FUN_0833f170");
    int m_data[34];
};

struct CGNavAppAttributeI {
    CGNavAppAttributeI();
    ~CGNavAppAttributeI();
    CGNavAppAttributeI &operator=(const CGNavAppAttributeI &other) __asm__("FUN_08344ee0");
    int m_data[25];
};

struct CGNavAppAttributeJ {
    CGNavAppAttributeJ();
    ~CGNavAppAttributeJ();
    CGNavAppAttributeJ &operator=(const CGNavAppAttributeJ &other) __asm__("FUN_08341458");
    int m_data[6];
};

struct CGNavAppAttributeK {
    CGNavAppAttributeK();
    ~CGNavAppAttributeK();
    CGNavAppAttributeK &operator=(const CGNavAppAttributeK &other) __asm__("FUN_08100aec");
    int m_data[95];
};

struct CGNavAppAttributeL {
    CGNavAppAttributeL();
    CGNavAppAttributeL &operator=(const CGNavAppAttributeL &other) __asm__("FUN_0833574c");
    int m_data[4];
};

struct CGNavAppAttributeM {
    CGNavAppAttributeM();
    ~CGNavAppAttributeM();
    CGNavAppAttributeM &operator=(const CGNavAppAttributeM &other) __asm__("FUN_08101824");
    int m_data[16];
};

struct CGNavAppAttributeN {
    CGNavAppAttributeN();
    ~CGNavAppAttributeN();
    CGNavAppAttributeN &operator=(const CGNavAppAttributeN &other) __asm__("FUN_08170308");
    int m_data[21];
};

struct CGNavAppAttributeO {
    CGNavAppAttributeO();
    ~CGNavAppAttributeO();
    CGNavAppAttributeO &operator=(const CGNavAppAttributeO &other) __asm__("FUN_08345608");
    int m_data[4];
};

struct CGNavAppAttributeP {
    CGNavAppAttributeP();
    ~CGNavAppAttributeP();
    CGNavAppAttributeP &operator=(const CGNavAppAttributeP &other) __asm__("FUN_08340234");
    int m_data[6];
};

struct CGNavAppAttributeQ {
    CGNavAppAttributeQ();
    ~CGNavAppAttributeQ();
    CGNavAppAttributeQ &operator=(const CGNavAppAttributeQ &other) __asm__("FUN_083391e0");
    int m_data[1];
};

struct CGNavAppAttributeR {
    CGNavAppAttributeR();
    ~CGNavAppAttributeR();
    CGNavAppAttributeR &operator=(const CGNavAppAttributeR &other) __asm__("FUN_083392cc");
    int m_data[3];
};

struct CGNavAppAttributeS {
    CGNavAppAttributeS();
    ~CGNavAppAttributeS();
    CGNavAppAttributeS &operator=(const CGNavAppAttributeS &other) __asm__("FUN_08170348");
    int m_data[137];
};

struct CGNavAppAttributeT {
    CGNavAppAttributeT();
    ~CGNavAppAttributeT();
    CGNavAppAttributeT &operator=(const CGNavAppAttributeT &other) __asm__("FUN_0833c9e0");
    int m_data[5];
};

struct CGNavAppAttributeU {
    CGNavAppAttributeU();
    CGNavAppAttributeU &operator=(const CGNavAppAttributeU &other) __asm__("FUN_0833c806");
    int m_data[7];
};

struct CGNavAppAttributeV {
    CGNavAppAttributeV();
    ~CGNavAppAttributeV();
    CGNavAppAttributeV &operator=(const CGNavAppAttributeV &other) __asm__("FUN_08339cbc");
    int m_data[43];
};

struct CGNavAppAttributes {
    void setValue0(const int &value) { m_value0 = value; }
    void setValue4(const int &value) { m_value4 = value; }
    void setValue8(const int &value) { m_value8 = value; }
    void setAttribute12(const CGNavAppAttributeA &attribute) { m_attribute12 = attribute; }
    void setAttribute36(const CGNavAppAttributeA &attribute) { m_attribute36 = attribute; }
    void setAttribute60(const CGNavAppAttributeB &attribute) { m_attribute60 = attribute; }
    void setValue72(const int &value) { m_value72 = value; }
    void setValue76(const int &value) { m_value76 = value; }
    void setValue80(const int &value) { m_value80 = value; }
    void setValue84(const int &value) { m_value84 = value; }
    void setValue88(const int &value) { m_value88 = value; }
    void setValue92(const int &value) { m_value92 = value; }
    void setFlag96(const signed char &flag) { m_flag96 = flag; }
    void setAttribute100(const CGNavAppAttributeC &attribute) { m_attribute100 = attribute; }
    void setAttribute116(const CGNavAppAttributeD &attribute) { m_attribute116 = attribute; }
    void setValue148(const int &value) { m_value148 = value; }
    void setValue152(const int &value) { m_value152 = value; }
    void setValue156(const int &value) { m_value156 = value; }
    void setValue160(const int &value) { m_value160 = value; }
    void setValue164(const int &value) { m_value164 = value; }
    void setValue168(const int &value) { m_value168 = value; }
    void setValue172(const int &value) { m_value172 = value; }
    void setAttribute176(const CHBString &attribute) { m_attribute176 = attribute; }
    void setValue180(const int &value) { m_value180 = value; }
    void setAttribute184(const CGNavAppAttributeF &attribute) { m_attribute184 = attribute; }
    void setValue192(const int &value) { m_value192 = value; }
    void setValue196(const int &value) { m_value196 = value; }
    void setValue200(const int &value) { m_value200 = value; }
    void setValue204(const int &value) { m_value204 = value; }
    void setValue208(const int &value) { m_value208 = value; }
    void setValue212(const int &value) { m_value212 = value; }
    void setValue216(const int &value) { m_value216 = value; }
    void setAttribute220(const CHBString &attribute) { m_attribute220 = attribute; }
    void setAttribute224(const CGNavAppAttributeG &attribute) { m_attribute224 = attribute; }
    void setValue312(const int &value) { m_value312 = value; }
    void setValue316(const int &value) { m_value316 = value; }
    void setValue320(const int &value) { m_value320 = value; }
    void setValue324(const int &value) { m_value324 = value; }
    void setAttribute328(const CGNavAppAttributeH &attribute) { m_attribute328 = attribute; }
    void setAttribute464(const CHBString &attribute) { m_attribute464 = attribute; }
    void setAttribute468(const CGNavAppAttributeD &attribute) { m_attribute468 = attribute; }
    void setValue500(const int &value) { m_value500 = value; }
    void setAttribute504(const CGNavAppAttributeD &attribute) { m_attribute504 = attribute; }
    void setValue536(const int &value) { m_value536 = value; }
    void setValue540(const int &value) { m_value540 = value; }
    void setValue544(const int &value) { m_value544 = value; }
    void setValue548(const int &value) { m_value548 = value; }
    void setValue552(const int &value) { m_value552 = value; }
    void setValue556(const int &value) { m_value556 = value; }
    void setAttribute560(const CGNavAppAttributeI &attribute) { m_attribute560 = attribute; }
    void setValue660(const int &value) { m_value660 = value; }
    void setValue664(const int &value) { m_value664 = value; }
    void setAttribute668(const CHBString &attribute) { m_attribute668 = attribute; }
    void setAttribute672(const CGNavAppAttributeG &attribute) { m_attribute672 = attribute; }
    void setValue760(const int &value) { m_value760 = value; }
    void setAttribute764(const CGNavAppAttributeH &attribute) { m_attribute764 = attribute; }
    void setAttribute900(const CHBString &attribute) { m_attribute900 = attribute; }
    void setAttribute904(const CGNavAppAttributeJ &attribute) { m_attribute904 = attribute; }
    void setAttribute928(const CGNavAppAttributeK &attribute) { m_attribute928 = attribute; }
    void setValue1308(const int &value) { m_value1308 = value; }
    void setValue1312(const int &value) { m_value1312 = value; }
    void setAttribute1316(const CGNavAppAttributeL &attribute) { m_attribute1316 = attribute; }
    void setAttribute1332(const CGNavAppAttributeM &attribute) { m_attribute1332 = attribute; }
    void setAttribute1396(const CGNavAppAttributeK &attribute) { m_attribute1396 = attribute; }
    void setAttribute1776(const CGNavAppAttributeN &attribute) { m_attribute1776 = attribute; }
    void setAttribute1860(const CGNavAppAttributeK &attribute) { m_attribute1860 = attribute; }
    void setValue2240(const int &value) { m_value2240 = value; }
    void setFlag2244(const signed char &flag) { m_flag2244 = flag; }
    void setValue2248(const int &value) { m_value2248 = value; }
    void setValue2252(const int &value) { m_value2252 = value; }
    void setValue2256(const int &value) { m_value2256 = value; }
    void setAttribute2260(const CGNavAppAttributeO &attribute) { m_attribute2260 = attribute; }
    void setAttribute2276(const CGNavAppAttributeP &attribute) { m_attribute2276 = attribute; }
    void setAttribute2300(const CGNavAppAttributeP &attribute) { m_attribute2300 = attribute; }
    void setValue2324(const int &value) { m_value2324 = value; }
    void setAttribute2328(const CGNavAppAttributeK &attribute) { m_attribute2328 = attribute; }
    void setAttribute2708(const CGNavAppAttributeH &attribute) { m_attribute2708 = attribute; }
    void setAttribute2844(const CGNavAppAttributeK &attribute) { m_attribute2844 = attribute; }
    void setAttribute3224(const CGNavAppAttributeJ &attribute) { m_attribute3224 = attribute; }
    void setAttribute3248(const CHBString &attribute) { m_attribute3248 = attribute; }
    void setAttribute3252(const CGNavAppAttributeB &attribute) { m_attribute3252 = attribute; }
    void setAttribute3264(const CGNavAppAttributeQ &attribute) { m_attribute3264 = attribute; }
    void setAttribute3268(const CGNavAppAttributeR &attribute) { m_attribute3268 = attribute; }
    void setValue3280(const int &value) { m_value3280 = value; }
    void setAttribute3284(const CGNavAppAttributeI &attribute) { m_attribute3284 = attribute; }
    void setAttribute3384(const CGNavAppAttributeB &attribute) { m_attribute3384 = attribute; }
    void setValue3396(const int &value) { m_value3396 = value; }
    void setValue3400(const int &value) { m_value3400 = value; }
    void setValue3404(const int &value) { m_value3404 = value; }
    void setAttribute3408(const CGNavAppAttributeS &attribute) { m_attribute3408 = attribute; }
    void setAttribute3956(const CGNavAppAttributeT &attribute) { m_attribute3956 = attribute; }
    void setAttribute3976(const CGNavAppAttributeU &attribute) { m_attribute3976 = attribute; }
    void setAttribute4004(const CGNavAppAttributeD &attribute) { m_attribute4004 = attribute; }
    void setAttribute4036(const CGNavAppAttributeV &attribute) { m_attribute4036 = attribute; }

    const int &value0() const { return m_value0; }
    const int &value4() const { return m_value4; }
    const int &value8() const { return m_value8; }
    const CGNavAppAttributeA &attribute12() const { return m_attribute12; }
    const CGNavAppAttributeA &attribute36() const { return m_attribute36; }
    const CGNavAppAttributeB &attribute60() const { return m_attribute60; }
    const int &value72() const { return m_value72; }
    const int &value76() const { return m_value76; }
    const int &value80() const { return m_value80; }
    const int &value84() const { return m_value84; }
    const int &value88() const { return m_value88; }
    const int &value92() const { return m_value92; }
    const signed char &flag96() const { return m_flag96; }
    const CGNavAppAttributeC &attribute100() const { return m_attribute100; }
    const CGNavAppAttributeD &attribute116() const { return m_attribute116; }
    const int &value148() const { return m_value148; }
    const int &value152() const { return m_value152; }
    const int &value156() const { return m_value156; }
    const int &value160() const { return m_value160; }
    const int &value164() const { return m_value164; }
    const int &value168() const { return m_value168; }
    const int &value172() const { return m_value172; }
    const CHBString &attribute176() const { return m_attribute176; }
    const int &value180() const { return m_value180; }
    const CGNavAppAttributeF &attribute184() const { return m_attribute184; }
    const int &value192() const { return m_value192; }
    const int &value196() const { return m_value196; }
    const int &value200() const { return m_value200; }
    const int &value204() const { return m_value204; }
    const int &value208() const { return m_value208; }
    const int &value212() const { return m_value212; }
    const int &value216() const { return m_value216; }
    const CHBString &attribute220() const { return m_attribute220; }
    const CGNavAppAttributeG &attribute224() const { return m_attribute224; }
    const int &value312() const { return m_value312; }
    const int &value316() const { return m_value316; }
    const int &value320() const { return m_value320; }
    const int &value324() const { return m_value324; }
    const CGNavAppAttributeH &attribute328() const { return m_attribute328; }
    const CHBString &attribute464() const { return m_attribute464; }
    const CGNavAppAttributeD &attribute468() const { return m_attribute468; }
    const int &value500() const { return m_value500; }
    const CGNavAppAttributeD &attribute504() const { return m_attribute504; }
    const int &value536() const { return m_value536; }
    const int &value540() const { return m_value540; }
    const int &value544() const { return m_value544; }
    const int &value548() const { return m_value548; }
    const int &value552() const { return m_value552; }
    const int &value556() const { return m_value556; }
    const CGNavAppAttributeI &attribute560() const { return m_attribute560; }
    const int &value660() const { return m_value660; }
    const int &value664() const { return m_value664; }
    const CHBString &attribute668() const { return m_attribute668; }
    const CGNavAppAttributeG &attribute672() const { return m_attribute672; }
    const int &value760() const { return m_value760; }
    const CGNavAppAttributeH &attribute764() const { return m_attribute764; }
    const CHBString &attribute900() const { return m_attribute900; }
    const CGNavAppAttributeJ &attribute904() const { return m_attribute904; }
    const CGNavAppAttributeK &attribute928() const { return m_attribute928; }
    const int &value1308() const { return m_value1308; }
    const int &value1312() const { return m_value1312; }
    const CGNavAppAttributeL &attribute1316() const { return m_attribute1316; }
    const CGNavAppAttributeM &attribute1332() const { return m_attribute1332; }
    const CGNavAppAttributeK &attribute1396() const { return m_attribute1396; }
    const CGNavAppAttributeN &attribute1776() const { return m_attribute1776; }
    const CGNavAppAttributeK &attribute1860() const { return m_attribute1860; }
    const int &value2240() const { return m_value2240; }
    const signed char &flag2244() const { return m_flag2244; }
    const int &value2248() const { return m_value2248; }
    const int &value2252() const { return m_value2252; }
    const int &value2256() const { return m_value2256; }
    const CGNavAppAttributeO &attribute2260() const { return m_attribute2260; }
    const CGNavAppAttributeP &attribute2276() const { return m_attribute2276; }
    const CGNavAppAttributeP &attribute2300() const { return m_attribute2300; }
    const int &value2324() const { return m_value2324; }
    const CGNavAppAttributeK &attribute2328() const { return m_attribute2328; }
    const CGNavAppAttributeH &attribute2708() const { return m_attribute2708; }
    const CGNavAppAttributeK &attribute2844() const { return m_attribute2844; }
    const CGNavAppAttributeJ &attribute3224() const { return m_attribute3224; }
    const CHBString &attribute3248() const { return m_attribute3248; }
    const CGNavAppAttributeB &attribute3252() const { return m_attribute3252; }
    const CGNavAppAttributeQ &attribute3264() const { return m_attribute3264; }
    const CGNavAppAttributeR &attribute3268() const { return m_attribute3268; }
    const int &value3280() const { return m_value3280; }
    const CGNavAppAttributeI &attribute3284() const { return m_attribute3284; }
    const CGNavAppAttributeB &attribute3384() const { return m_attribute3384; }
    const int &value3396() const { return m_value3396; }
    const int &value3400() const { return m_value3400; }
    const int &value3404() const { return m_value3404; }
    const CGNavAppAttributeS &attribute3408() const { return m_attribute3408; }
    const CGNavAppAttributeT &attribute3956() const { return m_attribute3956; }
    const CGNavAppAttributeU &attribute3976() const { return m_attribute3976; }
    const CGNavAppAttributeD &attribute4004() const { return m_attribute4004; }
    const CGNavAppAttributeV &attribute4036() const { return m_attribute4036; }

    int m_value0;
    int m_value4;
    int m_value8;
    CGNavAppAttributeA m_attribute12;
    CGNavAppAttributeA m_attribute36;
    CGNavAppAttributeB m_attribute60;
    int m_value72;
    int m_value76;
    int m_value80;
    int m_value84;
    int m_value88;
    int m_value92;
    signed char m_flag96;
    CGNavAppAttributeC m_attribute100;
    CGNavAppAttributeD m_attribute116;
    int m_value148;
    int m_value152;
    int m_value156;
    int m_value160;
    int m_value164;
    int m_value168;
    int m_value172;
    CHBString m_attribute176;
    int m_value180;
    CGNavAppAttributeF m_attribute184;
    int m_value192;
    int m_value196;
    int m_value200;
    int m_value204;
    int m_value208;
    int m_value212;
    int m_value216;
    CHBString m_attribute220;
    CGNavAppAttributeG m_attribute224;
    int m_value312;
    int m_value316;
    int m_value320;
    int m_value324;
    CGNavAppAttributeH m_attribute328;
    CHBString m_attribute464;
    CGNavAppAttributeD m_attribute468;
    int m_value500;
    CGNavAppAttributeD m_attribute504;
    int m_value536;
    int m_value540;
    int m_value544;
    int m_value548;
    int m_value552;
    int m_value556;
    CGNavAppAttributeI m_attribute560;
    int m_value660;
    int m_value664;
    CHBString m_attribute668;
    CGNavAppAttributeG m_attribute672;
    int m_value760;
    CGNavAppAttributeH m_attribute764;
    CHBString m_attribute900;
    CGNavAppAttributeJ m_attribute904;
    CGNavAppAttributeK m_attribute928;
    int m_value1308;
    int m_value1312;
    CGNavAppAttributeL m_attribute1316;
    CGNavAppAttributeM m_attribute1332;
    CGNavAppAttributeK m_attribute1396;
    CGNavAppAttributeN m_attribute1776;
    CGNavAppAttributeK m_attribute1860;
    int m_value2240;
    signed char m_flag2244;
    int m_value2248;
    int m_value2252;
    int m_value2256;
    CGNavAppAttributeO m_attribute2260;
    CGNavAppAttributeP m_attribute2276;
    CGNavAppAttributeP m_attribute2300;
    int m_value2324;
    CGNavAppAttributeK m_attribute2328;
    CGNavAppAttributeH m_attribute2708;
    CGNavAppAttributeK m_attribute2844;
    CGNavAppAttributeJ m_attribute3224;
    CHBString m_attribute3248;
    CGNavAppAttributeB m_attribute3252;
    CGNavAppAttributeQ m_attribute3264;
    CGNavAppAttributeR m_attribute3268;
    int m_value3280;
    CGNavAppAttributeI m_attribute3284;
    CGNavAppAttributeB m_attribute3384;
    int m_value3396;
    int m_value3400;
    int m_value3404;
    CGNavAppAttributeS m_attribute3408;
    CGNavAppAttributeT m_attribute3956;
    CGNavAppAttributeU m_attribute3976;
    CGNavAppAttributeD m_attribute4004;
    CGNavAppAttributeV m_attribute4036;
};

struct CGNavAppAttributeW {
    CGNavAppAttributeW();
    ~CGNavAppAttributeW();
    CGNavAppAttributeW &operator=(const CGNavAppAttributeW &other) __asm__("FUN_0816fe3c");
    int m_data[29];
};

struct CGNavAppAttributeX {
    CGNavAppAttributeX();
    ~CGNavAppAttributeX();
    CGNavAppAttributeX &operator=(const CGNavAppAttributeX &other) __asm__("FUN_0816ffc8");
    int m_data[38];
};

struct CGNavAppAttributeY {
    CGNavAppAttributeY();
    ~CGNavAppAttributeY();
    CGNavAppAttributeY &operator=(const CGNavAppAttributeY &other) __asm__("FUN_0807d6b4");
    int m_data[6];
};

class CHBInputStream;

class CGNavAppMessageData {
public:
    CGNavAppMessageData(CHBInputStream &stream);
    CGNavAppMessageData(const CGNavAppMessageData &other);
    ~CGNavAppMessageData();

private:
    int m_value0;
    int m_value4;
    int m_value8;
    CGNavAppAttributeA m_attribute12;
    CGNavAppAttributeA m_attribute36;
    CGNavAppAttributeB m_attribute60;
    int m_value72;
    int m_value76;
    int m_value80;
    int m_value84;
    int m_value88;
    int m_value92;
    signed char m_flag96;
    CGNavAppAttributeC m_attribute100;
    CGNavAppAttributeD m_attribute116;
    int m_value148;
    int m_value152;
    int m_value156;
    int m_value160;
    int m_value164;
    int m_value168;
    int m_value172;
    CHBString m_attribute176;
    int m_value180;
    CGNavAppAttributeF m_attribute184;
    int m_value192;
    int m_value196;
    int m_value200;
    int m_value204;
    int m_value208;
    int m_value212;
    int m_value216;
    CHBString m_attribute220;
    CGNavAppAttributeG m_attribute224;
    int m_value312;
    int m_value316;
    int m_value320;
    int m_value324;
    CGNavAppAttributeH m_attribute328;
    CHBString m_attribute464;
    CGNavAppAttributeD m_attribute468;
    int m_value500;
    CGNavAppAttributeD m_attribute504;
    int m_value536;
    int m_value540;
    int m_value544;
    int m_value548;
    int m_value552;
    int m_value556;
    CGNavAppAttributeI m_attribute560;
    int m_value660;
    int m_value664;
    CHBString m_attribute668;
    CGNavAppAttributeG m_attribute672;
    int m_value760;
    CGNavAppAttributeH m_attribute764;
    CHBString m_attribute900;
    CGNavAppAttributeJ m_attribute904;
    CGNavAppAttributeK m_attribute928;
    int m_value1308;
    int m_value1312;
    CGNavAppAttributeL m_attribute1316;
    CGNavAppAttributeM m_attribute1332;
    CGNavAppAttributeK m_attribute1396;
    CGNavAppAttributeN m_attribute1776;
    CGNavAppAttributeK m_attribute1860;
    int m_value2240;
    signed char m_flag2244;
    int m_value2248;
    int m_value2252;
    int m_value2256;
    CGNavAppAttributeO m_attribute2260;
    CGNavAppAttributeP m_attribute2276;
    CGNavAppAttributeP m_attribute2300;
    int m_value2324;
    CGNavAppAttributeK m_attribute2328;
    CGNavAppAttributeH m_attribute2708;
    CGNavAppAttributeK m_attribute2844;
    CGNavAppAttributeJ m_attribute3224;
    CHBString m_attribute3248;
    CGNavAppAttributeB m_attribute3252;
    CGNavAppAttributeQ m_attribute3264;
    CGNavAppAttributeR m_attribute3268;
    int m_value3280;
    CGNavAppAttributeI m_attribute3284;
    CGNavAppAttributeB m_attribute3384;
    int m_value3396;
    int m_value3400;
    int m_value3404;
    CGNavAppAttributeS m_attribute3408;
    CGNavAppAttributeT m_attribute3956;
    CGNavAppAttributeU m_attribute3976;
    CGNavAppAttributeD m_attribute4004;
    CGNavAppAttributeV m_attribute4036;
    int m_value4208;
    CGNavAppAttributeW m_attribute4212;
    CGNavAppAttributeI m_attribute4328;
    CGNavAppAttributeX m_attribute4428;
    CGNavAppAttributeH m_attribute4580;
    int m_value4716;
    int m_value4720;
    CGNavAppAttributeI m_attribute4724;
    CHBString m_attribute4824;
    CGNavAppAttributeY m_attribute4828;
    int m_value4852;
    CGNavAppAttributeY m_attribute4856;
    int m_value4880;
    int m_value4884;
};

CHBInputStream &operator>>(CHBInputStream &stream, CGNavAppMessageData &data) __asm__("FUN_0817a498");

struct CGNavAppFields : public CGNavAppAttributes {
    const int &value4208() const { return m_value4208; }
    const CGNavAppAttributeW &attribute4212() const { return m_attribute4212; }
    const CGNavAppAttributeI &attribute4328() const { return m_attribute4328; }
    const CGNavAppAttributeX &attribute4428() const { return m_attribute4428; }
    const CGNavAppAttributeH &attribute4580() const { return m_attribute4580; }
    const int &value4716() const { return m_value4716; }
    const int &value4720() const { return m_value4720; }
    const CGNavAppAttributeI &attribute4724() const { return m_attribute4724; }
    const CHBString &attribute4824() const { return m_attribute4824; }
    const CGNavAppAttributeY &attribute4828() const { return m_attribute4828; }
    const int &value4852() const { return m_value4852; }
    const CGNavAppAttributeY &attribute4856() const { return m_attribute4856; }
    const int &value4880() const { return m_value4880; }
    const int &value4884() const { return m_value4884; }

    int m_value4208;
    CGNavAppAttributeW m_attribute4212;
    CGNavAppAttributeI m_attribute4328;
    CGNavAppAttributeX m_attribute4428;
    CGNavAppAttributeH m_attribute4580;
    int m_value4716;
    int m_value4720;
    CGNavAppAttributeI m_attribute4724;
    CHBString m_attribute4824;
    CGNavAppAttributeY m_attribute4828;
    int m_value4852;
    CGNavAppAttributeY m_attribute4856;
    int m_value4880;
    int m_value4884;
};

class CGNavAppMessage : public CHBStubMessage {
public:
    CGNavAppMessage(const CHBProcess &process, int kind, unsigned id);
    void *operator new(unsigned size) throw();

    CGNavAppFields m_data;
};

class CGNavAppStub : public CGNavStubBase {
public:
    CGNavAppStub();
    virtual ~CGNavAppStub();
    void notify(unsigned id) __asm__("FUN_08171a1c");
    void sendError(unsigned id);

private:
    CGNavAppMessage *createMessage(const CHBStubClient &client) __asm__("FUN_0816d808");

    int m_value0;
    int m_value4;
    int m_value8;
    CGNavAppAttributeA m_attribute12;
    CGNavAppAttributeA m_attribute36;
    CGNavAppAttributeB m_attribute60;
    int m_value72;
    int m_value76;
    int m_value80;
    int m_value84;
    int m_value88;
    int m_value92;
    signed char m_flag96;
    CGNavAppAttributeC m_attribute100;
    CGNavAppAttributeD m_attribute116;
    int m_value148;
    int m_value152;
    int m_value156;
    int m_value160;
    int m_value164;
    int m_value168;
    int m_value172;
    CHBString m_attribute176;
    int m_value180;
    CGNavAppAttributeF m_attribute184;
    int m_value192;
    int m_value196;
    int m_value200;
    int m_value204;
    int m_value208;
    int m_value212;
    int m_value216;
    CHBString m_attribute220;
    CGNavAppAttributeG m_attribute224;
    int m_value312;
    int m_value316;
    int m_value320;
    int m_value324;
    CGNavAppAttributeH m_attribute328;
    CHBString m_attribute464;
    CGNavAppAttributeD m_attribute468;
    int m_value500;
    CGNavAppAttributeD m_attribute504;
    int m_value536;
    int m_value540;
    int m_value544;
    int m_value548;
    int m_value552;
    int m_value556;
    CGNavAppAttributeI m_attribute560;
    int m_value660;
    int m_value664;
    CHBString m_attribute668;
    CGNavAppAttributeG m_attribute672;
    int m_value760;
    CGNavAppAttributeH m_attribute764;
    CHBString m_attribute900;
    CGNavAppAttributeJ m_attribute904;
    CGNavAppAttributeK m_attribute928;
    int m_value1308;
    int m_value1312;
    CGNavAppAttributeL m_attribute1316;
    CGNavAppAttributeM m_attribute1332;
    CGNavAppAttributeK m_attribute1396;
    CGNavAppAttributeN m_attribute1776;
    CGNavAppAttributeK m_attribute1860;
    int m_value2240;
    signed char m_flag2244;
    int m_value2248;
    int m_value2252;
    int m_value2256;
    CGNavAppAttributeO m_attribute2260;
    CGNavAppAttributeP m_attribute2276;
    CGNavAppAttributeP m_attribute2300;
    int m_value2324;
    CGNavAppAttributeK m_attribute2328;
    CGNavAppAttributeH m_attribute2708;
    CGNavAppAttributeK m_attribute2844;
    CGNavAppAttributeJ m_attribute3224;
    CHBString m_attribute3248;
    CGNavAppAttributeB m_attribute3252;
    CGNavAppAttributeQ m_attribute3264;
    CGNavAppAttributeR m_attribute3268;
    int m_value3280;
    CGNavAppAttributeI m_attribute3284;
    CGNavAppAttributeB m_attribute3384;
    int m_value3396;
    int m_value3400;
    int m_value3404;
    CGNavAppAttributeS m_attribute3408;
    CGNavAppAttributeT m_attribute3956;
    CGNavAppAttributeU m_attribute3976;
    CGNavAppAttributeD m_attribute4004;
    CGNavAppAttributeV m_attribute4036;
    int m_states[94];
};

#endif
