/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN14CSpeechGrammarD1Ev=0x08301dec _ZN17CStreetInfoSourceD1Ev=0x083043fc _ZN18CSpeechGrammarBaseD2Ev=0x08ebb9d8 _ZN19CAnnouncementSourceD1Ev=0x082f68a8 _ZN21CStreetInfoSourceBaseD2Ev=0x08304770 _ZN23CAnnouncementSourceBaseD2Ev=0x082f9270 _ZTV14CSpeechGrammar=0x09484e40 _ZTV17CStreetInfoSource=0x09485d90 _ZTV19CAnnouncementSource=0x0947d7b0 _ZdlPv=0x0807e414 */
#pragma interface

class CAnnouncementSourceBase {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual ~CAnnouncementSourceBase();
};

class CAnnouncementSource : public CAnnouncementSourceBase {
public:
    virtual ~CAnnouncementSource();
};

class CSpeechGrammarBase {
public:
    virtual ~CSpeechGrammarBase();
};

class CSpeechGrammar : public CSpeechGrammarBase {
public:
    virtual ~CSpeechGrammar();
};

class CStreetInfoSourceBase {
public:
    virtual ~CStreetInfoSourceBase();
};

class CStreetInfoSource : public CStreetInfoSourceBase {
public:
    virtual ~CStreetInfoSource();
};

CAnnouncementSource::~CAnnouncementSource()
{
}

CSpeechGrammar::~CSpeechGrammar()
{
}

CStreetInfoSource::~CStreetInfoSource()
{
}
