#ifndef CTELEPHONEREMOTEBLOCK_H
#define CTELEPHONEREMOTEBLOCK_H

#pragma interface

#include "CMostPropertyBase.h"

class CMostRemoteBlock {
public:
    CMostRemoteBlock(unsigned char id, int instance, int client, void *bus, int isRemote);
    virtual ~CMostRemoteBlock();

    int setRegistered(int isRegistered) __asm__("FUN_0808fa64");
    void registerProperty(CMostPropertyBase *property) __asm__("FUN_08091478");

    void setVersion(unsigned char major, unsigned char minor, unsigned char build)
    {
        m_majorVersion = major;
        m_minorVersion = minor;
        m_buildVersion = build;
    }

protected:
    unsigned char m_id;
    int m_8[41];
    unsigned char m_majorVersion;
    unsigned char m_minorVersion;
    unsigned char m_buildVersion;
    int m_b0[1221];
};

class CTelephoneFunction103 : public CMostPropertyBase {
public:
    CTelephoneFunction103();
    ~CTelephoneFunction103();

private:
    int m_data[101];
};

class CTelephoneFunction107 : public CMostPropertyBase {
public:
    CTelephoneFunction107();
    ~CTelephoneFunction107();

private:
    int m_data[187];
};

class CTelephoneFunction110 : public CMostPropertyBase {
public:
    CTelephoneFunction110();
    ~CTelephoneFunction110();

private:
    int m_data[112];
};

class CTelephoneFunction111 : public CMostPropertyBase {
public:
    CTelephoneFunction111();
    ~CTelephoneFunction111();

private:
    int m_data[118];
};

class CTelephoneFunction112 : public CMostPropertyBase {
public:
    CTelephoneFunction112();
    ~CTelephoneFunction112();

private:
    int m_data[95];
};

class CTelephoneFunction113 : public CMostPropertyBase {
public:
    CTelephoneFunction113();
    ~CTelephoneFunction113();

private:
    int m_data[94];
};

class CTelephoneFunction114 : public CMostPropertyBase {
public:
    CTelephoneFunction114();
    ~CTelephoneFunction114();

private:
    int m_data[101];
};

class CTelephoneFunction115 : public CMostPropertyBase {
public:
    CTelephoneFunction115();
    ~CTelephoneFunction115();

private:
    int m_data[107];
};

class CTelephoneFunction116 : public CMostPropertyBase {
public:
    CTelephoneFunction116();
    ~CTelephoneFunction116();

private:
    int m_data[95];
};

class CTelephoneFunction117 : public CMostPropertyBase {
public:
    CTelephoneFunction117();
    ~CTelephoneFunction117();

private:
    int m_data[187];
};

class CTelephoneFunction200 : public CMostPropertyBase {
public:
    CTelephoneFunction200();
    ~CTelephoneFunction200();

private:
    int m_data[107];
};

class CTelephoneFunction201 : public CMostPropertyBase {
public:
    CTelephoneFunction201();
    ~CTelephoneFunction201();

private:
    int m_data[119];
};

class CTelephoneFunction202 : public CMostPropertyBase {
public:
    CTelephoneFunction202();
    ~CTelephoneFunction202();

private:
    int m_data[69];
};

class CTelephoneFunction250 : public CMostPropertyBase {
public:
    CTelephoneFunction250();
    ~CTelephoneFunction250();

private:
    int m_data[107];
};

class CTelephoneFunction251 : public CMostPropertyBase {
public:
    CTelephoneFunction251();
    ~CTelephoneFunction251();

private:
    int m_data[95];
};

class CTelephoneFunction252 : public CMostPropertyBase {
public:
    CTelephoneFunction252();
    ~CTelephoneFunction252();

private:
    int m_data[75];
};

class CTelephoneFunction253 : public CMostPropertyBase {
public:
    CTelephoneFunction253();
    ~CTelephoneFunction253();

private:
    int m_data[94];
};

class CTelephoneFunction254 : public CMostPropertyBase {
public:
    CTelephoneFunction254();
    ~CTelephoneFunction254();

private:
    int m_data[139];
};

class CTelephoneFunction255 : public CMostPropertyBase {
public:
    CTelephoneFunction255();
    ~CTelephoneFunction255();

private:
    int m_data[95];
};

class CTelephoneFunction25a : public CMostPropertyBase {
public:
    CTelephoneFunction25a();
    ~CTelephoneFunction25a();

private:
    int m_data[94];
};

class CTelephoneFunction260 : public CMostPropertyBase {
public:
    CTelephoneFunction260();
    ~CTelephoneFunction260();

private:
    int m_data[89];
};

