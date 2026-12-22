/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN13CIndexedFlagsC1ERK14CFlagIndexList=0x08226848 _ZN14CFlagIndexListC1Ev=0x08210e60 _ZN14CFlagIndexListD1Ev=0x0820ec78 */
class CFlagIndexList {
public:
    CFlagIndexList();
    ~CFlagIndexList();

    int append(const int &index) __asm__("FUN_0820ecc4");

private:
    int m_values[13];
};

class CIndexedFlags {
public:
    CIndexedFlags(const CFlagIndexList &list);

private:
    unsigned int m_flags;
};

class CFlagTable {
public:
    void assign(const CIndexedFlags &flags, short count) __asm__("FUN_082268e4");

private:
    int m_values[8];
};

struct CRouteRequest {
    int m_values[1044];
    char m_type;
    int m_values2[2];
    int m_positions[13];
    short m_flags;
};

struct CRouteOptions {
    int m_values[2];
    int m_mode;
};

extern CRouteOptions *routeOptions __asm__("d_09874968");
extern const int requestFlags[] __asm__("d_09424854");
extern const int requestCounts[] __asm__("d_09424838");

class CRouteTarget {
public:
    void setPositions(const int *positions, const int &count) __asm__("FUN_08222240");

private:
    int m_values[1488];
};

class CManeuverPair {
public:
    void setRequest(const CRouteRequest *request) __asm__("FUN_082263d4");

    int hasFlag(unsigned int flag) const { return (m_flags & flag) != 0; }

private:
    int m_value;
    unsigned int m_flags;
    int m_values[2022];
    CRouteTarget m_target;
    CFlagTable m_flagTable;
};

void CManeuverPair::setRequest(const CRouteRequest *request)
{
    char type = request->m_type;
    m_flags = requestFlags[type];
    if (type == 3 && routeOptions->m_mode == 2)
        m_flags |= 2048;
    if (request->m_flags)
        m_flags = request->m_flags;
    m_target.setPositions(request->m_positions, requestCounts[type]);
    CFlagIndexList list;
    if (hasFlag(2048))
        list.append(3);
    list.append(0);
    list.append(1);
    list.append(2);
    list.append(4);
    list.append(5);
    m_flagTable.assign(CIndexedFlags(list), 5);
}
