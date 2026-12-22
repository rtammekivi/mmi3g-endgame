#ifndef CRGJUNCTIONCALCTURN_H
#define CRGJUNCTIONCALCTURN_H

#include "CRGCauseOfUpdate.h"
#include "CRGFlags.h"

struct SJunctionArm {
    short m_angle;
    char m_isRight;
    signed char m_position;
    int m_isClosed;
};

struct SArmList {
    unsigned int count() const __asm__("FUN_0828f8c0");
    const SJunctionArm *at(unsigned int index) const __asm__("FUN_0828c7e2");

    char m_0[328];
};

struct SJunctionTurn {
    short m_angle;
    char m_isRight;
    signed char m_position;
    int m_4[3];
    SArmList m_arms;
};

struct CRGManElement {
    short m_id;
    int m_type;
    short m_lanes;
    unsigned int m_directions;
    int m_10[3];
    SJunctionTurn m_turn;
};

class CRGManeuverInfo {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual const CRGManElement *getElement();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual int isRightHandTraffic();
};

struct CRGWgtConfig {
    CRGFlags m_flags[3];
    int m_4;
    int m_8;
    int m_allArms;
};

class TStaticBits8 {
public:
    virtual ~TStaticBits8();
    unsigned char &operator[](unsigned int i) __asm__("FUN_082ec454");

    unsigned char m_bits[8];
};

class TStaticString16 {
public:
    virtual ~TStaticString16();
    void append(const unsigned char &c) __asm__("FUN_082ec558");

    unsigned char m_data[16];
    unsigned int m_length;
};

class CRGJunctionArms8 {
public:
    CRGJunctionArms8();
    ~CRGJunctionArms8();
    unsigned char get(unsigned int i) __asm__("FUN_082ea760");
    unsigned int count() __asm__("FUN_082ea7f0");
    void updateMask() __asm__("FUN_082ec724");
    void buildList() __asm__("FUN_082ec7e8");
    int turnSector(int kind) __asm__("FUN_082ec468");
    void addMirrored(int right, unsigned char direction) __asm__("FUN_082eca2c");

    unsigned int m_mask;
    TStaticBits8 m_sectors;
    TStaticString16 m_list;
};

class CRGJunctionArms16 {
public:
    CRGJunctionArms16();
    ~CRGJunctionArms16();
    unsigned char get(unsigned int i) __asm__("FUN_082ea77c");
    unsigned int count() __asm__("FUN_082ea808");
    void clear() __asm__("FUN_082ecda0");
    void buildList() __asm__("FUN_082ec78c");
    unsigned int angleSector(short angle) __asm__("FUN_082ec57c");

    unsigned int m_mask;
    char m_sectors[20];
    TStaticString16 m_list;
};

class CRGJunctionCalcTurn {
public:
    CRGJunctionCalcTurn(CRGManeuverInfo *m, CRGWgtConfig config);
    ~CRGJunctionCalcTurn();
    void turnArms(CRGJunctionArms8 &arms, unsigned char &slip) __asm__("FUN_082ecc5c");
    int positionSector(int rightHand, short percent) __asm__("FUN_082ec496");
    unsigned char sectorDirection(int sector) __asm__("FUN_082ec528");
    void turnArmsByAngle(int kind, int side, CRGJunctionArms8 &arms) __asm__("FUN_082ec844");
    void turnArmsByType(int kind, int side, CRGJunctionArms8 &arms, int &straight) __asm__("FUN_082eca4c");
    void roundaboutArms(CRGJunctionArms16 &arms, unsigned char &exit) __asm__("FUN_082ecf68");
    void squareArms(CRGJunctionArms16 &arms, unsigned char &exit) __asm__("FUN_082ecdd8");

    CRGManeuverInfo *m_maneuver;
    CRGWgtConfig m_config;
};

#endif
