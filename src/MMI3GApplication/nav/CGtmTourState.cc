/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
class CGtmTourFile {
public:
    int getIdentifier() __asm__("FUN_0822fc1a");
    class CGtmFileReader *getReader() __asm__("FUN_0822fc08");

private:
    int m_values[790];
};

class CGtmFileReader {
public:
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
    int readState() __asm__("FUN_082308c8");

private:
    int m_values[2342];
    CGtmTourFile m_file;
    int m_values2[1055];
    CGtmDestinationHolder m_destination;
    int m_values3[1400];
    CGtmTourPosition m_state;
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
        CGtmDestination *destination = m_destination.getDestination();
        m_state.m_position = destination->getPosition();
        m_state.m_index = destination->getIndex();
        m_state.m_type = destination->getType();
        m_state.m_length = destination->getLength();
        m_state.m_time = destination->getTime();
        m_state.m_state = destination->getState();
        m_state.m_way = destination->getWay();
        m_state.m_segment = destination->getSegment();
    } else {
        m_file.getReader()->close();
    }
    return isRead;
}