class CTelephoneFunction261 : public CMostPropertyBase {
public:
    CTelephoneFunction261();
    ~CTelephoneFunction261();

private:
    int m_data[89];
};

class CTelephoneFunction262 : public CMostPropertyBase {
public:
    CTelephoneFunction262();
    ~CTelephoneFunction262();

private:
    int m_data[130];
};

class CTelephoneFunction263 : public CMostPropertyBase {
public:
    CTelephoneFunction263();
    ~CTelephoneFunction263();

private:
    int m_data[101];
};

class CTelephoneFunction264 : public CMostPropertyBase {
public:
    CTelephoneFunction264();
    ~CTelephoneFunction264();

private:
    int m_data[124];
};

class CTelephoneFunction400 : public CMostPropertyBase {
public:
    CTelephoneFunction400();
    ~CTelephoneFunction400();

private:
    int m_data[69];
};

class CTelephoneFunction401 : public CMostPropertyBase {
public:
    CTelephoneFunction401();
    ~CTelephoneFunction401();

private:
    int m_data[89];
};

class CTelephoneFunction402 : public CMostPropertyBase {
public:
    CTelephoneFunction402();
    ~CTelephoneFunction402();

private:
    int m_data[101];
};

class CTelephoneFunction403 : public CMostPropertyBase {
public:
    CTelephoneFunction403();
    ~CTelephoneFunction403();

private:
    int m_data[101];
};

class CTelephoneFunction404 : public CMostPropertyBase {
public:
    CTelephoneFunction404();
    ~CTelephoneFunction404();

private:
    int m_data[101];
};

class CTelephoneFunction420 : public CMostPropertyBase {
public:
    CTelephoneFunction420();
    ~CTelephoneFunction420();

private:
    int m_data[68];
};

class CTelephoneFunction421 : public CMostPropertyBase {
public:
    CTelephoneFunction421();
    ~CTelephoneFunction421();

private:
    int m_data[102];
};

class CTelephoneFunction422 : public CMostPropertyBase {
public:
    CTelephoneFunction422();
    ~CTelephoneFunction422();

private:
    int m_data[75];
};

class CTelephoneFunction423 : public CMostPropertyBase {
public:
    CTelephoneFunction423();
    ~CTelephoneFunction423();

private:
    int m_data[69];
};

class CTelephoneFunction424 : public CMostPropertyBase {
public:
    CTelephoneFunction424();
    ~CTelephoneFunction424();

private:
    int m_data[103];
};

class CTelephoneFunction425 : public CMostPropertyBase {
public:
    CTelephoneFunction425();
    ~CTelephoneFunction425();

private:
    int m_data[94];
};

class CTelephoneFunction426 : public CMostPropertyBase {
public:
    CTelephoneFunction426();
    ~CTelephoneFunction426();

private:
    int m_data[69];
};

class CTelephoneFunction427 : public CMostPropertyBase {
public:
    CTelephoneFunction427();
    ~CTelephoneFunction427();

private:
    int m_data[69];
};

class CTelephoneFunction428 : public CMostPropertyBase {
public:
    CTelephoneFunction428();
    ~CTelephoneFunction428();

private:
    int m_data[101];
};

class CTelephoneFunction441 : public CMostPropertyBase {
public:
    CTelephoneFunction441();
    ~CTelephoneFunction441();

private:
    int m_data[75];
};

class CTelephoneFunction442 : public CMostPropertyBase {
public:
    CTelephoneFunction442();
    ~CTelephoneFunction442();

private:
    int m_data[95];
};

class CTelephoneFunction443 : public CMostPropertyBase {
public:
    CTelephoneFunction443();
    ~CTelephoneFunction443();

private:
    int m_data[101];
};

class CTelephoneFunction446 : public CMostPropertyBase {
public:
    CTelephoneFunction446();
    ~CTelephoneFunction446();

private:
    int m_data[68];
};

class CTelephoneFunction462 : public CMostPropertyBase {
public:
    CTelephoneFunction462();
    ~CTelephoneFunction462();

private:
    int m_data[111];
};

class CTelephoneFunction466 : public CMostPropertyBase {
public:
    CTelephoneFunction466();
    ~CTelephoneFunction466();

private:
    int m_data[97];
};

class CTelephoneFunction490 : public CMostPropertyBase {
public:
    CTelephoneFunction490();
    ~CTelephoneFunction490();

private:
    int m_data[103];
};

