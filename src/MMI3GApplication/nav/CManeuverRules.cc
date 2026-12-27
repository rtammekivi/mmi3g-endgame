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
    int check(int rule, CRGRouteList *list, int index) __asm__("FUN_08295fec");
    int isFound(int rule) __asm__("FUN_082960a0");
    int isPassed(CRGRouteList *list, int index) __asm__("FUN_082960dc");

    CManeuverRuleSet m_rules;

private:
    int call(const RuleTest &test, CRGRouteList *list, int index);
};

struct SRuleTestParts {
    int m_function;
    int m_delta;
};

typedef int (*RuleFunction)(char *rules, CRGRouteList *list, int index);

extern const RuleTest firstRule __asm__("d_0945c520");
extern const RuleTest secondRule __asm__("d_0945c528");
extern const RuleTest thirdRule __asm__("d_0945c530");

int distanceTo(CRGRouteList *list, int index) __asm__("FUN_0829899c");

CManeuverRule::CManeuverRule() : m_index(-1), m_distance(-1), m_test(0)
{
}

CManeuverRules::CManeuverRules()
{
    m_rules.at(key(0))->m_test = firstRule;
    m_rules.at(key(1))->m_test = secondRule;
    m_rules.at(key(2))->m_test = thirdRule;
}

inline int CManeuverRules::call(const RuleTest &test, CRGRouteList *list, int index)
{
    const SRuleTestParts parts = *(const SRuleTestParts *)&test;
    return ((parts.m_function & 1)
                ? *(RuleFunction *)(*(int *)((char *)this + parts.m_delta) + parts.m_function - 1)
                : (RuleFunction)parts.m_function)((char *)this + parts.m_delta, list, index);
}

int CManeuverRules::check(int rule, CRGRouteList *list, int index)
{
    int isPassed = 0;
    if (rule <= 2) {
        int position = key(rule);
        if (call(m_rules.at(position)->m_test, list, index)) {
            m_rules.at(position)->m_index = index;
            m_rules.at(position)->m_distance = distanceTo(list, index);
            isPassed = 1;
        }
    }
    return isPassed;
}

int CManeuverRules::isFound(int rule)
{
    if (rule > 2)
        return 0;
    return m_rules.find(key(rule))->m_index != -1;
}

int isBlocked(CRGRouteList *list, int index) __asm__("FUN_0829756c");
int roadClass(CRGRouteList *list, int index) __asm__("FUN_08298804");

int CManeuverRules::isPassed(CRGRouteList *list, int index)
{
    int result = 1;
    if (!list->isEnd(index) && isFound(0)) {
        if (index == m_rules.at(key(0))->m_index) {
            result = 0;
        } else {
            int count = 0;
            index--;
            while (index >= 0 && !list->isEnd(index) && count <= 59) {
                if (isBlocked(list, index))
                    break;
                if (roadClass(list, index) != 5 || index <= m_rules.at(key(0))->m_index || list->isRoadFlag100(index)) {
                    result = !list->isRoadFlag100(index);
                    break;
                }
                index--;
                count++;
            }
        }
    }
    return result;
}
