/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN15CVideoEventInfoC1Ev=0x084297b0 _ZN15CVideoListStateC1Ev=0x084298c4 _ZN16CVideoPathRecordaSERKS_=0x0842bee0 */

class CVideoEventInfo {
public:
    CVideoEventInfo();

private:
    int m_state;
    signed char m_source;
    signed char m_sink;
};

CVideoEventInfo::CVideoEventInfo() : m_state(0), m_source(-1), m_sink(-1)
{
}

class CVideoFlag {
public:
    CVideoFlag() : m_set(false) {}

private:
    bool m_set;
};

class CVideoListState {
public:
    CVideoListState();

private:
    int m_count;
    int m_capacity;
    int m_data;
    CVideoFlag m_owned;
    CVideoFlag m_sorted;
};

CVideoListState::CVideoListState() : m_count(0), m_capacity(0), m_data(0)
{
}

class CVideoPathList {
public:
    CVideoPathList &operator=(const CVideoPathList &other) __asm__("FUN_0842bea0");

private:
    int m_0[4];
};

class CVideoPathRecord {
public:
    CVideoPathRecord &operator=(const CVideoPathRecord &other);

private:
    unsigned char m_id;
    int m_state;
    CVideoPathList m_paths;
    int m_active;
};

CVideoPathRecord &CVideoPathRecord::operator=(const CVideoPathRecord &other)
{
    m_id = other.m_id;
    m_state = other.m_state;
    m_paths = other.m_paths;
    m_active = other.m_active;
    return *this;
}
