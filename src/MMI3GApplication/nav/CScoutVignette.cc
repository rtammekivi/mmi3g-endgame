/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -fno-builtin -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: strncmp=0x0804b0cc */
extern "C" int strncmp(const char *first, const char *second, unsigned int size);

struct CScoutSegment {
    int m_way;
    int m_values[4];
    unsigned int m_unused : 28;
    unsigned int m_isToll : 1;
    unsigned int m_unused2 : 3;
};

struct CWayName {
    int m_values[11];
    char m_text[224];
};

extern bool hasVignetteWays __asm__("d_09c43e7c");
extern const char s_schengen[] __asm__("s_094270b0");
extern const char s_federal[] __asm__("s_094270b8");

int readNameIds(int way, int kind, int size, short *count, int *ids, int *kinds) __asm__("FUN_08274558");
int readName(int id, CWayName *name) __asm__("FUN_082799ec");

class CScoutVignette {
public:
    int isExcluded(int state, const CScoutSegment *segment) __asm__("FUN_0823a7a4");

private:
    int m_value;
    int m_mode;
};

int CScoutVignette::isExcluded(int state, const CScoutSegment *segment)
{
    if (!segment->m_isToll)
        return 0;
    if (!m_mode) {
        hasVignetteWays = true;
        return 1;
    }
    int ids[32];
    int kinds[32];
    short count;
    if (!readNameIds(segment->m_way, 2, 32, &count, ids, kinds)) {
        for (int i = 0; i < count; i++) {
            CWayName name;
            if (kinds[i] == 2 && !readName(ids[i], &name)) {
                if (!strncmp(name.m_text, s_schengen, 5)) {
                    if (m_mode == 1) {
                        hasVignetteWays = true;
                        return 1;
                    }
                } else if (!strncmp(name.m_text, s_federal, 5) && m_mode == 2) {
                    goto found;
                }
            }
        }
    }
    return 0;
found:
    hasVignetteWays = true;
    return 1;
}
