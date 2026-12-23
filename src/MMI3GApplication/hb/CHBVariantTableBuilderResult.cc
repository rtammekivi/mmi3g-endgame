/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CHBVariantTableC1EP19CHBVariantTableDatai=0x08327d68 */
class CHBVariantTableData;

class CHBVariantTable {
public:
    CHBVariantTable(CHBVariantTableData *data, int isRetained);
    ~CHBVariantTable();

private:
    void *m_0[2];
};

CHBVariantTableData *createTableData(int columns, int rows) __asm__("FUN_0833391c");

class CHBVariantTableDataPtr {
public:
    CHBVariantTableDataPtr &operator=(CHBVariantTableData *data) __asm__("FUN_08f5b014");
    int isNull() const { return m_data == 0; }

private:
    CHBVariantTableData *m_data;
};

class CHBVariantTableBuilder {
public:
    CHBVariantTable table() __asm__("FUN_08f5af2c");
    bool create() __asm__("FUN_08f5b044");

private:
    CHBVariantTableData *release() __asm__("FUN_08f5af14");

    int m_0;
    int m_columns;
    int m_rows;
    CHBVariantTableDataPtr m_data;
};

CHBVariantTable CHBVariantTableBuilder::table()
{
    return CHBVariantTable(release(), 0);
}

bool CHBVariantTableBuilder::create()
{
    if (m_data.isNull()) {
        m_data = createTableData(m_columns, m_rows);
        if (m_data.isNull())
            return false;
    }
    return true;
}
