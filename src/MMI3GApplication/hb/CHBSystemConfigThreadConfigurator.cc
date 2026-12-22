/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN25CHBThreadConfiguratorBaseC2Ev=0x08095f98 _ZTV33CHBSystemConfigThreadConfigurator=0x093d7754 _ZN33CHBSystemConfigThreadConfiguratorC1Ev=0x08092050 _Znwj=0x0807e738 memset=0x0804b7cc */
#pragma interface

extern "C" void *memset(void *memory, int value, unsigned size);
void *operator new(unsigned size);
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char threadConfiguratorFile[] __asm__("s_093d7770");

enum { NO_THREAD = 0x7fff };

struct CHBThreadBudget {
    CHBThreadBudget &operator=(const CHBThreadBudget &o) { m_0 = o.m_0; m_2 = o.m_2; return *this; }
    unsigned short m_0;
    unsigned short m_2;
};

struct CHBThreadSettings {
    CHBThreadSettings &operator=(const CHBThreadSettings &other)
    {
        m_priority = other.m_priority;
        m_stackSize = other.m_stackSize;
        m_8 = other.m_8;
        m_budget.m_0 = other.m_budget.m_0;
        m_budget.m_2 = other.m_budget.m_2;
        return *this;
    }

    int m_priority;
    int m_stackSize;
    int m_8;
    CHBThreadBudget m_budget;
};

struct CHBThreadConfiguration {
    unsigned short m_id;
    CHBThreadSettings m_settings;
};

struct CHBThreadConfigurationEntry {
    int m_used;
    CHBThreadSettings m_settings;
};

const char **hbThreadNames(unsigned *count) __asm__("FUN_080529e0");
const CHBThreadConfiguration *hbThreadConfiguration(const char *name) __asm__("FUN_080529f4");

class CHBThreadConfiguratorBase {
public:
    CHBThreadConfiguratorBase();
    virtual ~CHBThreadConfiguratorBase();
};

class CHBSystemConfigThreadConfigurator : public CHBThreadConfiguratorBase {
public:
    CHBSystemConfigThreadConfigurator();
    virtual ~CHBSystemConfigThreadConfigurator();
    int add(const char *name) __asm__("FUN_08092144");
    const CHBThreadSettings *settings(unsigned id) const __asm__("FUN_080921cc");

private:
    CHBThreadConfigurationEntry *m_entries;
    unsigned m_count;
};

CHBSystemConfigThreadConfigurator::CHBSystemConfigThreadConfigurator() : m_entries(0), m_count(0)
{
    hbThreadNames(&m_count);
    m_entries = (CHBThreadConfigurationEntry *)operator new(m_count * sizeof(CHBThreadConfigurationEntry));
    if (m_entries)
        memset(m_entries, 0, m_count * sizeof(CHBThreadConfigurationEntry));
}

int CHBSystemConfigThreadConfigurator::add(const char *name)
{
    int id = NO_THREAD;
    const CHBThreadConfiguration *configuration = hbThreadConfiguration(name);
    if (configuration) {
        id = configuration->m_id;
        CHBThreadConfigurationEntry *entries = m_entries;
        if (entries) {
            if ((unsigned)id >= m_count) {
                hbAssertFailed(81, threadConfiguratorFile);
                return id;
            }
            if (!entries[id].m_used) {
                CHBThreadConfigurationEntry *entry = &entries[configuration->m_id];
                entry->m_settings.m_priority = configuration->m_settings.m_priority;
                entry->m_settings.m_stackSize = configuration->m_settings.m_stackSize;
                entry->m_settings.m_8 = configuration->m_settings.m_8;
                entry->m_settings.m_budget.m_0 = configuration->m_settings.m_budget.m_0;
                entry->m_settings.m_budget.m_2 = configuration->m_settings.m_budget.m_2;
                entry->m_used = 1;
            }
        }
    }
    return id;
}

const CHBThreadSettings *CHBSystemConfigThreadConfigurator::settings(unsigned id) const
{
    const CHBThreadSettings *settings = 0;
    if (id != NO_THREAD) {
        const CHBThreadConfigurationEntry *entry;
        if (id >= m_count || !m_entries || !(entry = &m_entries[id])->m_used) {
            hbAssertFailed(109, threadConfiguratorFile);
            return settings;
        }
        settings = &entry->m_settings;
    }
    return settings;
}
