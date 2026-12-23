/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CNavTripSegmentC1Ev=0x08e31aa0 _ZN21CNavTripSegmentVectorC1Ei=0x08e31ed8 _ZN17CNavVectorStorageC2Ei=0x0808489c _Znaj=0x0807e760 */
void *operator new[](unsigned size) throw();

class CNavTripSegment {
public:
    CNavTripSegment();
    ~CNavTripSegment();

private:
    int m_0[273];
};

class CNavVectorStorage {
public:
    CNavVectorStorage(int capacity);

protected:
    int m_count;
    int m_capacity;
};

class CNavTripSegmentVector : public CNavVectorStorage {
public:
    CNavTripSegmentVector(int capacity);

private:
    void init() {}

    CNavTripSegment *m_segments;
    CNavTripSegment m_default;
};

CNavTripSegmentVector::CNavTripSegmentVector(int capacity)
    : CNavVectorStorage(capacity), m_segments(new CNavTripSegment[m_capacity])
{
    init();
}
