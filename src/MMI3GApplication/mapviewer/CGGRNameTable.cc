/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CGGRHashBaseC2Ev=0x0808489c _ZN13CGGRNameTableC2Ev=0x092e3b84 _ZN13CGGRNameTableC1Ev=0x092e3be0 _Znaj=0x0807e760 */
void *operator new[](__SIZE_TYPE__ size);

class CGGRHashBase {
public:
    CGGRHashBase();

protected:
    int m_0;
    int m_bucketCount;
};

struct SGGRBucket {
    SGGRBucket() : m_first(0) {}
    ~SGGRBucket();

    void *m_first;
};

class CGGRNameTable : public CGGRHashBase {
public:
    CGGRNameTable();

private:
    SGGRBucket *m_buckets;
    int m_count;
};

CGGRNameTable::CGGRNameTable()
{
    m_buckets = new SGGRBucket[m_bucketCount];
    m_count = 0;
}
