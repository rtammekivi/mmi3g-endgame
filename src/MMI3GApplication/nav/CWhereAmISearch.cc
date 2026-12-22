/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x08049910 __movstrSI12_i4=0x0804d180 _ZN12CSearchRangeC1Ev=0x08227294 */
#include "CNavCoordinate.h"

extern "C" void *memcpy(void *to, const void *from, unsigned size);
void *hbMemset(void *data, int value, unsigned size) __asm__("FUN_0804b7cc");

extern const CNavCoordinate invalidCoordinate __asm__("d_0943586c");

struct SSearchLimits {
    void reset()
    {
        m_mode = 0;
        m_260 = 0;
        m_264 = -1;
        m_268 = 7;
    }

    int m_mode;
    int m_4[64];
    int m_260;
    int m_264;
    int m_268;
};

struct SSearchParameter {
    void reset() __asm__("FUN_0820e378");

    int m_0[5];
    int m_20;
    int m_24;
    SSearchLimits m_limits;
    int m_300;
};

void SSearchParameter::reset()
{
    m_0[0] = 0;
    m_0[1] = 0;
    m_0[2] = 0;
    m_0[3] = 0;
    m_0[4] = 0;
    m_20 = -1;
    m_24 = 0;
    m_limits.reset();
    m_300 = 5;
}

struct SSearchPoint {
    int m_x;
    int m_y;
    int m_z;
};

class CWhereAmIRequest {
public:
    void reset() __asm__("FUN_0820e3b4");

private:
    SSearchPoint m_start;
    SSearchPoint m_end;
    SSearchParameter m_parameter;
};

void CWhereAmIRequest::reset()
{
    m_start = *(const SSearchPoint *)&invalidCoordinate;
    m_end = *(const SSearchPoint *)&invalidCoordinate;
    m_parameter.reset();
}

struct SSearchResult {
    int m_0[3];
    int m_way;
};

class CWaySearch {
public:
    int find(int *way) __asm__("FUN_0820e400");
    int findNearest(int *way) __asm__("FUN_0820e440");

private:
    int m_0;
    int m_4[3];
    int m_16[3];
    int m_criteria[17];
    SSearchResult m_result;
    int m_112[20];
    int (*m_search)(int *criteria, SSearchResult *result, int *first, int *second);
};

int searchNearest(int *criteria, SSearchResult *result) __asm__("FUN_08271dbc");

int CWaySearch::find(int *way)
{
    if (m_search(m_criteria, &m_result, m_4, m_16) == 0) {
        *way = m_result.m_way;
        return 1;
    }
    return 0;
}

int CWaySearch::findNearest(int *way)
{
    if (searchNearest(m_criteria, &m_result) == 0) {
        *way = m_result.m_way;
        return 1;
    }
    return 0;
}

struct SPositionBlock {
    int m_data[17];
};

class CAddressBlock {
public:
    void reset() __asm__("FUN_08227304");

    int m_data[12];
};

class CAddressList {
public:
    CAddressList &operator=(const CAddressList &other) __asm__("FUN_0820e670");
    void reset() __asm__("FUN_08227254");

    int m_count;
    CAddressBlock m_addresses[8];
};

class CVicinityDescription {
public:
    void set(const SSearchPoint &position, const SPositionBlock *block, int segment, const CAddressBlock *address,
             const CAddressList &list) __asm__("FUN_0820e6bc");
    void reset(const SSearchPoint &position) __asm__("FUN_0820e71c");

private:
    SSearchPoint m_position;
    SPositionBlock m_block;
    int m_80;
    int m_segment;
    CAddressBlock m_address;
    CAddressList m_list;
    int m_changed;
};

CAddressList &CAddressList::operator=(const CAddressList &other)
{
    if (this != &other) {
        for (unsigned i = 0; i < 8; i++)
            memcpy(&m_addresses[i], &other.m_addresses[i], sizeof(CAddressBlock));
    }
    return *this;
}

void CVicinityDescription::set(const SSearchPoint &position, const SPositionBlock *block, int segment,
                               const CAddressBlock *address, const CAddressList &list)
{
    m_position = position;
    memcpy(&m_block, block, sizeof m_block);
    m_segment = segment;
    memcpy(&m_address, address, sizeof m_address);
    m_list = list;
    m_changed = 1;
}

void CVicinityDescription::reset(const SSearchPoint &position)
{
    m_position = position;
    hbMemset(&m_block, 0, sizeof m_block);
    m_segment = 0;
    m_address.reset();
    m_list.reset();
    m_changed = 1;
}

class CSegmentArray {
public:
    int append(const int &segment) __asm__("FUN_0820ecc4");

private:
    int m_0;
    int *m_segments;
    int m_count;
    int m_capacity;
};

int CSegmentArray::append(const int &segment)
{
    if (m_count != m_capacity) {
        m_segments[m_count++] = segment;
        return 1;
    }
    return 0;
}

class CSearchRange {
public:
    CSearchRange();

private:
    int m_data[12];
};

int searchAddress(int route, int segment, int first, int count, const CSearchRange &range) __asm__("FUN_0822384c");

class CAddressSearch {
public:
    int find(int route, int segment) __asm__("FUN_0820ed60");
    int isComplete() __asm__("FUN_0820e87c");

private:
    int m_0[20];
    struct SAddressState {
        int isValid() __asm__("FUN_08229800");
        int isResolved() __asm__("FUN_082298d8");
    } m_state;
};

int CAddressSearch::find(int route, int segment)
{
    return searchAddress(route, segment, 0, 1, CSearchRange());
}

int CAddressSearch::isComplete()
{
    return m_state.isValid() && m_state.isResolved();
}
