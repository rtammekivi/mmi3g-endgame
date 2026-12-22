#ifndef CGNAVMAPAPPSTUB_H
#define CGNAVMAPAPPSTUB_H

#pragma interface

#include "CGNavStubBase.h"
#include "CNavLocation.h"
#include "CHBList.h"

struct CGNavMapAppAttributeA {
    CGNavMapAppAttributeA();
    CGNavMapAppAttributeA &operator=(const CGNavMapAppAttributeA &other) __asm__("FUN_08166e30");
    int m_data[5];
};

struct CGNavMapAppAttributeB {
    CGNavMapAppAttributeB();
    CGNavMapAppAttributeB &operator=(const CGNavMapAppAttributeB &other) __asm__("FUN_0811695c");
    int m_data[7];
};

struct CGNavMapAppAttributeC {
    CGNavMapAppAttributeC();
    CGNavMapAppAttributeC &operator=(const CGNavMapAppAttributeC &other) __asm__("FUN_081153c4");
    int m_data[4];
};

struct CGNavMapAppAttributeD {
    CGNavMapAppAttributeD();
    CGNavMapAppAttributeD &operator=(const CGNavMapAppAttributeD &other) __asm__("FUN_08d667cc");
    int m_data[4];
};

struct CGNavMapAppAttributeE {
    CGNavMapAppAttributeE();
    CGNavMapAppAttributeE &operator=(const CGNavMapAppAttributeE &other) __asm__("FUN_081152c8");
    int m_data[4];
};

struct SNavMapOffset {
    SNavMapOffset() : m_x(0), m_y(0) {}
    SNavMapOffset &operator=(const SNavMapOffset &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }

    int m_x;
    int m_y;
};

struct CGNavMapAppAttributeG {
    CGNavMapAppAttributeG();
    CGNavMapAppAttributeG &operator=(const CGNavMapAppAttributeG &other) __asm__("FUN_08d66378");
    int m_data[2];
};

struct CGNavMapAppAttributeH {
    CGNavMapAppAttributeH();
    CGNavMapAppAttributeH &operator=(const CGNavMapAppAttributeH &other) __asm__("FUN_081151f0");
    int m_data[5];
};

struct CGNavMapAppAttributeI {
    CGNavMapAppAttributeI();
    CGNavMapAppAttributeI &operator=(const CGNavMapAppAttributeI &other) __asm__("FUN_08d67c24");
    int m_data[42];
};

struct CGNavMapAppAttributeJ {
    CGNavMapAppAttributeJ();
    CGNavMapAppAttributeJ &operator=(const CGNavMapAppAttributeJ &other) __asm__("FUN_08121778");
    int m_data[5];
};

struct CGNavMapAppAttributeK {
    CGNavMapAppAttributeK();
    CGNavMapAppAttributeK &operator=(const CGNavMapAppAttributeK &other) __asm__("FUN_08d68180");
    int m_data[22];
};

struct CGNavMapAppAttributeL {
    CGNavMapAppAttributeL();
    CGNavMapAppAttributeL &operator=(const CGNavMapAppAttributeL &other) __asm__("FUN_08d6731c");
    int m_data[5];
};

struct CGNavMapAppAttributeM {
    CGNavMapAppAttributeM();
    CGNavMapAppAttributeM &operator=(const CGNavMapAppAttributeM &other) __asm__("FUN_08d31550");
    int m_data[6];
};

struct CGNavMapAppAttributeN {
    CGNavMapAppAttributeN();
    CGNavMapAppAttributeN &operator=(const CGNavMapAppAttributeN &other) __asm__("FUN_08123e94");
    int m_data[13];
};

struct CGNavMapAppAttributeO {
    CGNavMapAppAttributeO();
    CGNavMapAppAttributeO &operator=(const CGNavMapAppAttributeO &other) __asm__("FUN_08166d5c");
    int m_data[6];
};

struct CGNavMapAppAttributes {
    void setValue0(const int &value) { m_value0 = value; }
    void setFlag4(const signed char &flag) { m_flag4 = flag; }
    void setValue8(const int &value) { m_value8 = value; }
    void setValue12(const int &value) { m_value12 = value; }
    void setAttribute16(const CGNavMapAppAttributeA &attribute) { m_attribute16 = attribute; }
    void setAttribute36(const CGNavMapAppAttributeB &attribute) { m_attribute36 = attribute; }
    void setAttribute64(const CGNavMapAppAttributeC &attribute) { m_attribute64 = attribute; }
    void setAttribute80(const CGNavMapAppAttributeC &attribute) { m_attribute80 = attribute; }
    void setValue96(const int &value) { m_value96 = value; }
    void setValue100(const int &value) { m_value100 = value; }
    void setValue104(const int &value) { m_value104 = value; }
    void setAttribute108(const CGNavMapAppAttributeD &attribute) { m_attribute108 = attribute; }
    void setAttribute124(const CGNavMapAppAttributeE &attribute) { m_attribute124 = attribute; }
    void setValue140(const int &value) { m_value140 = value; }
    void setValue144(const int &value) { m_value144 = value; }
    void setValue148(const int &value) { m_value148 = value; }
    void setPosition152(const SNavMapOffset &position) { m_position152 = position; }
    void setAttribute160(const CGNavMapAppAttributeG &attribute) { m_attribute160 = attribute; }
    void setLevel168(const short &level) { m_level168 = level; }
    void setValue172(const int &value) { m_value172 = value; }
    void setAttribute176(const CGNavMapAppAttributeH &attribute) __asm__("FUN_08166c38");
    void setAttribute196(const CGNavMapAppAttributeI &attribute) { m_attribute196 = attribute; }
    void setValue364(const int &value) { m_value364 = value; }
    void setAttribute368(const CGNavMapAppAttributeJ &attribute) { m_attribute368 = attribute; }
    void setAttribute388(const CGNavMapAppAttributeJ &attribute) { m_attribute388 = attribute; }
    void setValue408(const int &value) { m_value408 = value; }
    void setAttribute412(const CGNavMapAppAttributeK &attribute) { m_attribute412 = attribute; }
    void setValue500(const int &value) { m_value500 = value; }
    void setValue504(const int &value) { m_value504 = value; }
    void setFactor508(const float &factor) { m_factor508 = factor; }
    void setAttribute512(const CGNavMapAppAttributeL &attribute) { m_attribute512 = attribute; }
    void setAttribute532(const CGNavMapAppAttributeM &attribute) { m_attribute532 = attribute; }
    void setValue556(const int &value) { m_value556 = value; }
    void setValue560(const int &value) { m_value560 = value; }
    void setAttribute564(const CGNavMapAppAttributeN &attribute) { m_attribute564 = attribute; }
    void setAttribute616(const CGNavMapAppAttributeO &attribute) { m_attribute616 = attribute; }

