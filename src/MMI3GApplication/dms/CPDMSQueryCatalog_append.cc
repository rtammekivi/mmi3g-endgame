/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN8CVMValueC1ERKS_=0x0832cc38 _ZN8CVMValueD1Ev=0x08307218 */
class CHBString;

class CVMValue {
public:
    CVMValue(const CVMValue &other);
    ~CVMValue();

private:
    int m_0[5];
};

class CVMValueList {
public:
    int count() const { return m_count; }
    const CVMValue &operator[](int index) const __asm__("FUN_085c26ac");
    void append(const CVMValue &value) __asm__("FUN_0830b6b8");

private:
    int m_count;
};

struct CDMSQueryEntry {
    int m_key;
    CVMValueList *m_values;
};

class CDMSQueryMap {
public:
    int find(const CHBString &name) const __asm__("FUN_085c2a94");
    const CDMSQueryEntry &operator[](int index) const __asm__("FUN_085c2674");

private:
    int m_count;
};

class CPDMSQueryCatalog {
public:
    int appendQueries(const CHBString &name, CVMValueList &queries) const __asm__("FUN_085c2ad8");

private:
    int m_0;
    CDMSQueryMap m_queries;
};

int CPDMSQueryCatalog::appendQueries(const CHBString &name, CVMValueList &queries) const
{
    int index = m_queries.find(name);
    if (index == -1)
        return 0;
    const CVMValueList *values = m_queries[index].m_values;
    for (int i = 0; i < values->count(); i++) {
        CVMValue value((*values)[i]);
        queries.append(value);
    }
    return 1;
}