class CTelephoneFunction491 : public CMostPropertyBase {
public:
    CTelephoneFunction491();
    ~CTelephoneFunction491();

private:
    int m_data[109];
};

class CTelephoneFunction500 : public CMostPropertyBase {
public:
    CTelephoneFunction500();
    ~CTelephoneFunction500();

private:
    int m_data[106];
};

class CTelephoneFunction501 : public CMostPropertyBase {
public:
    CTelephoneFunction501();
    ~CTelephoneFunction501();

private:
    int m_data[173];
};

class CTelephoneFunction502 : public CMostPropertyBase {
public:
    CTelephoneFunction502();
    ~CTelephoneFunction502();

private:
    int m_data[158];
};

class CTelephoneFunction503 : public CMostPropertyBase {
public:
    CTelephoneFunction503();
    ~CTelephoneFunction503();

private:
    int m_data[147];
};

class CTelephoneFunction504 : public CMostPropertyBase {
public:
    CTelephoneFunction504();
    ~CTelephoneFunction504();

private:
    int m_data[107];
};

class CTelephoneFunction505 : public CMostPropertyBase {
public:
    CTelephoneFunction505();
    ~CTelephoneFunction505();

private:
    int m_data[94];
};

class CTelephoneFunction506 : public CMostPropertyBase {
public:
    CTelephoneFunction506();
    ~CTelephoneFunction506();

private:
    int m_data[100];
};

class CTelephoneFunction507 : public CMostPropertyBase {
public:
    CTelephoneFunction507();
    ~CTelephoneFunction507();

private:
    int m_data[95];
};

class CTelephoneFunction510 : public CMostPropertyBase {
public:
    CTelephoneFunction510();
    ~CTelephoneFunction510();

private:
    int m_data[103];
};

class CTelephoneFunction511 : public CMostPropertyBase {
public:
    CTelephoneFunction511();
    ~CTelephoneFunction511();

private:
    int m_data[121];
};

class CTelephoneFunction512 : public CMostPropertyBase {
public:
    CTelephoneFunction512();
    ~CTelephoneFunction512();

private:
    int m_data[102];
};

class CTelephoneFunction513 : public CMostPropertyBase {
public:
    CTelephoneFunction513();
    ~CTelephoneFunction513();

private:
    int m_data[98];
};

class CTelephoneFunction514 : public CMostPropertyBase {
public:
    CTelephoneFunction514();
    ~CTelephoneFunction514();

private:
    int m_data[97];
};

class CTelephoneFunction520 : public CMostPropertyBase {
public:
    CTelephoneFunction520();
    ~CTelephoneFunction520();

private:
    int m_data[102];
};

class CTelephoneFunction521 : public CMostPropertyBase {
public:
    CTelephoneFunction521();
    ~CTelephoneFunction521();

private:
    int m_data[148];
};

class CTelephoneFunction522 : public CMostPropertyBase {
public:
    CTelephoneFunction522();
    ~CTelephoneFunction522();

private:
    int m_data[118];
};

class CTelephoneFunction550 : public CMostPropertyBase {
public:
    CTelephoneFunction550();
    ~CTelephoneFunction550();

private:
    int m_data[98];
};

class CTelephoneFunction551 : public CMostPropertyBase {
public:
    CTelephoneFunction551();
    ~CTelephoneFunction551();

private:
    int m_data[89];
};

class CTelephoneFunction552 : public CMostPropertyBase {
public:
    CTelephoneFunction552();
    ~CTelephoneFunction552();

private:
    int m_data[89];
};

class CTelephoneFunction553 : public CMostPropertyBase {
public:
    CTelephoneFunction553();
    ~CTelephoneFunction553();

private:
    int m_data[89];
};

class CTelephoneFunction554 : public CMostPropertyBase {
public:
    CTelephoneFunction554();
    ~CTelephoneFunction554();

private:
    int m_data[89];
};

class CTelephoneFunction555 : public CMostPropertyBase {
public:
    CTelephoneFunction555();
    ~CTelephoneFunction555();

private:
    int m_data[89];
};

class CTelephoneFunction556 : public CMostPropertyBase {
public:
    CTelephoneFunction556();
    ~CTelephoneFunction556();

private:
    int m_data[89];
};

class CTelephoneFunction557 : public CMostPropertyBase {
public:
    CTelephoneFunction557();
    ~CTelephoneFunction557();

private:
    int m_data[89];
};

class CTelephoneFunction558 : public CMostPropertyBase {
public:
    CTelephoneFunction558();
    ~CTelephoneFunction558();

private:
    int m_data[131];
};

