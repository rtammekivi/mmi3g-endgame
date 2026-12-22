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

struct CGNavAppRequestArguments {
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

    CGNavAppAttributes m_data;
    CGNavAppRequestArguments m_arguments;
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
