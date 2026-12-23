#ifndef SOTACDCDCONFIG_H
#define SOTACDCDCONFIG_H

class SotAcdCDFile {
public:
    enum { NameSize = 36, TitleSize = 16 };

    void setMode(int mode) __asm__("FUN_08f3db90");
    void set(const char *name, int kind, int mode, const char *title, int source, int priority) __asm__("FUN_08f3dbc8");
    void setSize(unsigned int size) __asm__("FUN_08f3ca54");
    void setTime(int time) __asm__("FUN_08f3ca66");
    unsigned int size() const __asm__("FUN_08f3ca78");
    int time() const __asm__("FUN_08f3ca8a");
    const char *name() const __asm__("FUN_08f3ca9c");
    int kind() const __asm__("FUN_08f43dec");
    void setFirstCountry(unsigned char country) __asm__("FUN_08f43dc8");
    void setLastCountry(unsigned char country) __asm__("FUN_08f43dda");
    int isPresent() const __asm__("FUN_08f3caac");

private:
    char m_name[NameSize];
    unsigned char m_36;
    int m_40[8];
    int m_mode;
    char m_title[TitleSize];
    int m_priority;
    int m_source;
    unsigned int m_size;
    int m_104;
    int m_time;
    int m_kind;
};

struct SotAcdMemory;

class SotAcdCDConfig {
public:
    enum { MaxFiles = 8 };
    enum { ForeignCd = 5, NavigationCd = 6 };

    SotAcdCDConfig();
    int configure() __asm__("FUN_08f3cc2c");
    int update() __asm__("FUN_08f3ceb0");
    int hasFiles() const __asm__("FUN_08f3cf80");
    unsigned int count() const __asm__("FUN_08f3cad6");
    void init(SotAcdMemory *memory) __asm__("FUN_08f3cb68");
    void load(SotAcdMemory *memory) __asm__("FUN_08f3cb7e");
    void clearNew() __asm__("FUN_08f3d0a8");
    int isForeignCd() const __asm__("FUN_08f3d0ca");
    int isReady() const __asm__("FUN_08f3d098");
    int isForeign() const __asm__("FUN_08f440fe");
    int isInserted() const __asm__("FUN_08f3d0ba");
    int isNew() const __asm__("FUN_08f3caea");
    SotAcdCDFile *file(unsigned char index) const __asm__("FUN_08f3cf58");

private:
    int m_isReady;
    int m_isForeign;
    int m_isInserted;
    unsigned char m_count;
    unsigned char m_insertions;
    int m_state;
    SotAcdCDFile *m_files;
    int m_isNew;
    int m_isForeignCd;
};

#endif