class CTelephoneFunction559 : public CMostPropertyBase {
public:
    CTelephoneFunction559();
    ~CTelephoneFunction559();

private:
    int m_data[95];
};

class CTelephoneFunction55a : public CMostPropertyBase {
public:
    CTelephoneFunction55a();
    ~CTelephoneFunction55a();

private:
    int m_data[89];
};

class CTelephoneFunction560 : public CMostPropertyBase {
public:
    CTelephoneFunction560();
    ~CTelephoneFunction560();

private:
    int m_data[94];
};

class CTelephoneFunction600 : public CMostPropertyBase {
public:
    CTelephoneFunction600();
    ~CTelephoneFunction600();

private:
    int m_data[140];
};

class CTelephoneFunction601 : public CMostPropertyBase {
public:
    CTelephoneFunction601();
    ~CTelephoneFunction601();

private:
    int m_data[95];
};

class CTelephoneFunction602 : public CMostPropertyBase {
public:
    CTelephoneFunction602();
    ~CTelephoneFunction602();

private:
    int m_data[95];
};

class CTelephoneFunction603 : public CMostPropertyBase {
public:
    CTelephoneFunction603();
    ~CTelephoneFunction603();

private:
    int m_data[116];
};

class CTelephoneFunction604 : public CMostPropertyBase {
public:
    CTelephoneFunction604();
    ~CTelephoneFunction604();

private:
    int m_data[122];
};

class CTelephoneFunction605 : public CMostPropertyBase {
public:
    CTelephoneFunction605();
    ~CTelephoneFunction605();

private:
    int m_data[151];
};

class CTelephoneFunctionc00 : public CMostPropertyBase {
public:
    CTelephoneFunctionc00();
    ~CTelephoneFunctionc00();

private:
    int m_data[89];
};

class CTelephoneFunctionc01 : public CMostPropertyBase {
public:
    CTelephoneFunctionc01();
    ~CTelephoneFunctionc01();

private:
    int m_data[89];
};

class CTelephoneFunctionc02 : public CMostPropertyBase {
public:
    CTelephoneFunctionc02();
    ~CTelephoneFunctionc02();

private:
    int m_data[94];
};

class CTelephoneFunctionc08 : public CMostPropertyBase {
public:
    CTelephoneFunctionc08();
    ~CTelephoneFunctionc08();

private:
    int m_data[101];
};

class CTelephoneFunctionc11 : public CMostPropertyBase {
public:
    CTelephoneFunctionc11();
    ~CTelephoneFunctionc11();

private:
    int m_data[95];
};

class CTelephoneFunctionc20 : public CMostPropertyBase {
public:
    CTelephoneFunctionc20();
    ~CTelephoneFunctionc20();

private:
    int m_data[97];
};

class CTelephoneFunctionc4f : public CMostPropertyBase {
public:
    CTelephoneFunctionc4f();
    ~CTelephoneFunctionc4f();

private:
    int m_data[126];
};

class CTelephoneFunctionc50 : public CMostPropertyBase {
public:
    CTelephoneFunctionc50();
    ~CTelephoneFunctionc50();

private:
    int m_data[103];
};

class CTelephoneFunctionc51 : public CMostPropertyBase {
public:
    CTelephoneFunctionc51();
    ~CTelephoneFunctionc51();

private:
    int m_data[101];
};

class CTelephoneFunctionc52 : public CMostPropertyBase {
public:
    CTelephoneFunctionc52();
    ~CTelephoneFunctionc52();

private:
    int m_data[108];
};

class CTelephoneFunctionc54 : public CMostPropertyBase {
public:
    CTelephoneFunctionc54();
    ~CTelephoneFunctionc54();

private:
    int m_data[97];
};

class CTelephoneFunctionc55 : public CMostPropertyBase {
public:
    CTelephoneFunctionc55();
    ~CTelephoneFunctionc55();

private:
    int m_data[89];
};

class CTelephoneFunctionc5d : public CMostPropertyBase {
public:
    CTelephoneFunctionc5d();
    ~CTelephoneFunctionc5d();

private:
    int m_data[98];
};

class CTelephoneFunctionf00 : public CMostPropertyBase {
public:
    CTelephoneFunctionf00();
    ~CTelephoneFunctionf00();

private:
    int m_data[118];
};

class CTelephoneRemoteBlock : public CMostRemoteBlock {
public:
    CTelephoneRemoteBlock(unsigned char id, int instance, int client, void *bus, void *existing);
    virtual ~CTelephoneRemoteBlock();

