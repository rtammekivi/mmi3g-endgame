/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CGtmTourFileC1Ev=0x08230f44 _ZN13CGtmPositionsC1Ev=0x08233888 _ZN14CGtmGuidedTourC1Ev=0x08230dc8 _ZN14CGtmNameReaderC1Ev=0x08233f8c _ZN15CGtmPointReaderC1Ev=0x08230c0c _ZN16CGtmNextTourFileC1Ev=0x0823406c _ZN17CGtmTourDirectoryC1Ev=0x08232520 _ZN18CGtmTourAccessBaseC2Ev=0x0822fa20 _ZTV14CGtmGuidedTour=0x09424924 __movstrSI12_i4=0x0804d180 memset=0x0804b7cc */
#pragma interface

extern "C" void *memset(void *data, int value, unsigned int size);

struct CGtmPosition {
    int m_wayId;
    int m_segment;
    int m_offset;
};

extern const CGtmPosition noPosition __asm__("d_0943586c");

class CGtmTourAccessBase {
public:
    CGtmTourAccessBase();

    virtual int isActive();
    virtual ~CGtmTourAccessBase();

private:
    int m_values[271];
};

class CGtmTourDirectory {
public:
    CGtmTourDirectory();

private:
    int m_values[2069];
};

class CGtmTourFile {
public:
    CGtmTourFile();

private:
    int m_values[790];
};

class CGtmNextTourFile {
public:
    CGtmNextTourFile();

private:
    int m_values[792];
};

class CGtmPointReader {
public:
    CGtmPointReader();

private:
    int m_values[1400];
};

class CGtmNameReader {
public:
    CGtmNameReader();

private:
    int m_values[1400];
};

class CGtmPositions {
public:
    CGtmPositions();

private:
    int m_values[53022];
};

struct CGtmTourInfo {
    CGtmTourInfo() { memset(this, 0, sizeof(*this)); }

    int m_values[263];
};

struct CGtmTourState {
    CGtmTourState() { memset(this, 0, sizeof(*this)); }

    int m_values[8];
};

class CGtmGuidedTour : public CGtmTourAccessBase {
public:
    CGtmGuidedTour();

    virtual int isActive();

private:
    CGtmTourDirectory m_directory;
    int m_isOpen;
    CGtmTourFile m_file;
    CGtmTourInfo m_info;
    CGtmNextTourFile m_nextFile;
    CGtmPointReader m_points;
    CGtmNameReader m_names;
    CGtmTourState m_state;
    CGtmPosition m_position;
    int m_isActive;
    int m_isFirst;
    int m_values[4000];
    CGtmPositions m_positions;
    int m_listCount;
    int m_list[10];
    int m_error;
};

CGtmGuidedTour::CGtmGuidedTour() : m_isOpen(0), m_position(noPosition), m_isActive(0), m_isFirst(1)
{
    m_listCount = 0;
    m_error = 0;
    memset(m_values, 0, sizeof(m_values));
    memset(m_list, 0, sizeof(m_list));
}
