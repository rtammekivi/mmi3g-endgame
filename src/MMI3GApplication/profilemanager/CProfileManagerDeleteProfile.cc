/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CHBVariantC1Ev=0x08328cc4 _ZN10CHBVariantD1Ev=0x08305d40 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CProfileManagerCommand.h"

extern const CHBTraceInfo tracePerformCommand __asm__("d_09d0009c");
extern const char s_0968f8e0[];
extern const char s_0968f900[];
extern const char s_0968f918[];
extern const char s_0968f938[];
extern const char s_0968f94c[];
extern const char s_0968f96c[];
extern const char s_0968f980[];
extern const char s_0968f990[];
extern const char s_0968f9a8[];

class CHBIntList {
public:
    int count() const { return m_count; }
    const int &operator[](int index) const __asm__("FUN_080d3950");

private:
    int m_count;
};

unsigned profileIdOfDevice(int device) __asm__("FUN_0888f170");

class CProfileManagerDeleteProfile : public CProfileManagerTransactionCommand {
public:
    virtual void performCommand() __asm__("FUN_0889ed70");

private:
    const CHBIntList *m_profiles;
    int m_homeProfile;
};

void CProfileManagerDeleteProfile::performCommand()
{
    CHBTrace trace(&tracePerformCommand);
    if (m_transaction == 0 && m_profiles != 0) {
        m_transaction = m_dms->createTransaction(this, 0);
        if (m_transaction != 0) {
            CHBVariant argument;
            for (int i = 0; i < m_profiles->count(); i++) {
                int profile = (*m_profiles)[i];
                if (m_homeProfile == profile) {
                    unsigned profileId = profileIdOfDevice(profile);
                    CHBVariant source;
                    source = profileId;
                    m_transaction->addStatement(s_0968f8e0, 0, &source);
                    m_transaction->addStatement(s_0968f900, 2, &source);
                    m_transaction->addStatement(s_0968f918, 0, 0);
                    m_transaction->addStatement(s_0968f938, 2, &source);
                    m_transaction->addStatement(s_0968f94c, 0, 0);
                }
                if (profile == 0) {
                    m_transaction->addStatement(s_0968f96c, 0, &argument);
                    fillWindowPerson(m_transaction, m_handler->region());
                } else {
                    argument = profileIdOfDevice(profile);
                    m_transaction->addStatement(s_0968f980, 0, &argument);
                }
            }
            m_transaction->execute();
        } else {
            trace.info(s_0968f990);
            m_handler->ansDeleteProfile(0);
        }
    } else {
        trace.info(s_0968f9a8);
        m_handler->ansDeleteProfile(0);
    }
}
