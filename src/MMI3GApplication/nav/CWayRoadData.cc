/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN10CRoadNamesC1Ev=0x0822b77c _ZN10CRoadSignsC1Ev=0x0822bc50 _ZN12CWayDataBaseC2Ei=0x08214c64 _ZN12CWayRoadDataC1Ei=0x0822bc78 _ZTV12CWayRoadData=0x09423d90 memset=0x0804b7cc */
#pragma interface

extern "C" void *memset(void *data, int value, unsigned int size);

struct CRoadIds {
    int m_first;
    int m_values[1];
    int m_text;
    int m_last;
};

struct CRoadNames {
    CRoadNames();

    int m_values[21];
};

struct CRoadSigns {
    CRoadSigns();

    int m_values[6];
};

int readRoadIds(int way, CRoadIds *ids) __asm__("FUN_08212d14");

class CWayDataBase {
public:
    CWayDataBase(int type);
    virtual ~CWayDataBase();

private:
    int m_type;
};

class CWayRoadData : public CWayDataBase {
public:
    CWayRoadData(int way);
    virtual ~CWayRoadData();

    int readText(int text, char *type) __asm__("FUN_0822b92c");
    int readNames(int id, CRoadNames *names) __asm__("FUN_0822ba20");
    int readSigns(int way, CRoadNames *names) __asm__("FUN_0822bac4");
    bool hasSigns(int way) __asm__("FUN_0822bb54");
    bool isSameText(const int *first, const int *second) __asm__("FUN_0822b840");

private:
    CRoadNames m_names;
    CRoadNames m_signs;
    char m_text[23];
    int m_isValid;
    CRoadSigns m_roadSigns;
    int m_way;
};

CWayRoadData::CWayRoadData(int way) : CWayDataBase(2), m_isValid(0), m_way(way)
{
    memset(m_text, 0, sizeof(m_text));
    CRoadIds ids;
    if (readRoadIds(way, &ids) && readText(ids.m_text, m_text) && readNames(ids.m_first, &m_names) &&
        readSigns(way, &m_signs))
        m_isValid = 1;
}

bool CWayRoadData::hasSigns(int way)
{
    bool isSame = false;
    CRoadNames names;
    if (readSigns(way, &names)) {
        if (m_signs.m_values[0] == names.m_values[0])
            isSame = true;
        else
            isSame = isSameText(&names.m_values[1], &m_signs.m_values[1]);
    }
    return isSame;
}
