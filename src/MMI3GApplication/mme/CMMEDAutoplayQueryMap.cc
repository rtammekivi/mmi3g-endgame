/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
class CMediaResultSet;

struct SAutoplayQuery {
    CMediaResultSet *query;
    int m_4[4];
};

struct SAutoplayQueryOrder {
    int compare(const SAutoplayQuery &a, const SAutoplayQuery &b) const __asm__("FUN_087d0128");
};

class CAutoplayQueryMap {
public:
    int insert(const SAutoplayQuery &query) __asm__("FUN_087d0434");

private:
    int find(const SAutoplayQuery &query) const __asm__("FUN_087d01cc");
    const SAutoplayQuery &at(int i) const __asm__("FUN_087cfffc");
    void insertAt(int i, int n, const SAutoplayQuery *queries) __asm__("FUN_087d02c8");

    int m_count;
    int m_4[7];
    int m_allowDuplicates;
    SAutoplayQueryOrder m_order;
};

int CAutoplayQueryMap::insert(const SAutoplayQuery &query)
{
    int inserted = 0;
    int position = find(query);
    if (m_allowDuplicates || position >= m_count || m_order.compare(at(position), query) != 0) {
        insertAt(position, 1, &query);
        inserted = 1;
    }
    return inserted;
}
