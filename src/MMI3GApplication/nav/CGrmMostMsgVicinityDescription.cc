/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

void navTrace(void *trace, const char *format, ...) __asm__("FUN_08e832b0");

extern char grmMostTrace[] __asm__("d_09b0dae8");
extern const char s_09423714[];
extern const char s_09423760[];

class CVicinityText {
public:
    unsigned packedSize() const __asm__("FUN_08ea0cd8");
    void pack(char *to, unsigned size) const __asm__("FUN_08ea0d14");

private:
    char m_text[2076];
};

struct SVicinityDescription {
    int m_id;
    CVicinityText m_street;
    CVicinityText m_city;
    CVicinityText m_country;
};

struct SMostSender {
    int m_device;
    int m_instance;
};

struct SMostMessageHeader {
    int m_sequence;
    int m_type;
    int m_flags;
    SMostSender m_sender;
    unsigned m_size;
};

class CMostMessageBuffer {
public:
    char *position() __asm__("FUN_08204154");
    unsigned available() __asm__("FUN_082046bc");
    void advance(int size) __asm__("FUN_08204140");
    unsigned used() __asm__("FUN_082046ac");

private:
    int m_0[4];
};

class CGrmMostMsgVicinityDescription {
public:
    int addVicinityDescription(const SVicinityDescription *description) __asm__("FUN_08229dac");

private:
    enum { VicinityDescription = 807 };

    int sequence() __asm__("FUN_08229d5c");
    const SMostSender &sender() __asm__("FUN_08229d6c");

    int m_0[6];
    CMostMessageBuffer m_buffer;
};

int CGrmMostMsgVicinityDescription::addVicinityDescription(const SVicinityDescription *description)
{
    int result = 1;
    SMostMessageHeader *header = (SMostMessageHeader *)m_buffer.position();
    unsigned total;
    unsigned size = description->m_street.packedSize() + description->m_city.packedSize() + description->m_country.packedSize();
    total = size + sizeof *header;
    if (total > m_buffer.available()) {
        navTrace(grmMostTrace, s_09423714);
        result = 0;
    } else {
        header->m_sequence = sequence();
        header->m_type = VicinityDescription;
        header->m_sender = sender();
        header->m_flags = 0;
        header->m_size = size;
        m_buffer.advance(sizeof *header);
        description->m_street.pack(m_buffer.position(), m_buffer.available());
        m_buffer.advance(description->m_street.packedSize());
        description->m_city.pack(m_buffer.position(), m_buffer.available());
        m_buffer.advance(description->m_city.packedSize());
        description->m_country.pack(m_buffer.position(), m_buffer.available());
        m_buffer.advance(description->m_country.packedSize());
        if (m_buffer.used() != total) {
            navTrace(grmMostTrace, s_09423760);
            result = 0;
        }
    }
    return result;
}
