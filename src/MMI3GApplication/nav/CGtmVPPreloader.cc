/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN14CGtmTourReaderD1Ev=0x08232d74 _ZN19CGtmDestinationListC1EP14CGtmFileReaderii=0x08233cf4 _ZN19CGtmDestinationListD1Ev=0x08230bec memcpy=0x08049910 */
#pragma interface
#include "CNavTrace.h"
#include "CGtmFileReader.h"

extern const CNavTraceChannel fileErrorTrace __asm__("d_09bde0c4");
extern const char s_plotFile[] __asm__("s_094258b4");
extern const char s_tooManyPoints[] __asm__("s_094258c0");
extern const char s_openFailed[] __asm__("s_094258f4");

int formatText(char *text, unsigned int size, const char *format, ...) __asm__("FUN_08e85840");

struct CViewpoint {
    int m_way;
    int m_segment;
};

class CGtmTourReader : public CGtmFileReader {
public:
    CGtmTourReader(const char *path);
    ~CGtmTourReader();
};

class CGtmDestination {
public:
    virtual void v0();
    virtual void v1();
    virtual void init();
    virtual int getId();
    virtual int getFirstWay();
    virtual int getLastWay();
    bool readFirst(CViewpoint *points, int count) __asm__("FUN_08232274");
    bool readNext() __asm__("FUN_08232200");
};

class CGtmDestinationList {
public:
    CGtmDestinationList(CGtmFileReader *reader, int start, int end);
    ~CGtmDestinationList();
    CGtmDestination *getCurrent() __asm__("FUN_08233e68");
    int next() __asm__("FUN_0822fd5e");

private:
    int m_values[1400];
};

class CGtmVPPreloader {
public:
    void bufferPoints() __asm__("FUN_082339ac");
    CGtmTourReader *getReader() __asm__("FUN_0822fc08");
    int isReady() __asm__("FUN_0823120c");
    int getStart() __asm__("FUN_0822fc2e");
    int getEnd() __asm__("FUN_0822fc42");
    int getIdentifier() __asm__("FUN_0822fc1a");

private:
    int m_values[790];
    unsigned int m_count;
    int m_position;
    int m_values2[3];
    int m_firstWay;
    int m_lastWay;
    int m_value;
    CViewpoint m_points[25600];
    char m_path[4096];
};

void CGtmVPPreloader::bufferPoints()
{
    CGtmTourReader reader = *getReader();
    if ((reader.isOpen() || reader.open()) && isReady()) {
        m_count = 0;
        m_position = 0;
        reader.getFullPath(m_path, sizeof(m_path));
        CGtmDestinationList list(&reader, getStart(), getEnd());
        char name[20];
        formatText(name, sizeof(name), s_plotFile, getIdentifier());
        CGtmDestination *destination = list.getCurrent();
        while (destination && m_count <= 25599) {
            destination->init();
            if (destination->readFirst(m_points + m_count, 25600 - m_count)) {
                m_count++;
                while (destination->readNext())
                    m_count++;
            }
            list.next();
            if (!list.getCurrent()) {
                m_firstWay = destination->getFirstWay();
                m_lastWay = destination->getLastWay();
            }
            destination = list.getCurrent();
        }
        if (m_count > 25599)
            navTrace(fileErrorTrace, s_tooManyPoints);
        reader.close();
    } else {
        navTrace(fileErrorTrace, s_openFailed);
    }
}
