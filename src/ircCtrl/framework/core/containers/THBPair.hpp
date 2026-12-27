#ifndef THBPAIR_HPP
#define THBPAIR_HPP

template <class K, class V>
class THBPair
{
private:
    K mFirst;
    V mSecond;

public:
    THBPair();
    THBPair(K const& theFirst, V const& theSecond);
    THBPair(THBPair<K, V> const& src);
    THBPair<K, V>& operator=(THBPair<K, V> const& src);
    ~THBPair();
    K const& getKey() const;
    K const& first() const;
    K& getKey();
    K& first();
    V const& getValue() const;
    V const& second() const;
    V& getValue();
    V& second();
};

template <class K, class V>
THBPair<K, V>::THBPair()
    : mFirst(K()), mSecond(V())
{
}

template <class K, class V>
THBPair<K, V>::THBPair(K const& theFirst, V const& theSecond)
    : mFirst(theFirst), mSecond(theSecond)
{
}

template <class K, class V>
THBPair<K, V>::THBPair(THBPair<K, V> const& src)
    : mFirst(src.mFirst), mSecond(src.mSecond)
{
}

template <class K, class V>
THBPair<K, V>& THBPair<K, V>::operator=(THBPair<K, V> const& src)
{
    if (this != &src)
    {
        mFirst = src.mFirst;
        mSecond = src.mSecond;
    }
    return *this;
}

template <class K, class V>
THBPair<K, V>::~THBPair()
{
}

template <class K, class V>
inline K const& THBPair<K, V>::getKey() const
{
    return mFirst;
}

template <class K, class V>
inline K const& THBPair<K, V>::first() const
{
    return mFirst;
}

template <class K, class V>
inline K& THBPair<K, V>::getKey()
{
    return mFirst;
}

template <class K, class V>
inline K& THBPair<K, V>::first()
{
    return mFirst;
}

template <class K, class V>
inline V const& THBPair<K, V>::getValue() const
{
    return mSecond;
}

template <class K, class V>
inline V const& THBPair<K, V>::second() const
{
    return mSecond;
}

template <class K, class V>
inline V& THBPair<K, V>::getValue()
{
    return mSecond;
}

template <class K, class V>
inline V& THBPair<K, V>::second()
{
    return mSecond;
}

#endif
