/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN21CGtmDestinationHolderC1EP14CGtmFileReaderii=0x08233cf4 */
#include "CNavTrace.h"

extern const char s_notRead[] __asm__("s_09424df0");

inline void *operator new(unsigned int, void *place)
{
    return place;
}

class CGtmTourFile {
public:
    int isRead() __asm__("FUN_0822fc2e");
    int getSize() __asm__("FUN_0822fc42");
    bool deserialize() __asm__("FUN_0823120c");
    int getIdentifier() __asm__("FUN_0822fc1a");
    class CGtmFileReader *getReader() __asm__("FUN_0822fc08");

private:
    int m_values[790];
};

class CGtmFileReader {
public:
    bool isOpen() __asm__("FUN_08232dd4");
    bool open() __asm__("FUN_08232dec");
    void getFullPath(char *path, int size) __asm__("FUN_08233044");
    bool close() __asm__("FUN_08232ea8");
};

class CGtmDestination {
public:
    virtual void v0();
    virtual void v1();
    virtual void readFirst();
    virtual int getPosition();
    virtual int getLength();
    virtual int getTime();
    virtual void v6();
    virtual int getIndex();
    virtual int getSegment();
    virtual int getWay();
    virtual int getState();

    int getType() __asm__("FUN_0822fd18");
};

class CGtmDestinationHolder {
public:
    CGtmDestinationHolder(CGtmFileReader *reader, int isRead, int size);
    CGtmDestination *getDestination() __asm__("FUN_08233e68");
    int open() __asm__("FUN_0822fd5e");

private:
    int m_values[1400];
};

struct CGtmTourPosition {
    int m_position;
    int m_type;
    int m_index;
    int m_length;
    int m_time;
    int m_state;
    int m_way;
    int m_segment;
};

class CGtmGuidedTour {
public:
    int getFirstDestination() __asm__("FUN_0823074c");
    int readState() __asm__("FUN_082308c8");

    void updateState()
    {
        CGtmDestination *destination = m_destination.getDestination();
        m_state.m_position = destination->getPosition();
        m_state.m_index = destination->getIndex();
        m_state.m_type = destination->getType();
        m_state.m_length = destination->getLength();
        m_state.m_time = destination->getTime();
        m_state.m_state = destination->getState();
        m_state.m_way = destination->getWay();
        m_state.m_segment = destination->getSegment();
    }

private:
    int m_values[2342];
    CGtmTourFile m_file;
    int m_values2[1055];
    CGtmDestinationHolder m_destination;
    int m_values3[1400];
    CGtmTourPosition m_state;
    int m_values4[57039];
    char m_path[4096];
};

int CGtmGuidedTour::readState()
{
    int isRead = 0;
    if (m_file.getIdentifier() && m_destination.getDestination()) {
        m_destination.open();
        if (m_destination.getDestination()) {
            m_destination.getDestination()->readFirst();
            isRead = m_destination.getDestination()->getPosition();
        }
    }
    if (isRead) {
        updateState();
    } else {
        m_file.getReader()->close();
    }
    return isRead;
}

int CGtmGuidedTour::getFirstDestination()
{
    int position = 0;
    if (m_file.getIdentifier()) {
        if (!m_file.isRead()) {
            navTrace(guidedTourTrace, s_notRead, m_file.getIdentifier());
            m_file.deserialize();
        }
        CGtmFileReader *reader = m_file.getReader();
        if (reader) {
            reader->getFullPath(m_path, sizeof(m_path));
            if (reader->isOpen() || reader->open()) {
                int isRead = m_file.isRead();
                int size = m_file.getSize();
                CGtmDestinationHolder *holder = &m_destination;
                new (holder) CGtmDestinationHolder(reader, isRead, size);
                if (holder->getDestination()) {
                    holder->getDestination()->readFirst();
                    position = holder->getDestination()->getPosition();
                }
            }
            if (position)
                updateState();
        }
    }
    return position;
}


