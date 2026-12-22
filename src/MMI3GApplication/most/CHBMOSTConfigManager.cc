/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN20CHBMOSTConfigManagerC1Ev=0x08c590d4 _ZN16CHBLogFuncConfigC1Ejijjjijijijijijijjji=0x08c6d1f4 _ZN16CHBLogFuncConfigC1ERKS_=0x08c6d298 _ZN16CHBLogFuncConfigD1Ev=0x08c6d264 */
#include "CHBMOSTConfigManager.h"

class CHBMOSTConfigManagerInstance {
public:
    void set(CHBMOSTConfigManager *const &manager) __asm__("FUN_08063b48");
    CHBMOSTConfigManager *get() const { return value(m_key); }

private:
    static CHBMOSTConfigManager *&value(int key) __asm__("FUN_08080f34");

    int m_0[3];
    int m_key;
};

int isManager(CHBMOSTConfigManager *manager, const CHBMOSTConfigManagerInstance &instance) __asm__("FUN_08c58fc0");
void hbFatal(int line, const char *file, const char *text) __asm__("FUN_0807eebc");

extern CHBMOSTConfigManagerInstance managerInstance __asm__("d_09d0a818");
extern const char fileName[] __asm__("s_09801c24");
extern const char msgNotAccessible[] __asm__("s_09801c40");

CHBMOSTConfigManager *CHBMOSTConfigManager::instance()
{
    if (isManager(0, managerInstance)) {
        managerInstance.set(new CHBMOSTConfigManager);
        if (isManager(0, managerInstance))
            hbFatal(55, fileName, msgNotAccessible);
    }
    return managerInstance.get();
}

int CHBMOSTConfigs::lowerBound(const CHBLogFuncConfig *config, const CHBMOSTConfigs *configs,
    const CHBMOSTConfigCompare *compare)
{
    int first = 0;
    int count = configs->m_count;
    while (count > 0) {
        int half = count / 2;
        int middle = first + half;
        if (compare->isLess(config, configs->at(middle))) {
            first = middle + 1;
            count = count - half - 1;
        } else {
            count = half;
        }
    }
    return first;
}

int CHBMOSTConfigs::find(const CHBLogFuncConfig *config) const
{
    int index = lowerBound(config, this, &m_compare);
    if (index >= m_count || m_compare.compare(at(index), config))
        index = -1;
    return index;
}

CHBLogFuncConfig *CHBMOSTConfigManager::config(unsigned notificationTimeout, int maxNotifications, unsigned timeout,
    unsigned methodTimeout, unsigned timeout40, int retries40, unsigned timeout41, int retries41, unsigned timeout42,
    int retries42, unsigned timeout7, int retries7, unsigned timeout6, int retries6, unsigned busyTimeout,
    int maxBusyRetries, unsigned p68, unsigned p72, unsigned retryTimeout, int maxRetries)
{
    int index;
    {
        CHBLogFuncConfig key(notificationTimeout, maxNotifications, timeout, methodTimeout, timeout40, retries40,
            timeout41, retries41, timeout42, retries42, timeout7, retries7, timeout6, retries6, busyTimeout,
            maxBusyRetries, p68, p72, retryTimeout, maxRetries);
        index = m_configs.find(&key);
    }
    if (index >= 0) {
        m_configs.at(index)->m_references++;
        return m_configs.at(index);
    }
    CHBLogFuncConfig *config = new CHBLogFuncConfig(notificationTimeout, maxNotifications, timeout, methodTimeout, timeout40,
        retries40, timeout41, retries41, timeout42, retries42, timeout7, retries7, timeout6, retries6, busyTimeout,
        maxBusyRetries, p68, p72, retryTimeout, maxRetries);
    m_configs.insert(config);
    index = m_configs.find(config);
    m_configs.at(index)->m_references++;
    return m_configs.at(index);
}

CHBLogFuncConfig *CHBMOSTConfigManager::defaultConfig(int processing)
{
    if (processing)
        return config(mostConfiguration()->notificationTimeout(), mostConfiguration()->maxNotifications(),
            mostConfiguration()->timeout(), mostConfiguration()->methodTimeout(), mostConfiguration()->timeout40(),
            mostConfiguration()->retries40(), mostConfiguration()->timeout41(), mostConfiguration()->retries41(),
            mostConfiguration()->timeout42(), mostConfiguration()->retries42(), 0, 0, 0, 0,
            mostConfiguration()->busyTimeout(), mostConfiguration()->maxBusyRetries(),
            mostConfiguration()->processingTimeout(), mostConfiguration()->processingMessageTimeout(),
            mostConfiguration()->retryTimeout(), mostConfiguration()->maxRetries());
    return config(mostConfiguration()->notificationTimeout(), mostConfiguration()->maxNotifications(),
            mostConfiguration()->timeout(), mostConfiguration()->methodTimeout(), mostConfiguration()->timeout40(),
            mostConfiguration()->retries40(), mostConfiguration()->timeout41(), mostConfiguration()->retries41(),
            mostConfiguration()->timeout42(), mostConfiguration()->retries42(), 0, 0, 0, 0,
            mostConfiguration()->busyTimeout(), mostConfiguration()->maxBusyRetries(), 0, 0,
            mostConfiguration()->retryTimeout(), mostConfiguration()->maxRetries());
}

void CHBMOSTConfigManager::change(CHBLogFuncConfig *config, CHBLogFuncConfig *&current)
{
    int index = m_configs.find(current);
    if (index >= 0) {
        m_configs.at(index)->m_references--;
        if (m_configs.at(index)->m_references <= 0) {
            CHBLogFuncConfig *unused = m_configs.at(index);
            m_configs.remove(index, index);
            delete unused;
        }
    }
    index = m_configs.find(config);
    if (index >= 0) {
        m_configs.at(index)->m_references++;
        current = m_configs.at(index);
    } else {
        config->m_references++;
        CHBLogFuncConfig *copy = new CHBLogFuncConfig(*config);
        m_configs.insert(copy);
        current = copy;
    }
}

void CHBMOSTConfigManager::release(CHBLogFuncConfig *config)
{
    if (config) {
        int index = m_configs.find(config);
        if (index >= 0) {
            m_configs.at(index)->m_references--;
            if (m_configs.at(index)->m_references <= 0) {
                CHBLogFuncConfig *unused = m_configs.at(index);
                m_configs.remove(index, index);
                delete unused;
                if (m_configs.count() == 0)
                    delete managerInstance.get();
            }
        }
    }
}
