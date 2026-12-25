/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memset=0x0804b7cc __movstrSI12_i4=0x0804d180 _ZN15CLwtEntryDetailC2Ei=0x08f1e55c _ZN17CLwtDetailsWriterC1Ev=0x0938ad8c _ZN18CLwtPositionDetailC1Ei=0x0938ab90 _ZTV18CLwtPositionDetail=0x09a1f38c _ZN11CDetailHeadC1Ei=0x0938ab6c _ZN15CLwtTimesDetailC1Ei=0x0938a904 _ZN14CLwtTypeDetailC1Ei=0x0938ab10 _ZN14CLwtFlagDetailC1Ei=0x0938aa50 _ZN17CLwtAddressDetailC1Ei=0x0938aa00 _ZN14CLwtPairDetailC1Ei=0x0938aab0 _ZN14CLwtWaysDetailC1Ei=0x0938ac3c _ZN14CLwtMarkDetailC1Ei=0x0938acac _ZN14CLwtAreaDetailC1Ei=0x0938ad1c _ZN20CLwtIdentifierDetailC1Ei=0x0938a960 _ZN14CLwtNameDetailC1Ei=0x0938a9b0 */
#pragma interface

extern "C" void *memset(void *target, int value, unsigned size);

struct SLwtDetailPosition {
    int m_x;
    int m_y;
    int m_8;
};

extern const SLwtDetailPosition g_noPosition __asm__("d_0943586c");

struct SLwtReplyPart;

class CLwtDetailParts {
public:
    const SLwtReplyPart *getFirst() const __asm__("FUN_0938ad78");
};

unsigned getPartKind(const SLwtReplyPart *part) __asm__("FUN_0938a8d0");
const SLwtReplyPart *getNextPart(const SLwtReplyPart *part) __asm__("FUN_0938a8e2");
unsigned getCurrentPosition(const int *vehicle, SLwtDetailPosition *position, const char *caller) __asm__("FUN_08eabf20");

extern const char g_creator[] __asm__("s_09a1e528");

class CLwtEntryDetail {
public:
    CLwtEntryDetail(int size);
    virtual ~CLwtEntryDetail();
    virtual int write(const void *name, void *reply) = 0;
    virtual int writePoi(const void *poi, void *reply) = 0;
    virtual int print(char **target, unsigned *space, const SLwtReplyPart *part) = 0;

private:
    int m_size;
};

class CDetailHead {
public:
    CDetailHead(int kind);

private:
    int m_0[3];
};

class CLwtPositionDetail : public CLwtEntryDetail {
public:
    CLwtPositionDetail(int kind);
    virtual ~CLwtPositionDetail();
    virtual int write(const void *name, void *reply);
    virtual int writePoi(const void *poi, void *reply);
    virtual int print(char **target, unsigned *space, const SLwtReplyPart *part);
    void setPosition(const SLwtDetailPosition &position) __asm__("FUN_0938abfc");

private:
    CDetailHead m_head;
    SLwtDetailPosition m_position;
};

CLwtPositionDetail::CLwtPositionDetail(int kind) : CLwtEntryDetail(12), m_head(kind), m_position(g_noPosition)
{
}

void CLwtPositionDetail::setPosition(const SLwtDetailPosition &position)
{
    m_position = position;
}

template <int Size>
class CLwtDetailData : public CLwtEntryDetail {
private:
    int m_8[Size];

protected:
    CLwtDetailData();
};

#define DETAIL(name, size) \
    class name { \
    public: \
        name(int kind); \
        operator CLwtEntryDetail *() { return (CLwtEntryDetail *)this; } \
\
    private: \
        int m_0[size]; \
    };

DETAIL(CLwtTimesDetail, 4)
DETAIL(CLwtTypeDetail, 5)
DETAIL(CLwtFlagDetail, 3)
DETAIL(CLwtAddressDetail, 63)
DETAIL(CLwtPairDetail, 4)
DETAIL(CLwtWaysDetail, 5)
DETAIL(CLwtMarkDetail, 3)
DETAIL(CLwtAreaDetail, 4)
DETAIL(CLwtIdentifierDetail, 4)
DETAIL(CLwtNameDetail, 33)

