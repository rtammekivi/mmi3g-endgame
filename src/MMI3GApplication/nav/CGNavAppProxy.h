#ifndef CGNAVAPPPROXY_H
#define CGNAVAPPPROXY_H

#pragma interface

#include "CGNavAppStub.h"
#include "CHBProxy.h"

class CGNavProxyRegistry;

class CGNavProxyBase {
public:
    CGNavProxyBase(void *context, int id, int attributeCount, CGNavProxyRegistry *registry, int *states, int *pending);
    virtual ~CGNavProxyBase();

protected:
    void disconnect() __asm__("FUN_080933dc");
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned responseId, unsigned id, unsigned type, int sequence) __asm__("FUN_08093a20");

private:
    int m_4[8];

protected:
    CInterfaceVersion m_version;

private:
    char m_42[58];
};

class CGNavAppProxyMessage : public CHBProxyMessage {
public:
    const CGNavAppFields &data() const { return m_data; }

private:
    CGNavAppFields m_data;
};

class CGNavAppProxy : public CGNavProxyBase {
public:
    CGNavAppProxy(void *context, int id);
    virtual ~CGNavAppProxy();
    void handleMessage(const CGNavAppProxyMessage &message);

private:
    static CGNavProxyRegistry *registry() __asm__("FUN_081772c8");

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
    int m_pending[14];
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

#endif
