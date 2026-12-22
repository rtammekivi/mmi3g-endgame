/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _ZN14CHBStringValueD1Ev=0x08077774 */
void operator delete(void *p) __asm__("FUN_0807e414");
void operator delete[](void *p) __asm__("FUN_0807e79c");

class CHashTable {
public:
    int seek(void *key) const __asm__("FUN_08c7bd40");
    int first() const __asm__("FUN_08c7bdbc");
    int next(int position) const __asm__("FUN_08c7bd84");
    void clear() __asm__("FUN_08c7bd04");
    int contains(void *key) const { return seek(key) != 0; }

    int m_0[19];
};

class CStringTable {
public:
    int first() const __asm__("FUN_08c7c3fc");
    int next(int position) const __asm__("FUN_08c7c3a0");
};

class CHBStringValue {
public:
    ~CHBStringValue();
};

class CFeatureNode;
class CConstituentNode;

struct SNodeRange {
    int m_first;
    int m_last;
};

CConstituentNode *&nodeEntry(CHashTable &table, CConstituentNode *const &key) __asm__("FUN_08e60a10");
CFeatureNode *&featureEntry(CHashTable &table, CFeatureNode *const &key) __asm__("FUN_08e65954");
char *&textEntry(CHashTable &table, int position) __asm__("FUN_08e67408");
CHBStringValue *&stringEntry(CStringTable &table, int position) __asm__("FUN_08e714cc");
SNodeRange &rangeEntry(CHashTable &table, CConstituentNode *const &key) __asm__("FUN_08e72cb0");

extern CHashTable nodeRanges __asm__("d_09d116f8");

int insertNode(CHashTable &table, CConstituentNode *const &key, CConstituentNode *const &value) __asm__("FUN_08e635d4");
CFeatureNode *findFeature(CHashTable &table, CFeatureNode *key) __asm__("FUN_08e6596c");
SNodeRange findNodeRange(CConstituentNode *key) __asm__("FUN_08e72ccc");

class CTextTable : public CHashTable {
public:
    void deleteTexts() __asm__("FUN_08e67420");

    int m_amount;
};

class CStringNames {
public:
    void deleteNames() __asm__("FUN_08e714e4");

private:
    CStringTable *m_table;
};

int insertNode(CHashTable &table, CConstituentNode *const &key, CConstituentNode *const &value)
{
    int isKnown = table.contains(key);
    nodeEntry(table, key) = value;
    return isKnown ^ 1;
}

CFeatureNode *findFeature(CHashTable &table, CFeatureNode *key)
{
    if (table.contains(key))
        return featureEntry(table, key);
    return 0;
}

SNodeRange findNodeRange(CConstituentNode *key)
{
    if (nodeRanges.contains(key))
        return rangeEntry(nodeRanges, key);
    SNodeRange none = {0, 0};
    return none;
}

void CTextTable::deleteTexts()
{
    for (int position = first(); position; position = next(position))
        delete[] textEntry(*this, position);
    clear();
    m_amount = 0;
}

void CStringNames::deleteNames()
{
    for (int position = m_table->first(); position; position = m_table->next(position))
        delete stringEntry(*m_table, position);
}
