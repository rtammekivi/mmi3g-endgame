#ifndef CINFOTAINMENTRECORDERFBLOCK_H
#define CINFOTAINMENTRECORDERFBLOCK_H

#pragma interface

#include "CRecorderProperties.h"

class CMostControlFblock {
public:
    CMostControlFblock(unsigned char id, unsigned instance, void *device, void *client, void *reserved);
    virtual ~CMostControlFblock();

    void setVersion(unsigned char major, unsigned char minor, unsigned char build)
    {
        m_majorVersion = major;
        m_minorVersion = minor;
        m_buildVersion = build;
    }
    void registerProperty(CMostPropertyBase *property) __asm__("FUN_08091478");

protected:
    int m_4[42];
    unsigned char m_majorVersion;
    unsigned char m_minorVersion;
    unsigned char m_buildVersion;
    int m_b0[2];
};

class CRecorderProperty200 : public CMostPropertyBase {
public:
    CRecorderProperty200();
    ~CRecorderProperty200();
    int m_data[65];
};

class CRecorderProperty402 : public CMostPropertyBase {
public:
    CRecorderProperty402();
    ~CRecorderProperty402();
    int m_data[65];
};

class CRecorderProperty403 : public CMostPropertyBase {
public:
    CRecorderProperty403();
    ~CRecorderProperty403();
    int m_data[65];
};

class CRecorderProperty404 : public CMostPropertyBase {
public:
    CRecorderProperty404();
    ~CRecorderProperty404();
    int m_data[65];
};

class CRecorderProperty406 : public CMostPropertyBase {
public:
    CRecorderProperty406();
    ~CRecorderProperty406();
    int m_data[65];
};

class CRecorderProperty407 : public CMostPropertyBase {
public:
    CRecorderProperty407();
    ~CRecorderProperty407();
    int m_data[65];
};

class CRecorderProperty408 : public CMostPropertyBase {
public:
    CRecorderProperty408();
    ~CRecorderProperty408();
    int m_data[65];
};

class CRecorderProperty409 : public CMostPropertyBase {
public:
    CRecorderProperty409();
    ~CRecorderProperty409();
    int m_data[65];
};

class CRecorderProperty40a : public CMostPropertyBase {
public:
    CRecorderProperty40a();
    ~CRecorderProperty40a();
    int m_data[65];
};

class CRecorderProperty40b : public CMostPropertyBase {
public:
    CRecorderProperty40b();
    ~CRecorderProperty40b();
    int m_data[65];
};

class CRecorderProperty410 : public CMostPropertyBase {
public:
    CRecorderProperty410();
    ~CRecorderProperty410();
    int m_data[65];
};

class CRecorderProperty411 : public CMostPropertyBase {
public:
    CRecorderProperty411();
    ~CRecorderProperty411();
    int m_data[65];
};

class CRecorderProperty412 : public CMostPropertyBase {
public:
    CRecorderProperty412();
    ~CRecorderProperty412();
    int m_data[65];
};

class CRecorderProperty413 : public CMostPropertyBase {
public:
    CRecorderProperty413();
    ~CRecorderProperty413();
    int m_data[65];
};

class CRecorderProperty414 : public CMostPropertyBase {
public:
    CRecorderProperty414();
    ~CRecorderProperty414();
    int m_data[65];
};

class CRecorderProperty415 : public CMostPropertyBase {
public:
    CRecorderProperty415();
    ~CRecorderProperty415();
    int m_data[65];
};

class CRecorderProperty416 : public CMostPropertyBase {
public:
    CRecorderProperty416();
    ~CRecorderProperty416();
    int m_data[65];
};

class CRecorderProperty417 : public CMostPropertyBase {
public:
    CRecorderProperty417();
    ~CRecorderProperty417();
    int m_data[65];
};

class CRecorderProperty427 : public CMostPropertyBase {
public:
    CRecorderProperty427();
    ~CRecorderProperty427();
    int m_data[65];
};

class CRecorderProperty41b : public CMostPropertyBase {
public:
    CRecorderProperty41b();
    ~CRecorderProperty41b();
    int m_data[65];
};

class CRecorderProperty421 : public CMostPropertyBase {
public:
    CRecorderProperty421();
    ~CRecorderProperty421();
    int m_data[65];
};

class CRecorderProperty422 : public CMostPropertyBase {
public:
    CRecorderProperty422();
    ~CRecorderProperty422();
    int m_data[65];
};

class CRecorderProperty423 : public CMostPropertyBase {
public:
    CRecorderProperty423();
    ~CRecorderProperty423();
    int m_data[65];
};

class CRecorderProperty41e : public CMostPropertyBase {
public:
    CRecorderProperty41e();
    ~CRecorderProperty41e();
    int m_data[65];
};

class CRecorderProperty425 : public CMostPropertyBase {
public:
    CRecorderProperty425();
    ~CRecorderProperty425();
    int m_data[65];
};

class CRecorderProperty426 : public CMostPropertyBase {
public:
    CRecorderProperty426();
    ~CRecorderProperty426();
    int m_data[65];
};

