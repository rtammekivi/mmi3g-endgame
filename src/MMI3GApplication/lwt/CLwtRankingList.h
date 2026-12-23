#ifndef CLWTRANKINGLIST_H
#define CLWTRANKINGLIST_H

#pragma interface

template <class T>
class CLwtRankingList {
public:
    enum { MaximumAmount = 40 };

    CLwtRankingList();
    int insert(const T &value, const unsigned &cost);
    void clear();
    int getAmount() const;
    const T &getValue(int index) const;
    const unsigned &getCost(int index) const;

    int m_amount;
    unsigned m_costs[MaximumAmount];
    T m_values[MaximumAmount];
};

template <class T>
CLwtRankingList<T>::CLwtRankingList()
{
    clear();
}

template <class T>
int CLwtRankingList<T>::insert(const T &value, const unsigned &cost)
{
    if (m_amount == MaximumAmount && cost >= m_costs[MaximumAmount - 1])
        return 0;
    int i;
    for (i = 0; i < m_amount; i++) {
        if (m_costs[i] > cost) {
            for (int last = m_amount == MaximumAmount ? MaximumAmount - 2 : m_amount - 1; last >= i; last--) {
                m_values[last + 1] = m_values[last];
                m_costs[last + 1] = m_costs[last];
            }
            m_values[i] = value;
            m_costs[i] = cost;
            if (m_amount < MaximumAmount)
                m_amount++;
            return 1;
        }
    }
    if (i < MaximumAmount) {
        m_values[i] = value;
        m_costs[i] = cost;
        m_amount++;
        return 1;
    }
    return 0;
}

#endif
