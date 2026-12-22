/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZNK15CTmcOrderedListI13CTmcStorageId18STmcStorageIdOrderE5indexERKS0_=0x080da524 _ZNK15CTmcOrderedListI13CTmcStorageId18STmcStorageIdOrderE2atEi=0x0807193c _ZNK15CTmcOrderedListI14CTmcRankedItem15STmcItemIdOrderE5indexERKS0_=0x080d9b40 _ZNK15CTmcOrderedListI14CTmcRankedItem15STmcItemIdOrderE2atEi=0x0807193c _ZNK15CTmcOrderedListI14CTmcRankedItem17STmcItemRankOrderE5indexERKS0_=0x080d9de4 _ZNK15CTmcOrderedListI14CTmcRankedItem17STmcItemRankOrderE2atEi=0x0807193c _ZNK15CTmcOrderedListI14CTmcRankedItem24STmcItemReverseRankOrderE5indexERKS0_=0x080da088 _ZNK15CTmcOrderedListI14CTmcRankedItem24STmcItemReverseRankOrderE2atEi=0x0807193c _Z10lowerBoundI13CTmcStorageId18STmcStorageIdOrderEiRKT_RK15CTmcOrderedListIS2_T0_ERKS6_=0x080da4a8 _Z10lowerBoundI14CTmcRankedItem15STmcItemIdOrderEiRKT_RK15CTmcOrderedListIS2_T0_ERKS6_=0x080d9ac4 _Z10lowerBoundI14CTmcRankedItem17STmcItemRankOrderEiRKT_RK15CTmcOrderedListIS2_T0_ERKS6_=0x080d9d68 _Z10lowerBoundI14CTmcRankedItem24STmcItemReverseRankOrderEiRKT_RK15CTmcOrderedListIS2_T0_ERKS6_=0x080da00c */
class CTmcStorageId;
class CTmcRankedItem;

template <class T, class Order> class CTmcOrderedList {
public:
    int index(const T &key) const;

    int count() const { return m_count; }
    T *const &at(int i) const;

private:
    int m_count;
    int m_capacity;
    T **m_data;
    int m_growth;
    int m_ordered;
    Order m_order;
};

struct STmcStorageIdOrder {
    int compare(const CTmcStorageId &a, const CTmcStorageId &b) const __asm__("FUN_080da468");
};

struct STmcItemIdOrder {
    int compare(const CTmcRankedItem &a, const CTmcRankedItem &b) const __asm__("FUN_080d9a84");
};

struct STmcItemRankOrder {
    int compare(const CTmcRankedItem &a, const CTmcRankedItem &b) const __asm__("FUN_080d9d28");
};

struct STmcItemReverseRankOrder {
    int compare(const CTmcRankedItem &a, const CTmcRankedItem &b) const __asm__("FUN_080d9fcc");
};

template <class T, class Order> inline int precedes(const T &a, const T &b, const Order &order)
{
    return order.compare(b, a) < 0;
}

template <class T, class Order>
int lowerBound(const T &key, const CTmcOrderedList<T, Order> &list, const Order &order)
{
    int position = 0;
    int count = list.count();
    while (count > 0) {
        int half = count / 2;
        int middle = position + half;
        if (precedes(*list.at(middle), key, order)) {
            position = middle + 1;
            count -= half + 1;
        } else {
            count = half;
        }
    }
    return position;
}

template <class T, class Order> int CTmcOrderedList<T, Order>::index(const T &key) const
{
    int position = lowerBound(key, *this, m_order);
    if (position >= m_count || m_order.compare(*at(position), key) != 0) {
        position = -1;
    }
    return position;
}

template int CTmcOrderedList<CTmcStorageId, STmcStorageIdOrder>::index(const CTmcStorageId &key) const;
template int CTmcOrderedList<CTmcRankedItem, STmcItemIdOrder>::index(const CTmcRankedItem &key) const;
template int CTmcOrderedList<CTmcRankedItem, STmcItemRankOrder>::index(const CTmcRankedItem &key) const;
template int CTmcOrderedList<CTmcRankedItem, STmcItemReverseRankOrder>::index(const CTmcRankedItem &key) const;
template int lowerBound(const CTmcStorageId &key, const CTmcOrderedList<CTmcStorageId, STmcStorageIdOrder> &list, const STmcStorageIdOrder &order);
template int lowerBound(const CTmcRankedItem &key, const CTmcOrderedList<CTmcRankedItem, STmcItemIdOrder> &list, const STmcItemIdOrder &order);
template int lowerBound(const CTmcRankedItem &key, const CTmcOrderedList<CTmcRankedItem, STmcItemRankOrder> &list, const STmcItemRankOrder &order);
template int lowerBound(const CTmcRankedItem &key, const CTmcOrderedList<CTmcRankedItem, STmcItemReverseRankOrder> &list, const STmcItemReverseRankOrder &order);
