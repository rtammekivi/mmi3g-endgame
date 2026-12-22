#ifndef CNAVSPEECHTYPES_H
#define CNAVSPEECHTYPES_H

#pragma interface

class CMostHandle {
public:
    CMostHandle();
    ~CMostHandle();

private:
    int m_address;
    int m_4;
    int m_8;
};

class CNavSpeechLanguage {
public:
    CNavSpeechLanguage(unsigned char language, unsigned char country, unsigned short variant);
    virtual ~CNavSpeechLanguage();

private:
    unsigned char m_language;
    unsigned char m_country;
    unsigned short m_variant;
};

class CNavSpeechLanguages {
public:
    CNavSpeechLanguages(int capacity);
    virtual ~CNavSpeechLanguages();

private:
    int m_4[11];
};

class CNavSpeakers {
public:
    CNavSpeakers(int capacity);
    virtual ~CNavSpeakers();

private:
    int m_4[15];
};

#endif