    void registerProperties(unsigned char id, void *existing) __asm__("FUN_0901801c");

private:
    CTelephoneFunction103 m_function103;
    CTelephoneFunction107 m_function107;
    CTelephoneFunction110 m_function110;
    CTelephoneFunction111 m_function111;
    CTelephoneFunction112 m_function112;
    CTelephoneFunction113 m_function113;
    CTelephoneFunction114 m_function114;
    CTelephoneFunction115 m_function115;
    CTelephoneFunction116 m_function116;
    CTelephoneFunction117 m_function117;
    CTelephoneFunction200 m_function200;
    CTelephoneFunction201 m_function201;
    CTelephoneFunction202 m_function202;
    CTelephoneFunction250 m_function250;
    CTelephoneFunction251 m_function251;
    CTelephoneFunction252 m_function252;
    CTelephoneFunction253 m_function253;
    CTelephoneFunction254 m_function254;
    CTelephoneFunction255 m_function255;
    CTelephoneFunction25a m_function25a;
    CTelephoneFunction260 m_function260;
    CTelephoneFunction261 m_function261;
    CTelephoneFunction262 m_function262;
    CTelephoneFunction263 m_function263;
    CTelephoneFunction264 m_function264;
    CTelephoneFunction400 m_function400;
    CTelephoneFunction401 m_function401;
    CTelephoneFunction402 m_function402;
    CTelephoneFunction403 m_function403;
    CTelephoneFunction404 m_function404;
    CTelephoneFunction420 m_function420;
    CTelephoneFunction421 m_function421;
    CTelephoneFunction422 m_function422;
    CTelephoneFunction423 m_function423;
    CTelephoneFunction424 m_function424;
    CTelephoneFunction425 m_function425;
    CTelephoneFunction426 m_function426;
    CTelephoneFunction427 m_function427;
    CTelephoneFunction428 m_function428;
    CTelephoneFunction441 m_function441;
    CTelephoneFunction442 m_function442;
    CTelephoneFunction443 m_function443;
    CTelephoneFunction446 m_function446;
    CTelephoneFunction462 m_function462;
    CTelephoneFunction466 m_function466;
    CTelephoneFunction490 m_function490;
    CTelephoneFunction491 m_function491;
    CTelephoneFunction500 m_function500;
    CTelephoneFunction501 m_function501;
    CTelephoneFunction502 m_function502;
    CTelephoneFunction503 m_function503;
    CTelephoneFunction504 m_function504;
    CTelephoneFunction505 m_function505;
    CTelephoneFunction506 m_function506;
    CTelephoneFunction507 m_function507;
    CTelephoneFunction510 m_function510;
    CTelephoneFunction511 m_function511;
    CTelephoneFunction512 m_function512;
    CTelephoneFunction513 m_function513;
    CTelephoneFunction514 m_function514;
    CTelephoneFunction520 m_function520;
    CTelephoneFunction521 m_function521;
    CTelephoneFunction522 m_function522;
    CTelephoneFunction550 m_function550;
    CTelephoneFunction551 m_function551;
    CTelephoneFunction552 m_function552;
    CTelephoneFunction553 m_function553;
    CTelephoneFunction554 m_function554;
    CTelephoneFunction555 m_function555;
    CTelephoneFunction556 m_function556;
    CTelephoneFunction557 m_function557;
    CTelephoneFunction558 m_function558;
    CTelephoneFunction559 m_function559;
    CTelephoneFunction55a m_function55a;
    CTelephoneFunction560 m_function560;
    CTelephoneFunction600 m_function600;
    CTelephoneFunction601 m_function601;
    CTelephoneFunction602 m_function602;
    CTelephoneFunction603 m_function603;
    CTelephoneFunction604 m_function604;
    CTelephoneFunction605 m_function605;
    CTelephoneFunctionc00 m_functionc00;
    CTelephoneFunctionc01 m_functionc01;
    CTelephoneFunctionc02 m_functionc02;
    CTelephoneFunctionc08 m_functionc08;
    CTelephoneFunctionc11 m_functionc11;
    CTelephoneFunctionc20 m_functionc20;
    CTelephoneFunctionc4f m_functionc4f;
    CTelephoneFunctionc50 m_functionc50;
    CTelephoneFunctionc51 m_functionc51;
    CTelephoneFunctionc52 m_functionc52;
    CTelephoneFunctionc54 m_functionc54;
    CTelephoneFunctionc55 m_functionc55;
    CTelephoneFunctionc5d m_functionc5d;
    CTelephoneFunctionf00 m_functionf00;
};

#endif