class CRecorderProperty41c : public CMostPropertyBase {
public:
    CRecorderProperty41c();
    ~CRecorderProperty41c();
    int m_data[65];
};

class CRecorderProperty418 : public CMostPropertyBase {
public:
    CRecorderProperty418();
    ~CRecorderProperty418();
    int m_data[65];
};

class CRecorderProperty41a : public CMostPropertyBase {
public:
    CRecorderProperty41a();
    ~CRecorderProperty41a();
    int m_data[65];
};

class CRecorderProperty419 : public CMostPropertyBase {
public:
    CRecorderProperty419();
    ~CRecorderProperty419();
    int m_data[65];
};

class CRecorderProperty420 : public CMostPropertyBase {
public:
    CRecorderProperty420();
    ~CRecorderProperty420();
    int m_data[65];
};

class CRecorderProperty500 : public CMostPropertyBase {
public:
    CRecorderProperty500();
    ~CRecorderProperty500();
    int m_data[65];
};

class CRecorderProperty600 : public CMostPropertyBase {
public:
    CRecorderProperty600();
    ~CRecorderProperty600();
    int m_data[65];
};

class CRecorderProperty602 : public CMostPropertyBase {
public:
    CRecorderProperty602();
    ~CRecorderProperty602();
    int m_data[65];
};

class CRecorderProperty603 : public CMostPropertyBase {
public:
    CRecorderProperty603();
    ~CRecorderProperty603();
    int m_data[65];
};

class CRecorderProperty604 : public CMostPropertyBase {
public:
    CRecorderProperty604();
    ~CRecorderProperty604();
    int m_data[65];
};

class CRecorderProperty606 : public CMostPropertyBase {
public:
    CRecorderProperty606();
    ~CRecorderProperty606();
    int m_data[65];
};

class CRecorderProperty609 : public CMostPropertyBase {
public:
    CRecorderProperty609();
    ~CRecorderProperty609();
    int m_data[65];
};

class CRecorderProperty60a : public CMostPropertyBase {
public:
    CRecorderProperty60a();
    ~CRecorderProperty60a();
    int m_data[65];
};

class CRecorderProperty60b : public CMostPropertyBase {
public:
    CRecorderProperty60b();
    ~CRecorderProperty60b();
    int m_data[65];
};

class CRecorderPropertycff : public CMostPropertyBase {
public:
    CRecorderPropertycff();
    ~CRecorderPropertycff();
    int m_data[66];
};

class CInfotainmentRecorderFblock : public CMostControlFblock {
public:
    CInfotainmentRecorderFblock(unsigned char id, unsigned instance, void *device, void *client, void *reserved);
    virtual ~CInfotainmentRecorderFblock();

    void registerProperties(unsigned char id, void *reserved) __asm__("FUN_084faab8");

private:
    CRecorderProperty200 m_property200;
    CRecorderProperty300 m_property300;
    CRecorderProperty402 m_property402;
    CRecorderProperty403 m_property403;
    CRecorderProperty404 m_property404;
    CRecorderProperty406 m_property406;
    CRecorderProperty407 m_property407;
    CRecorderProperty408 m_property408;
    CRecorderProperty409 m_property409;
    CRecorderProperty40a m_property40a;
    CRecorderProperty40b m_property40b;
    CRecorderProperty410 m_property410;
    CRecorderProperty411 m_property411;
    CRecorderProperty412 m_property412;
    CRecorderProperty413 m_property413;
    CRecorderProperty414 m_property414;
    CRecorderProperty415 m_property415;
    CRecorderProperty416 m_property416;
    CRecorderProperty417 m_property417;
    CRecorderProperty427 m_property427;
    CRecorderProperty41b m_property41b;
    CRecorderProperty421 m_property421;
    CRecorderProperty422 m_property422;
    CRecorderProperty423 m_property423;
    CRecorderProperty41e m_property41e;
    CRecorderProperty425 m_property425;
    CRecorderProperty426 m_property426;
    CRecorderProperty41c m_property41c;
    CRecorderProperty418 m_property418;
    CRecorderProperty41a m_property41a;
    CRecorderProperty419 m_property419;
    CRecorderProperty420 m_property420;
    CRecorderProperty500 m_property500;
    CRecorderProperty501 m_property501;
    CRecorderProperty502 m_property502;
    CRecorderProperty503 m_property503;
    CRecorderProperty504 m_property504;
    CRecorderProperty5ff m_property5ff;
    CRecorderProperty600 m_property600;
    CRecorderProperty602 m_property602;
    CRecorderProperty603 m_property603;
    CRecorderProperty604 m_property604;
    CRecorderProperty606 m_property606;
    CRecorderProperty609 m_property609;
    CRecorderProperty60a m_property60a;
    CRecorderProperty60b m_property60b;
    CRecorderPropertycff m_propertycff;
    CRecorderPropertye00 m_propertye00;
    CRecorderPropertyf00 m_propertyf00;
};

#endif
