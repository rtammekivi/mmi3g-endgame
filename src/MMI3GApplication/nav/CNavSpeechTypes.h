#ifndef CNAVSPEECHTYPES_H
#define CNAVSPEECHTYPES_H

#pragma interface

class CNavSpeechLanguage {
public:
    CNavSpeechLanguage();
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
