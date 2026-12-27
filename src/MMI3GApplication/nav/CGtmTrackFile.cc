/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN13CGtmTrackFileC1ERK14CGtmFileReaderii=0x08233ee8 _ZN14CGtmFileReaderC1EPKc=0x08232d52 _ZN14CGtmFileReaderD1Ev=0x08232d74 _ZN15CGtmHeaderChunkD1Ev=0x08230b20 _ZN14CGtmPointChunkC1EP14CGtmFileReaderii=0x082313f4 _ZN14CGtmPointChunkC1Ev=0x08233d18 _ZN14CGtmTrackChunkC1EP14CGtmFileReaderii=0x082318e4 _ZN15CGtmHeaderChunkC1EP14CGtmFileReaderii=0x08231c14 _ZN9CGtmChunkC2EiiiPvP14CGtmFileReader=0x08231de0 _ZN9CGtmChunkC2Ev=0x08231da8 _ZTV13CGtmTrackFile=0x09425944 _ZTV14CGtmPointChunk=0x09424e8c memcpy=0x08049910 */
#pragma interface

class CGtmFileReader {
public:
    CGtmFileReader(const char *path);
    ~CGtmFileReader();

private:
    int m_values[266];
};

class CGtmChunk {
public:
    CGtmChunk();
    CGtmChunk(int size, int first, int second, void *buffer, CGtmFileReader *reader);
    virtual ~CGtmChunk();

    int readNextTrack(CGtmChunk *chunk) __asm__("FUN_08231ef8");
    int readTrack(CGtmChunk *chunk) __asm__("FUN_08231e8c");
    int readPreviousTrack(CGtmChunk *chunk) __asm__("FUN_08231f2e");
    int readLastTrack(CGtmChunk *chunk) __asm__("FUN_08231ec2");
    int readNextPoint(CGtmChunk *chunk) __asm__("FUN_08231f64");
    int readPreviousPoint(CGtmChunk *chunk) __asm__("FUN_08231f9a");

protected:
    int m_values[8];
    int m_type;
    int m_values2[11];
};

class CGtmPointChunk : public CGtmChunk {
public:
    CGtmPointChunk();
    CGtmPointChunk(CGtmFileReader *reader, int first, int second);
    virtual ~CGtmPointChunk();

private:
    long long m_point;
};

class CGtmChunkBase {
public:
    virtual ~CGtmChunkBase();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual int load(void *chunk, int position);
};

class CGtmHeaderChunk : public CGtmChunkBase {
public:
    CGtmHeaderChunk(CGtmFileReader *reader, int first, int second);
    virtual ~CGtmHeaderChunk();

    int readHeader() __asm__("FUN_08231c5c");
    int getPosition() __asm__("FUN_08231974");
    int getEnd() __asm__("FUN_08231554");

private:
    CGtmHeaderChunk *reset(unsigned int start)
    {
        m_startHigh = 0;
        m_start = start;
        m_endHigh = 0;
        m_end = 0;
        m_nextHigh = 0;
        m_next = 0;
        return this;
    }

    int m_state;
    unsigned int m_position;
    unsigned int m_start;
    unsigned int m_startHigh;
    unsigned int m_end;
    unsigned int m_endHigh;
    unsigned int m_next;
    unsigned int m_nextHigh;
    int m_values[545];
};

class CGtmTrackChunk {
public:
    CGtmTrackChunk(CGtmFileReader *reader, int first, int second);
    virtual ~CGtmTrackChunk();

private:
    int m_values[553];
};

class CGtmTrackFile {
public:
    CGtmTrackFile(const CGtmFileReader &reader, int first, int second);
    virtual ~CGtmTrackFile();

    void openNextTrack() __asm__("FUN_08233be0");
    void openPreviousTrack() __asm__("FUN_08233c54");
    void openNextPoint() __asm__("FUN_08233d48");
    void openPreviousPoint() __asm__("FUN_08233dd8");

private:
    CGtmFileReader m_reader;
    CGtmChunk *m_current;
    CGtmHeaderChunk m_header;
    CGtmTrackChunk m_track;
    CGtmPointChunk m_point;
    int m_type;
};

int CGtmHeaderChunk::readHeader()
{
    m_position = getPosition();
    CGtmFileReader reader(0);
    CGtmHeaderChunk header(&reader, getPosition(), getEnd());
    header.reset(m_position);
    return load(&header, m_position);
}

CGtmPointChunk::CGtmPointChunk() : m_point(0)
{
}

CGtmPointChunk::CGtmPointChunk(CGtmFileReader *reader, int first, int second)
    : CGtmChunk(sizeof(m_point), first, second, &m_point, reader)
{
    m_type = 2;
}

CGtmTrackFile::CGtmTrackFile(const CGtmFileReader &reader, int first, int second)
    : m_reader(reader), m_current(0), m_header(const_cast<CGtmFileReader *>(&reader), first, second),
      m_track(const_cast<CGtmFileReader *>(&reader), first, second),
      m_point(const_cast<CGtmFileReader *>(&reader), first, second), m_type(3)
{
    m_header.readHeader();
    m_current = (CGtmChunk *)&m_header;
}

void CGtmTrackFile::openNextTrack()
{
    if (m_current) {
        if (m_current->readNextTrack((CGtmChunk *)&m_track)) {
            m_current = (CGtmChunk *)&m_track;
            m_type = 1;
        } else if (m_current->readTrack((CGtmChunk *)&m_header)) {
            m_current = (CGtmChunk *)&m_header;
            m_type = 0;
        } else {
            m_current = 0;
            m_type = 3;
        }
    }
}

void CGtmTrackFile::openPreviousTrack()
{
    if (m_current) {
        if (m_current->readPreviousTrack((CGtmChunk *)&m_track)) {
            m_current = (CGtmChunk *)&m_track;
            m_type = 1;
        } else if (m_current->readLastTrack((CGtmChunk *)&m_header)) {
            m_current = (CGtmChunk *)&m_header;
            m_type = 0;
        } else {
            m_current = 0;
            m_type = 3;
        }
    }
}

void CGtmTrackFile::openNextPoint()
{
    if (m_current) {
        if (m_current->readNextPoint(&m_point)) {
            m_current = &m_point;
            m_type = 2;
        } else if (m_current->readNextTrack((CGtmChunk *)&m_track)) {
            m_current = (CGtmChunk *)&m_track;
            m_type = 1;
        } else if (m_current->readTrack((CGtmChunk *)&m_header)) {
            m_current = (CGtmChunk *)&m_header;
            m_type = 0;
        } else {
            m_current = 0;
        }
    }
}

void CGtmTrackFile::openPreviousPoint()
{
    if (m_current) {
        if (m_current->readPreviousPoint(&m_point)) {
            m_current = &m_point;
            m_type = 2;
        } else if (m_current->readPreviousTrack((CGtmChunk *)&m_track)) {
            m_current = (CGtmChunk *)&m_track;
            m_type = 1;
        } else if (m_current->readLastTrack((CGtmChunk *)&m_header)) {
            m_current = (CGtmChunk *)&m_header;
            m_type = 0;
        } else {
            m_current = 0;
        }
    }
}
