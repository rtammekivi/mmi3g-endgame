/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
class CNavWideName {
public:
    void set(const char *name) __asm__("FUN_08e9d280");

private:
    int m_values[66];
};

struct CNameSection {
    int m_values[3];
    char m_name[512];
    int m_type;
    int m_values2[3];
    unsigned int m_length;
};

int appendName(void *list, const int *type, const CNavWideName *name) __asm__("FUN_08ea10fc");
int readText(char *text, int size, unsigned short id, const CNameSection *section, const char *name, int a, int b, int c,
             int d, int e) __asm__("FUN_08eddfa4");

class CRouteDescription {
public:
    bool appendType(const CNameSection *section, void *list) __asm__("FUN_0822cb70");
};

bool CRouteDescription::appendType(const CNameSection *section, void *list)
{
    char text[64];
    text[0] = 0;
    bool isAppended = readText(text, sizeof(text), section->m_type + 1281, section, section->m_name, 0, 0, 0, 0, 0) > 0;
    if (isAppended) {
        CNavWideName name;
        int type = 121;
        name.set(text);
        isAppended = appendName(list, &type, &name) >= 0;
    }
    return isAppended;
}
