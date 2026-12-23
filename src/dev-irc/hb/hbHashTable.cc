/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
/* asmtree-syms: _Znwj=0x0806a470 _Znaj=0x0806a498 _ZdlPv=0x0806a364 _ZdaPv=0x0806a4d4 _ZN10HBHashNodeC1Ev=0x0806b71a _ZN10HBHashNodeC1EiiPS_=0x0806b706 _ZN11HBHashTable4linkEP10HBHashNodeii=0x0806b730 _ZN11HBHashTable4initEj=0x0806b790 _ZN11HBHashTable6bucketEi=0x0806b868 _ZN11HBHashTable5clearEv=0x0806b890 _ZN11HBHashTable4growEj=0x0806b9bc _ZN11HBHashTable6insertEii=0x0806ba90 _ZN11HBHashTable4findEi=0x0806bb04 _ZN11HBHashTable10nextBucketEP10HBHashNode=0x0806bb8c _ZN11HBHashTable5firstEv=0x0806bbe8 */
struct HBHashNode {
    int key;
    int value;
    HBHashNode *next;
    HBHashNode();
    HBHashNode(int k, int v, HBHashNode *n);
};

class HBHashTable {
public:
    virtual unsigned hash(int key);
    virtual int keyKind();
    virtual int keyEqual(int a, int b);
    virtual void releaseKey(int *key);
    virtual void releaseValue(int *value);
    virtual void retainKey(int *key);
    virtual void retainValue(int *value);
    HBHashNode m_sentinel;
    HBHashNode *m_buckets;
    HBHashNode *m_cursor;
    unsigned m_size;
    unsigned m_mask;
    unsigned m_shrink;
    unsigned m_grow;
    unsigned m_count;
    HBHashNode *end() { return &m_sentinel; }
    HBHashNode *link(HBHashNode *bucket, int key, int value);
    void init(unsigned size);
    HBHashNode *bucket(int key);
    void clear();
    void grow(unsigned newSize);
    HBHashNode *insert(int key, int value);
    HBHashNode *find(int key);
    HBHashNode *nextBucket(HBHashNode *node);
    HBHashNode *first();
};

HBHashNode *HBHashTable::link(HBHashNode *bucket, int key, int value)
{
    if (bucket) {
        if (bucket->next == 0) {
            bucket->key = key;
            bucket->value = value;
            bucket->next = end();
        } else {
            HBHashNode *node = new HBHashNode(key, value, bucket->next);
            bucket->next = node;
            bucket = node;
        }
    }
    return bucket;
}

void HBHashTable::init(const unsigned size)
{
    m_mask = size - 1;
    m_size = size;
    m_shrink = size > 0x400 ? size >> 1 : 0;
    m_grow = size * 2;
    HBHashNode *buckets = new HBHashNode[m_size];
    m_buckets = buckets;
    HBHashNode *stop = buckets + m_size;
    for (HBHashNode *b = buckets; b < stop; b++)
        b->next = 0;
    m_count = 0;
}

HBHashNode *HBHashTable::bucket(int key)
{
    return m_buckets + (hash(key) & m_mask);
}

void HBHashTable::clear()
{
    if (m_buckets) {
        for (unsigned i = 0; i < m_size; i++) {
            HBHashNode *node = &m_buckets[i];
            if (node->next) {
                do {
                    releaseKey(&node->key);
                    releaseValue(&node->value);
                    HBHashNode *cur = node;
                    node = node->next;
                    if (cur != &m_buckets[i])
                        delete cur;
                } while (node != end());
            }
        }
        if (m_buckets)
            delete[] (char *)m_buckets;
        m_buckets = 0;
    }
}

void HBHashTable::grow(unsigned newSize)
{
    HBHashNode *old = m_buckets;
    if (old) {
        unsigned size = m_size;
        unsigned count = m_count;
        init(newSize);
        m_count = count;
        HBHashNode *stop = old + size;
        for (HBHashNode *b = old; b < stop; b++) {
            HBHashNode *next = b->next;
            if (next) {
                HBHashNode *node = b;
                do {
                    HBHashNode *dst = bucket(node->key);
                    if (dst->next == 0) {
                        dst->key = node->key;
                        dst->value = node->value;
                        dst->next = end();
                    } else {
                        dst->next = new HBHashNode(node->key, node->value, dst->next);
                    }
                    if (node != b)
                        delete[] (char *)node;
                    node = next;
                    next = next->next;
                } while (node != end());
            }
        }
        if (old)
            delete[] (char *)old;
    }
}

HBHashNode *HBHashTable::insert(int key, int value)
{
    HBHashNode *b = bucket(key);
    unsigned count = ++m_count;
    if (count == m_grow) {
        grow(count);
        b = bucket(key);
    }
    retainKey(&key);
    retainValue(&value);
    return link(b, key, value);
}

HBHashNode *HBHashTable::find(int key)
{
    HBHashNode *node = bucket(key);
    if (node->next == 0)
        return 0;
    m_sentinel.key = key;
    if (keyKind() == 3) {
        while (node->key != key) {
            node = node->next;
            if (node == end())
                return 0;
        }
    } else {
        while (!keyEqual(node->key, key)) {
            node = node->next;
            if (node == end())
                return 0;
        }
    }
    if (node != end())
        return node;
    return 0;
}

HBHashNode *HBHashTable::nextBucket(HBHashNode *node)
{
    if (node == 0 || m_buckets == 0)
        return 0;
    HBHashNode *next = node->next;
    if (next && next != end())
        return next;
    HBHashNode *stop = m_buckets + m_size;
    while (m_cursor < stop) {
        if (++m_cursor == stop)
            return 0;
        if (m_cursor->next)
            return m_cursor;
    }
    return 0;
}

HBHashNode *HBHashTable::first()
{
    HBHashNode *b = m_buckets;
    if (b == 0)
        return 0;
    m_cursor = b;
    if (b->next)
        return b;
    return nextBucket(b);
}
