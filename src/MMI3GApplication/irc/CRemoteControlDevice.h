#ifndef CREMOTECONTROLDEVICE_H
#define CREMOTECONTROLDEVICE_H

#pragma interface

class CRemoteControlDevice;

class CMostProperty {
public:
    void setFblock(CRemoteControlDevice *fblock) __asm__("FUN_08186e9c");
    unsigned short functionId() const __asm__("FUN_08186e88");
};

class CMostPropertyMap {
public:
    int find(const unsigned short &functionId) const __asm__("FUN_081abe88");
    int remove(const unsigned short &functionId) __asm__("FUN_081abf60");
    void insert(const unsigned short &functionId, CMostProperty *const &property) __asm__("FUN_081ac20c");

private:
    int m_0[7];
};

class CMostFblock {
public:
    CMostFblock(unsigned char fblock, unsigned char instance, void *handler);
    virtual ~CMostFblock();

protected:
    char m_4[28];
    CMostPropertyMap m_properties;
    char m_60[32];
};

class CRemoteProperty200 : public CMostProperty {
public:
    CRemoteProperty200();

private:
    char m_0[496];
};

class CRemoteProperty201 : public CMostProperty {
public:
    CRemoteProperty201();

private:
    char m_0[432];
};

class CRemoteProperty202 : public CMostProperty {
public:
    CRemoteProperty202();

private:
    char m_0[432];
};

class CRemoteProperty400 : public CMostProperty {
public:
    CRemoteProperty400();

private:
    char m_0[456];
};

class CRemoteProperty401 : public CMostProperty {
public:
    CRemoteProperty401();

private:
    char m_0[560];
};

class CRemoteProperty423 : public CMostProperty {
public:
    CRemoteProperty423();

private:
    char m_0[492];
};

class CRemoteProperty460 : public CMostProperty {
public:
    CRemoteProperty460();

private:
    char m_0[448];
};

class CRemoteProperty461 : public CMostProperty {
public:
    CRemoteProperty461();

private:
    char m_0[496];
};

class CRemoteProperty462 : public CMostProperty {
public:
    CRemoteProperty462();

private:
    char m_0[552];
};

class CRemoteProperty463 : public CMostProperty {
public:
    CRemoteProperty463();

private:
    char m_0[448];
};

class CRemoteProperty464 : public CMostProperty {
public:
    CRemoteProperty464();

private:
    char m_0[432];
};

class CRemoteProperty465 : public CMostProperty {
public:
    CRemoteProperty465();

private:
    char m_0[448];
};

class CRemoteProperty466 : public CMostProperty {
public:
    CRemoteProperty466();

private:
    char m_0[472];
};

class CRemoteProperty4E0 : public CMostProperty {
public:
    CRemoteProperty4E0();

private:
    char m_0[516];
};

class CRemoteProperty4E1 : public CMostProperty {
public:
    CRemoteProperty4E1();

private:
    char m_0[524];
};

class CRemotePropertyCFF : public CMostProperty {
public:
    CRemotePropertyCFF();

private:
    char m_0[496];
};

class CRemotePropertyE00 : public CMostProperty {
public:
    CRemotePropertyE00();

private:
    char m_0[496];
};

class CRemotePropertyF20 : public CMostProperty {
public:
    CRemotePropertyF20();

private:
    char m_0[448];
};

class CRemotePropertyF21 : public CMostProperty {
public:
    CRemotePropertyF21();

private:
    char m_0[448];
};

class CRemotePropertyF22 : public CMostProperty {
public:
    CRemotePropertyF22();

private:
    char m_0[448];
};

class CRemotePropertyF23 : public CMostProperty {
public:
    CRemotePropertyF23();

private:
    char m_0[448];
};

class CRemotePropertyF24 : public CMostProperty {
public:
    CRemotePropertyF24();

private:
    char m_0[448];
};

class CRemotePropertyF25 : public CMostProperty {
public:
    CRemotePropertyF25();

private:
    char m_0[448];
};

class CRemotePropertyF26 : public CMostProperty {
public:
    CRemotePropertyF26();

private:
    char m_0[448];
};

class CRemotePropertyF27 : public CMostProperty {
public:
    CRemotePropertyF27();

private:
    char m_0[448];
};

class CRemotePropertyF28 : public CMostProperty {
public:
    CRemotePropertyF28();

private:
    char m_0[448];
};

class CRemotePropertyF29 : public CMostProperty {
public:
    CRemotePropertyF29();

private:
    char m_0[448];
};

class CRemotePropertyF30 : public CMostProperty {
public:
    CRemotePropertyF30();

private:
    char m_0[448];
};

class CRemotePropertyF31 : public CMostProperty {
public:
    CRemotePropertyF31();

private:
    char m_0[492];
};

class CRemotePropertyF32 : public CMostProperty {
public:
    CRemotePropertyF32();

private:
    char m_0[492];
};

class CRemotePropertyF33 : public CMostProperty {
public:
    CRemotePropertyF33();

private:
    char m_0[496];
};

class CRemotePropertyF34 : public CMostProperty {
public:
    CRemotePropertyF34();

private:
    char m_0[496];
};

class CRemotePropertyF50 : public CMostProperty {
public:
    CRemotePropertyF50();

private:
    char m_0[492];
};

class CRemoteControlDevice : public CMostFblock {
public:
    CRemoteControlDevice(unsigned char fblock, unsigned char instance, void *handler);
    virtual ~CRemoteControlDevice();
    void registerProperties(unsigned char fblock) __asm__("FUN_09216a34");

private:
    CRemoteProperty200 m_property200;
    CRemoteProperty201 m_property201;
    CRemoteProperty202 m_property202;
    CRemoteProperty400 m_property400;
    CRemoteProperty401 m_property401;
    CRemoteProperty423 m_property423;
    CRemoteProperty460 m_property460;
    CRemoteProperty461 m_property461;
    CRemoteProperty462 m_property462;
    CRemoteProperty463 m_property463;
    CRemoteProperty464 m_property464;
    CRemoteProperty465 m_property465;
    CRemoteProperty466 m_property466;
    CRemoteProperty4E0 m_property4e0;
    CRemoteProperty4E1 m_property4e1;
    CRemotePropertyCFF m_propertycff;
    CRemotePropertyE00 m_propertye00;
    CRemotePropertyF20 m_propertyf20;
    CRemotePropertyF21 m_propertyf21;
    CRemotePropertyF22 m_propertyf22;
    CRemotePropertyF23 m_propertyf23;
    CRemotePropertyF24 m_propertyf24;
    CRemotePropertyF25 m_propertyf25;
    CRemotePropertyF26 m_propertyf26;
    CRemotePropertyF27 m_propertyf27;
    CRemotePropertyF28 m_propertyf28;
    CRemotePropertyF29 m_propertyf29;
    CRemotePropertyF30 m_propertyf30;
    CRemotePropertyF31 m_propertyf31;
    CRemotePropertyF32 m_propertyf32;
    CRemotePropertyF33 m_propertyf33;
    CRemotePropertyF34 m_propertyf34;
    CRemotePropertyF50 m_propertyf50;
};

#endif
