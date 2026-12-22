/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
struct SDbConfig {
    int m_0[3];
};

struct SDbConfigOrder {
    int compare(const SDbConfig &a, const SDbConfig &b) const __asm__("FUN_087cb520");
};

class CDbConfigMap {
public:
    int insert(const SDbConfig &config) __asm__("FUN_087cb930");

private:
    int find(const SDbConfig &config) const __asm__("FUN_087cb5ac");
    const SDbConfig &at(int i) const __asm__("FUN_087cb4e8");
    void insertAt(int i, int n, const SDbConfig *configs) __asm__("FUN_087cb7c4");

    int m_count;
    int m_4[5];
    int m_allowDuplicates;
    SDbConfigOrder m_order;
};

int CDbConfigMap::insert(const SDbConfig &config)
{
    int inserted = 0;
    int position = find(config);
    if (m_allowDuplicates || position >= m_count || m_order.compare(at(position), config) != 0) {
        insertAt(position, 1, &config);
        inserted = 1;
    }
    return inserted;
}