    int m_value0;
    signed char m_flag4;
    int m_value8;
    int m_value12;
    CGNavMapAppAttributeA m_attribute16;
    CGNavMapAppAttributeB m_attribute36;
    CGNavMapAppAttributeC m_attribute64;
    CGNavMapAppAttributeC m_attribute80;
    int m_value96;
    int m_value100;
    int m_value104;
    CGNavMapAppAttributeD m_attribute108;
    CGNavMapAppAttributeE m_attribute124;
    int m_value140;
    int m_value144;
    int m_value148;
    SNavMapOffset m_position152;
    CGNavMapAppAttributeG m_attribute160;
    short m_level168;
    int m_value172;
    CGNavMapAppAttributeH m_attribute176;
    CGNavMapAppAttributeI m_attribute196;
    int m_value364;
    CGNavMapAppAttributeJ m_attribute368;
    CGNavMapAppAttributeJ m_attribute388;
    int m_value408;
    CGNavMapAppAttributeK m_attribute412;
    int m_value500;
    int m_value504;
    float m_factor508;
    CGNavMapAppAttributeL m_attribute512;
    CGNavMapAppAttributeM m_attribute532;
    int m_value556;
    int m_value560;
    CGNavMapAppAttributeN m_attribute564;
    CGNavMapAppAttributeO m_attribute616;
};

struct CGNavMapAppAttributeP {
    CGNavMapAppAttributeP();
    CGNavMapAppAttributeP &operator=(const CGNavMapAppAttributeP &other) __asm__("FUN_081668fc");
    int m_data[45];
};

class CHBInputStream;

struct CSGMapAppPayload : CGNavMapAppAttributes {
    CSGMapAppPayload();
    CSGMapAppPayload(CHBInputStream &stream);
    CSGMapAppPayload(const CSGMapAppPayload &other);

    CNavLocation m_topLeft;
    CNavLocation m_bottomRight;
    CGNavMapAppAttributeP m_attribute704;
    int m_value884;
    CHBList<int> m_values;
    long long m_packedPoint;
    float m_scale;
};

class CSGMapAppResponse : public CHBStubMessage {
public:
    CSGMapAppResponse(const CHBProcess &receiver, int type, unsigned id);

    CSGMapAppPayload m_payload;
};

class CGNavMapAppMessage : public CHBStubMessage {
public:
    CGNavMapAppAttributes m_data;
};

class CGNavMapAppStub : public CGNavStubBase {
public:
    CGNavMapAppStub();
    virtual ~CGNavMapAppStub();
    enum { MapArea = 0x80000000, MapPosition = 0x80000004 };

    void sendMapArea(const CNavLocation &topLeft, const CNavLocation &bottomRight) __asm__("FUN_08166664");
    void sendMapPosition(const long long &packedPoint, const float &scale) __asm__("FUN_0816651c");
    void notify(unsigned id) __asm__("FUN_08166e70");

private:
    CGNavMapAppMessage *createMessage(const CHBStubClient &client) __asm__("FUN_0816602c");

    int m_value0;
    signed char m_flag4;
    int m_value8;
    int m_value12;
    CGNavMapAppAttributeA m_attribute16;
    CGNavMapAppAttributeB m_attribute36;
    CGNavMapAppAttributeC m_attribute64;
    CGNavMapAppAttributeC m_attribute80;
    int m_value96;
    int m_value100;
    int m_value104;
    CGNavMapAppAttributeD m_attribute108;
    CGNavMapAppAttributeE m_attribute124;
    int m_value140;
    int m_value144;
    int m_value148;
    SNavMapOffset m_position152;
    CGNavMapAppAttributeG m_attribute160;
    short m_level168;
    int m_value172;
    CGNavMapAppAttributeH m_attribute176;
    CGNavMapAppAttributeI m_attribute196;
    int m_value364;
    CGNavMapAppAttributeJ m_attribute368;
    CGNavMapAppAttributeJ m_attribute388;
    int m_value408;
    CGNavMapAppAttributeK m_attribute412;
    int m_value500;
    int m_value504;
    float m_factor508;
    CGNavMapAppAttributeL m_attribute512;
    CGNavMapAppAttributeM m_attribute532;
    int m_value556;
    int m_value560;
    CGNavMapAppAttributeN m_attribute564;
    CGNavMapAppAttributeO m_attribute616;
    int m_states[36];
};

CHBInputStream &operator>>(CHBInputStream &stream, CSGMapAppPayload &payload) __asm__("FUN_0816a220");

#endif
