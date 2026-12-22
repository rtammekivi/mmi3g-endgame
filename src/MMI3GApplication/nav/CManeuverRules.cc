/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-regmove -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN13CManeuverRuleC1Ev=0x08295e00 _ZN16CManeuverRuleSetC1Ev=0x08295e2c _ZN14CManeuverRulesC1Ev=0x08295e94 _ZTV14CManeuverRules=0x0945c4f4 */
#pragma interface
#include "CRGRouteList.h"

class CManeuverRules;

typedef int (CManeuverRules::*RuleTest)(CRGRouteList *list, int index);

class CManeuverRule {
public:
    CManeuverRule();

    int m_index;
    int m_distance;
    RuleTest m_test;
};

class CManeuverRuleSet {
public:
    CManeuverRuleSet();

    CManeuverRule *at(int key) __asm__("FUN_08295e64");
    const CManeuverRule *find(int key) const __asm__("FUN_08296088");

    CManeuverRule m_rules[3];
};

class CManeuverRules {
public:
    CManeuverRules();
    virtual ~CManeuverRules();

    int key(int rule) __asm__("FUN_08295e1c");
    int isFound(int rule) __asm__("FUN_082960a0");

    CManeuverRuleSet m_rules;
};

extern const RuleTest firstRule __asm__("d_0945c520");
extern const RuleTest secondRule __asm__("d_0945c528");
extern const RuleTest thirdRule __asm__("d_0945c530");

CManeuverRule::CManeuverRule() : m_index(-1), m_distance(-1), m_test(0)
{
}

CManeuverRules::CManeuverRules()
{
    m_rules.at(key(0))->m_test = firstRule;
    m_rules.at(key(1))->m_test = secondRule;
    m_rules.at(key(2))->m_test = thirdRule;
}

int CManeuverRules::isFound(int rule)
{
    if (rule > 2)
        return 0;
    return m_rules.find(key(rule))->m_index != -1;
}
