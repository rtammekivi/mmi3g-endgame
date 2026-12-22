/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-builtin -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: _ZN13CNavRouteListD1Ev=0x0821e9f4 */
#pragma interface

class CNavRouteList {
public:
    ~CNavRouteList();

private:
    int m_0[82];
};

class CRouteCalculator {
public:
    CRouteCalculator() { construct(); }

    ~CRouteCalculator() {}

    void construct() __asm__("FUN_08287bc0");
    void setRoute(int first, int last, int route) __asm__("FUN_082c0358");
    int run(int mode) __asm__("FUN_08288c44");

    int m_0[16];
    int m_destination;
    int m_68[3];
    short m_country;
    short m_82[12];
    short m_language;
    short m_108[6];
    short m_kind;
    short m_122;
    short m_id;
    short m_126;
    int m_128[350];
    CNavRouteList m_routes;
};

void calculateRoute(short id, short language, short kind, int destination, int route, short country,
                    int mode) __asm__("FUN_082890a4");

void calculateRoute(short id, short language, short kind, int destination, int route, short country, int mode)
{
    CRouteCalculator calculator;
    calculator.setRoute(0, 0, route);
    calculator.m_destination = destination;
    calculator.m_id = id;
    calculator.m_language = language;
    calculator.m_kind = kind;
    calculator.m_country = country;
    calculator.run(mode);
}
