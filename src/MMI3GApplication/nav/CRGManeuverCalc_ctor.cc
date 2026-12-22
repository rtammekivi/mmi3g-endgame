/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-builtin -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: _ZN13CRGManElementC1Ev=0x0828c454 _ZN12CRGManVectorC1Ev=0x0828c470 _ZN14CRGManElementsC1Ev=0x0828c488 _ZN12CRGWayWindowC1Ev=0x0828c71c _ZN14CRGJunctionMapC1Ev=0x082c8c5c _ZN14CRGVectorCacheC1Ev=0x08296ac4 _ZN15CRGManeuverCalcC1EPv=0x0828c76c */

void *memset(void *s, int c, unsigned int n) __asm__("FUN_0804b7cc");

class CRGManElement {
public:
    CRGManElement();

    int m_words[5];
};

class CRGManVector {
public:
    CRGManVector();

    int m_word;
};

class CRGManElements {
public:
    CRGManElements();
    void clear() __asm__("FUN_082c3b04");

    int m_words[4];
    CRGManElement m_elements[5];
    char m_pad116[140 - 116];
    CRGManVector m_vector;
};

CRGManElements::CRGManElements()
{
    clear();
}

class CRGWayWindow {
public:
    CRGWayWindow();

    char m_data[572];
};

struct CRGWayData {
    CRGWayData() { memset(m_data, 0, sizeof(m_data)); }

    char m_data[1680];
};

class CRGJunctionMap {
public:
    CRGJunctionMap();

    char m_data[768];
};

class CRGVectorCache {
public:
    CRGVectorCache();

    char m_isFilled;
};

class CRGManeuverCalc {
public:
    CRGManeuverCalc(void *route);

    void *m_route;
    CRGWayWindow m_window;
    CRGWayData m_ways;
    CRGJunctionMap m_junctions;
    CRGVectorCache m_cache;
    bool m_isFinished;
    int m_result;
};

CRGManeuverCalc::CRGManeuverCalc(void *route) : m_route(route)
{
    m_isFinished = false;
    m_result = 0;
}
