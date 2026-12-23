/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN11CFeatureRefC1EP12CFeatureNode=0x08e5ac24 _ZN11CFeatureRefC1ERKS_=0x08e5e69c _ZN11CFeatureRefD1Ev=0x08e5a73c _ZN14CFeatureResultD1Ev=0x08e73800 */
#include "CBasicType.h"

CFeatureRef intersectTypes(const CFeatureRef &other) __asm__("FUN_08e749a8");
bool isSameType(const CFeatureRef &left, const CFeatureRef &right) __asm__("FUN_08e711c8");

CFeatureRef CBasicType::unifyReversed(const CFeatureRef &other, CConstituentNode *left, CConstituentNode *right)
{
    unificationRight = right;
    unificationLeft = left;
    return other->unify(CFeatureRef(this), left, right);
}

CFeatureRef CBasicType::unifyTop()
{
    return unify(CFufEnvironment::instance()->getTopType(), unificationRight, unificationLeft);
}

CFeatureRef CBasicType::unifyTopLeft()
{
    return unify(CFufEnvironment::instance()->getTopType(), unificationRight, unificationLeft);
}

CFeatureRef CBasicType::unifyTopRight()
{
    return unify(CFufEnvironment::instance()->getTopType(), unificationRight, unificationLeft);
}

CFeatureRef CBasicType::combineWith(const CFeatureRef &other)
{
    return combine(makeResult(other));
}

CFeatureRef CBasicType::unifyNormal(const CFeatureRef &other)
{
    return other->unify(CFufEnvironment::instance()->getTopType(), unificationLeft, unificationRight);
}

CFeatureRef CBasicType::unifySpecial(const CFeatureRef &other)
{
    return other->unify(CFufEnvironment::instance()->getTopType(), unificationLeft, unificationRight);
}

CFeatureRef CBasicType::unifyQuoted(const CFeatureRef &other)
{
    return other->unify(CFufEnvironment::instance()->getTopType(), unificationLeft, unificationRight);
}

CFeatureRef CBasicType::freeze()
{
    if (bottomTypeName == m_key)
        return CFeatureRef(this);
    return CFufEnvironment::instance()->getBasicType(1);
}

CFeatureRef CBasicType::intersectNormal(const CFeatureRef &other)
{
    const CHBString *common = m_key == other->getKey() ? m_key : bottomTypeName;
    if (m_key == common)
        return CFeatureRef(this);
    return intersectTypes(other);
}

CHBString CBasicType::describeAny() const
{
    return *anyTypeName;
}

CHBString CBasicType::describe() const
{
    return *m_key;
}

bool isSameType(const CFeatureRef &left, const CFeatureRef &right)
{
    return left->getKey() == right->getKey();
}
