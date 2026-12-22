/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _ZN8CTypeRowC1EPKjPK10CTypeTable=0x08e7637c */
class CHBString;

class CTypeTable {
public:
    void close(int amount) __asm__("FUN_08e7652c");
    void set(int column, int row) __asm__("FUN_08e764c0");
    unsigned *getRow(int row) const __asm__("FUN_08e765e8");
    int getWordsPerRow() const __asm__("FUN_08e76628");
};

struct CTypeRow {
    CTypeRow(const unsigned *bits, const CTypeTable *table);
    const unsigned *getBits() const __asm__("FUN_08e7638e");
    int isEqual(const CTypeRow &other) const __asm__("FUN_08e763a0");

    const unsigned *m_bits;
    const CTypeTable *m_table;
};

class CTypeNumbers {
public:
    int seek(const CHBString *name) const __asm__("FUN_08c7bd40");
    int count() const __asm__("FUN_08c7bdf6");
    int first() const __asm__("FUN_08c7bdbc");
    int next(int position) const __asm__("FUN_08c7bd84");
    int &operator[](const CHBString *const &name) __asm__("FUN_08e75ddc");
    int &valueAt(int position) __asm__("FUN_08e75f54");
    const CHBString *nameAt(int position) const __asm__("FUN_08e75f6c");
    int contains(const CHBString *name) const { return seek(name) != 0; }
};

class CTypeNames {
public:
    const CHBString *&operator[](const CTypeRow &row) __asm__("FUN_08e76058");
};

class CTypeHierarchy {
public:
    int add(const CHBString *name) __asm__("FUN_08e75df4");
    void close() __asm__("FUN_08e761b8");

private:
    int m_limit;
    int m_amount;
    int m_isClosed;
    CTypeNumbers *m_numbers;
    CTypeTable *m_table;
    int m_20;
    CTypeNames *m_names;
};

int CTypeHierarchy::add(const CHBString *name)
{
    if (m_numbers->contains(name))
        return (*m_numbers)[name];
    if (m_numbers->count() == m_limit)
        return -1;
    int number = m_amount;
    m_table->set(number, number);
    (*m_numbers)[name] = number;
    m_amount++;
    return number;
}

void CTypeHierarchy::close()
{
    if (!m_isClosed) {
        m_table->close(m_amount);
        for (int position = m_numbers->first(); position; position = m_numbers->next(position)) {
            CTypeRow row(m_table->getRow(m_numbers->valueAt(position)), m_table);
            (*m_names)[row] = m_numbers->nameAt(position);
        }
        m_isClosed = 1;
    }
}

int CTypeRow::isEqual(const CTypeRow &other) const
{
    if (!m_table || !m_bits)
        return 0;
    const unsigned *first = m_bits + m_table->getWordsPerRow() - 1;
    const unsigned *second = other.getBits() + m_table->getWordsPerRow() - 1;
    while (first >= m_bits) {
        if (*first != *second)
            return 0;
        first--;
        second--;
    }
    return 1;
}
