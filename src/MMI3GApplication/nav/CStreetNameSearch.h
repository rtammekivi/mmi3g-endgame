#ifndef CSTREETNAMESEARCH_H
#define CSTREETNAMESEARCH_H

#pragma interface

struct CNameKey {
    CNameKey() __asm__("FUN_0822c3c6");

    int m_0;
    short m_4;
};

struct CNameFlags {
    CNameFlags() __asm__("FUN_08301d74");

    int m_0[6];
};

struct CNameResult {
    CNameResult();

    char m_name[120];
    char m_phoneme[240];
    CNameKey m_first;
    CNameKey m_second;
    int m_376;
    int m_380;
    int m_384;
    int m_388;
    CNameFlags m_flags;
    int m_416;
    int m_420;
};

struct CNameSearch {
    CNameSearch();

    int m_kind;
    char m_4[132];
    char m_country[240];
    char m_city[2520];
    char m_street[1536];
    int m_4432;
};

struct CNameFeatures {
    unsigned m_0 : 4;
    unsigned m_isUtf8 : 1;
    unsigned m_5 : 2;
    unsigned m_hasArticles : 1;
};

class CNameDatabaseSource {
public:
    int m_0[4];
};

class CNameDatabaseOwner {
public:
    int m_0[7];
};

class CNameDatabase : public CNameDatabaseOwner, public CNameDatabaseSource {
public:
    void attach() __asm__("FUN_080b6ef0");
};

class CNameProvider {
public:
    CNameProvider();
    ~CNameProvider();

private:
    int m_0[10];
};

class CNameLookup {
public:
    CNameLookup(CNameDatabaseSource *source);
    ~CNameLookup();
    const char *countryName(unsigned country, int language, int unused) __asm__("FUN_08ccd098");
    int search(const CNameSearch &search, int mode) __asm__("FUN_08ccb6cc");
    int result(int first, int second, int third, CNameResult *result, int fourth, int count) __asm__("FUN_08ccc35c");
    void finish() __asm__("FUN_08ccb614");
    unsigned features(int index) __asm__("FUN_08cccc98");
    unsigned encoding(int index) __asm__("FUN_08cccc48");

private:
    int m_0[4];
};

class CNameLoader {
public:
    static CNameLoader *instance() __asm__("FUN_08210c08");
    int state() const __asm__("FUN_0822c4e4");
    CNameDatabase *database() const __asm__("FUN_0822c4f4");
};

extern CNameDatabase *nameDatabase __asm__("d_09a334c4");
CNameLookup *nameLookup(CNameDatabase *database) __asm__("FUN_08301e70");

#endif
