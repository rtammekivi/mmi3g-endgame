/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN14SotAcdCDConfigC1Ev=0x08f3cafc */
#include "SotAcdCDConfig.h"
#include "SotTrace.h"

extern SotAcdCDConfig *sotAcdCdConfig __asm__("d_09a5c2b4");
extern const char s_stateChanged[] __asm__("s_09925c58");
extern const char s_foreignCd[] __asm__("s_09925c90");

int lockConfig() __asm__("FUN_08e88dc8");
int unlockConfig() __asm__("FUN_08e88de0");
int cdInsertState() __asm__("FUN_08e8be80");

SotAcdCDConfig::SotAcdCDConfig()
    : m_isReady(0), m_isForeign(0), m_isInserted(0), m_count(0), m_insertions(0), m_state(0), m_files(0),
      m_isNew(0), m_isForeignCd(0)
{
    lockConfig();
    sotAcdCdConfig = this;
    unlockConfig();
}

int SotAcdCDConfig::update()
{
    int result = 0;
    int state = cdInsertState();
    if (state != m_state) {
        sotTrace(&sotDebug, s_stateChanged, m_state, state);
        m_isForeignCd = 0;
        switch (state) {
        case ForeignCd:
            sotTrace(&sotDebug, s_foreignCd);
            m_isForeignCd = 1;
            m_isForeign = 1;
            break;
        case NavigationCd:
            if (configure()) {
                m_isReady = 1;
                m_isInserted = 1;
                if (isNew()) {
                    result = 1;
                    m_insertions++;
                }
            } else {
                m_isReady = 0;
            }
            break;
        default:
            m_isReady = 0;
            m_isForeign = 0;
            break;
        }
        m_state = state;
    }
    return result;
}

int SotAcdCDConfig::hasFiles() const
{
    int result = 0;
    for (unsigned char i = 0; i < count(); i++) {
        if (file(i)->isPresent()) {
            result = 1;
            break;
        }
    }
    return result;
}