class CLwtDetailsWriter {
public:
    CLwtDetailsWriter();
    void select(unsigned flags, const int *vehicle) __asm__("FUN_0938b124");
    int print(const CLwtDetailParts *parts, char *target, unsigned *space) __asm__("FUN_0938b32c");

private:
    enum { DetailAmount = 11 };

    CLwtEntryDetail *m_selected[DetailAmount];
    unsigned short m_amount;
    CLwtEntryDetail *m_details[DetailAmount];
    CLwtTimesDetail m_times;
    CLwtTypeDetail m_type;
    CLwtPositionDetail m_position;
    CLwtFlagDetail m_flag;
    CLwtAddressDetail m_address;
    CLwtPairDetail m_pair;
    CLwtWaysDetail m_ways;
    CLwtMarkDetail m_mark;
    CLwtAreaDetail m_area;
    CLwtIdentifierDetail m_identifier;
    CLwtNameDetail m_name;
};

CLwtDetailsWriter::CLwtDetailsWriter()
    : m_amount(0), m_times(0), m_type(1), m_position(2), m_flag(4), m_address(3), m_pair(9), m_ways(5), m_mark(6),
      m_area(7), m_identifier(8), m_name(10)
{
    m_details[0] = m_times;
    m_details[1] = m_type;
    m_details[2] = &m_position;
    m_details[3] = m_address;
    m_details[9] = m_pair;
    m_details[4] = m_flag;
    m_details[5] = m_ways;
    m_details[6] = m_mark;
    m_details[7] = m_area;
    m_details[8] = m_identifier;
    m_details[10] = m_name;
    memset(m_selected, 0, sizeof m_selected);
}

int CLwtDetailsWriter::print(const CLwtDetailParts *parts, char *target, unsigned *space)
{
    int written = 0;
    const SLwtReplyPart *part = parts->getFirst();
    while (part) {
        if (getPartKind(part) < DetailAmount) {
            int size = m_details[getPartKind(part)]->print(&target, space, part);
            if (size >= 0) {
                written += size;
            } else {
                written = -1;
                break;
            }
        }
        part = getNextPart(part);
    }
    return written;
}

void CLwtDetailsWriter::select(unsigned flags, const int *vehicle)
{
    m_amount = 0;
    if (flags >> 12 & 1) {
        m_selected[m_amount] = m_times;
        m_amount++;
    }
    if (flags & 1) {
        m_selected[m_amount] = m_type;
        m_amount++;
    }
    if (flags >> 1 & 1 || flags >> 2 & 1) {
        if (vehicle[0] || vehicle[1]) {
            m_position.setPosition(*(const SLwtDetailPosition *)vehicle);
        } else {
            SLwtDetailPosition position;
            int identifier = vehicle[1];
            unsigned state = getCurrentPosition(&identifier, &position, g_creator);
            m_position.setPosition(state >> 1 & 1 ? position : g_noPosition);
        }
        m_selected[m_amount] = &m_position;
        m_amount++;
    }
    if (flags >> 11 & 1) {
        m_selected[m_amount] = m_address;
        m_amount++;
    }
    if (flags >> 13 & 1) {
        m_selected[m_amount] = m_pair;
        m_amount++;
    }
    if (flags >> 14 & 1) {
        m_selected[m_amount] = m_name;
        m_amount++;
    }
    if (flags >> 3 & 1) {
        m_selected[m_amount] = m_flag;
        m_amount++;
    }
    if (flags >> 7 & 1) {
        m_selected[m_amount] = m_ways;
        m_amount++;
    }
    if (flags >> 10 & 1) {
        m_selected[m_amount] = m_mark;
        m_amount++;
    }
    if (flags >> 9 & 1) {
        m_selected[m_amount] = m_area;
        m_amount++;
    }
    if (flags >> 8 & 1) {
        m_selected[m_amount] = m_identifier;
        m_amount++;
    }
}
