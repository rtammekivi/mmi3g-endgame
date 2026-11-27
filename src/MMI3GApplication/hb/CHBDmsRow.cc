/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN10CHBVariantC1Ev=0x08328cc4 _ZN10CHBVariantD1Ev=0x08305d40 _ZN12CHBDmsClientC1ERK9CHBString=0x08f5b980 _Znwj=0x0807e738 */
#include "CHBString.h"

class CHBVariant {
public:
    CHBVariant();
    ~CHBVariant();

private:
    char m_0[8];
};

class CHBDmsColumns {
public:
    virtual void vf0();
    virtual void vf1();
    virtual int find(int column, int start);
};

class CHBVariantList {
public:
    int get(unsigned index, CHBVariant &value) const __asm__("FUN_08328100");
};

class CHBVariantListPtr {
public:
    CHBVariantList *operator->() const __asm__("FUN_0831a880");

private:
    CHBVariantList *m_list;
};

class CHBDmsValues {
public:
    CHBVariant at(int index) const __asm__("FUN_0831a890");

private:
    int m_0;
    CHBVariantListPtr m_list;
};

class CHBDmsRow {
public:
    CHBVariant get(int column) const __asm__("FUN_08f5b5a8");

private:
    CHBDmsColumns *m_columns;
    CHBDmsValues m_values;
};

class CHBDmsFacadeBase {
    char m_0[16];
};

class CHBDmsFacade {
    int m_0;
};

class CHBDmsClient : public CHBDmsFacadeBase, public CHBDmsFacade {
public:
    CHBDmsClient(const CHBString &name);

    char m_14[104 - 20];
    int m_refs;
    char m_6c[184 - 108];
};

void *operator new(unsigned size) throw();
CHBDmsClient *hbDmsLookupClient(const char *name) __asm__("FUN_08f608c4");
void hbDmsRegisterClient(CHBDmsClient *client, const char *name) __asm__("FUN_08f60c48");

CHBDmsClient *hbDmsFindClient(const CHBString &name) __asm__("FUN_08f5ba48");
CHBDmsFacade *hbDmsFacade(const CHBString &name) __asm__("FUN_08f5b488");

CHBDmsFacade *hbDmsFacade(const CHBString &name)
{
    return hbDmsFindClient(name.c_str());
}

CHBVariant CHBDmsRow::get(int column) const
{
    if (m_columns == 0)
        return CHBVariant();
    int index = m_columns->find(column, 0);
    if (index >= 0)
        return m_values.at(index);
    return CHBVariant();
}

CHBVariant CHBDmsValues::at(int index) const
{
    CHBVariant value;
    m_list->get(index, value);
    return value;
}

CHBDmsClient *hbDmsFindClient(const CHBString &name)
{
    CHBDmsClient *client = hbDmsLookupClient(name.c_str());
    if (client == 0) {
        client = new CHBDmsClient(name);
        hbDmsRegisterClient(client, name.c_str());
    }
    client->m_refs++;
    return client;
}
