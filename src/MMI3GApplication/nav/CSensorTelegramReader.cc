/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memset=0x0804b7cc _ZN21CSensorTelegramReaderC1Ei=0x093800a4 _ZTV21CSensorTelegramReader=0x09a1bf08 */
#pragma interface

extern "C" void *memset(void *target, int value, unsigned size);

class CSensorTelegramReader {
public:
    CSensorTelegramReader(int source);
    virtual ~CSensorTelegramReader();

private:
    enum { NoTime = -250000 };

    int m_4;
    int m_8;
    int m_12;
    int m_16;
    char m_buffer[432];
    short m_452;
    int m_source;
    short m_460;
    int m_464[3];
    short m_476;
    int m_time;
    int m_484;
    int m_488;
    int m_492;
    short m_496;
    short m_498;
    int m_500;
    int m_504;
    int m_508;
    int m_512;
    int m_516[14];
    int m_572;
    short m_576;
    int m_580;
    int m_584;
    int m_588;
};

CSensorTelegramReader::CSensorTelegramReader(int source) : m_4(0), m_8(0), m_12(0), m_16(0)
{
    memset(m_buffer, 0, sizeof m_buffer);
    m_452 = 0;
    m_source = source;
    m_460 = 0;
    memset(m_464, 0, sizeof m_464);
    m_time = NoTime;
    m_476 = 0;
    m_496 = 0;
    m_508 = 0;
    m_512 = 0;
    m_484 = 0;
    m_488 = 0;
    m_492 = 0;
    m_498 = 0;
    m_500 = 0;
    m_504 = 0;
    memset(m_516, 0, sizeof m_516);
    m_572 = 0;
    m_576 = 0;
    m_580 = 0;
    m_584 = 0;
    m_588 = 0;
}
