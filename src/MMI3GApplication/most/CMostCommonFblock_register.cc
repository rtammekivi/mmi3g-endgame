/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CMostCommonFblock;

class CMostProperty {
public:
    void setFblock(CMostCommonFblock *fblock) __asm__("FUN_08186e9c");
    unsigned short functionId() const __asm__("FUN_08186e88");
};

template <int SIZE> class TMostFunction : public CMostProperty {
    char m_0[SIZE];
};

class CMostPropertyMap {
public:
    int find(const unsigned short &functionId) const __asm__("FUN_081abe88");
    int remove(const unsigned short &functionId) __asm__("FUN_081abf60");
    void insert(const unsigned short &functionId, CMostProperty *const &property) __asm__("FUN_081ac20c");

private:
    int m_0[15];
};

class CMostCommonFblock {
public:
    void registerFunctions() __asm__("FUN_08e44724");

private:
    int m_0[8];
    CMostPropertyMap m_properties;
    TMostFunction<540> m_function1;
    TMostFunction<548> m_function2;
    TMostFunction<456> m_function3;
    TMostFunction<496> m_function4;
    TMostFunction<548> m_function5;
    TMostFunction<456> m_function6;
    TMostFunction<596> m_function7;
    TMostFunction<504> m_function8;
    TMostFunction<596> m_function9;
    TMostFunction<504> m_function10;
    TMostFunction<540> m_function11;
};

void CMostCommonFblock::registerFunctions()
{
    m_function1.setFblock(this);
    m_function2.setFblock(this);
    m_function3.setFblock(this);
    m_function4.setFblock(this);
    m_function5.setFblock(this);
    m_function6.setFblock(this);
    m_function7.setFblock(this);
    m_function8.setFblock(this);
    m_function9.setFblock(this);
    m_function10.setFblock(this);
    m_function11.setFblock(this);
    unsigned short id = 0;
    id = m_function1.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_function1);
    id = m_function2.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_function2);
    id = m_function3.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_function3);
    id = m_function4.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_function4);
    id = m_function5.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_function5);
    id = m_function6.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_function6);
    id = m_function7.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_function7);
    id = m_function8.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_function8);
    id = m_function9.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_function9);
    id = m_function10.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_function10);
    id = m_function11.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_function11);
}
