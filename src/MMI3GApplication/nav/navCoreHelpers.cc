/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

class CTokenReader {
public:
    int isWhiteSpace(int character) __asm__("FUN_08e7ccb8");
};

int CTokenReader::isWhiteSpace(int character)
{
    return character == ' ' || character == '\t' || character == '\n';
}

void readBlock(void *buffer, const void *source, int size) __asm__("FUN_08e7d544");

class CNavBlockReader {
public:
    int read(int block) __asm__("FUN_08e81570");

private:
    char m_data[512];
    int m_block;
    char m_copy[512];
};

int CNavBlockReader::read(int block)
{
    m_block = block;
    readBlock(m_copy, this, 512);
    return 0;
}

class CBitCursor {
public:
    int takeBitOffset() __asm__("FUN_08e861c4");

private:
    unsigned long long m_bits;
};

int CBitCursor::takeBitOffset()
{
    unsigned long long bits = m_bits;
    m_bits = bits >> 3;
    return bits & 7;
}

extern const char loadRecordedTour __asm__("d_09874970");
extern int recordedTourLoaded __asm__("d_09d5e2a8");

const char *recordedTourName() __asm__("FUN_08f072c8");
int loadTour(const char *name) __asm__("FUN_082368ac");
int loadRecordedTourIfEnabled() __asm__("FUN_08f094bc");

int loadRecordedTourIfEnabled()
{
    return recordedTourLoaded = loadRecordedTour ? loadTour(recordedTourName()) : 0;
}

class CNavPositionServer {
public:
    int position() __asm__("FUN_08f2fea4");
};

extern CNavPositionServer *positionServer __asm__("d_09a5c2ac");

int currentPosition() __asm__("FUN_08f2d9bc");

int currentPosition()
{
    int position = 0;
    if (positionServer)
        position = positionServer->position();
    return position;
}
