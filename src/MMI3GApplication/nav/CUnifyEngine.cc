/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CUnifyStateGuardC1EP8CFeature=0x08e5dbf8 _ZN16CUnifyStateGuardD1Ev=0x08e5dc1c _ZN19CConstraintIteratorC1ERK14CConstraintSet=0x08e5dc9c _ZN12CUnifyResultC1EP8CFeatureP14CUnifyFeaturesPi=0x08e5dce0 _ZN12CUnifyResultD1Ev=0x08e5dcfc _ZN21CConstituentTraversorC1EP14CConstraintSetP14CUnifyFeatures=0x08e60620 _ZN21CConstituentTraversorD1Ev=0x08e5f544 _ZN12CUnifyEngineC1Ev=0x08e5dd2c */
#pragma interface

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char engineFile[] __asm__("s_0986d70c");

class CFeature;
class CConstraint;

class CConstraint {
public:
    virtual ~CConstraint();
    virtual int handle2();
    virtual int apply(CFeature *state);
};

class CConstraintSet {
public:
    virtual ~CConstraintSet();
    virtual int handle2();
    virtual int handle3();
    virtual int handle4();
    virtual int kind();
};

class CUnifyFeatures {
public:
    int m_0[25];
    int m_steps;
};

class CConstraintIterator {
public:
    CConstraintIterator(const CConstraintSet &constraints);
    int isAtEnd() const __asm__("FUN_08e5dcc6");
    CConstraint *current() const __asm__("FUN_08e5dd98");
    void next() __asm__("FUN_08e5dcb2");

private:
    const int *m_count;
    int m_index;
};

int CConstraintIterator::isAtEnd() const
{
    int count = *m_count;
    return m_index == count;
}

class CUnifyStateGuard {
public:
    CUnifyStateGuard(CFeature *state);
    ~CUnifyStateGuard();

private:
    int m_0[2];
};

class CUnifyResult {
public:
    CUnifyResult(CFeature *state, CUnifyFeatures *features, int *result);
    ~CUnifyResult();

private:
    int m_0[3];
};

class CConstituent {
public:
    CConstraintSet *constraints() __asm__("FUN_08e5dc50");
};

class CConstituentTraversor {
public:
    CConstituentTraversor(CConstraintSet *constraints, CUnifyFeatures *features);
    ~CConstituentTraversor();
    CConstituent *current() __asm__("FUN_08e5dc84");
    int advance() __asm__("FUN_08e606f4");
    int backtrack() __asm__("FUN_08e5fba8");
    void cancel() __asm__("FUN_08e5f10c");

private:
    int m_0[21];
};

class CUnifyLimits {
public:
    static CUnifyLimits *instance() __asm__("FUN_08e72610");
    unsigned maxSteps() __asm__("FUN_08e5dbd4");
};

class CUnifyStatistics {
public:
    static CUnifyStatistics *instance() __asm__("FUN_08e75d9c");
    void reset() __asm__("FUN_08e75bcc");

    int m_0[7];
    int m_lookups;
    int m_unifications;
};

CConstraintSet *constraintsOf(CFeature *state) __asm__("FUN_08e5b098");
void addKind(CFeature *state, int kind) __asm__("FUN_08e5e6e8");

class CUnifyEngine {
public:
    CUnifyEngine();
    int run(CFeature *state, CUnifyFeatures *features) __asm__("FUN_08e5de88");
    int steps() const __asm__("FUN_08e5dd42");
    int failures() const __asm__("FUN_08e5dd52");

private:
    int apply(CConstraintSet *constraints) __asm__("FUN_08e5ddb8");

    CFeature *m_state;
    unsigned m_steps;
    int m_failures;
};

int CUnifyEngine::apply(CConstraintSet *constraints)
{
    if (!constraints)
        hbAssertFailed(108, engineFile);
    if (!m_state)
        hbAssertFailed(109, engineFile);
    m_steps++;
    int ok = 1;
    {
        CUnifyStateGuard guard(m_state);
        CConstraintIterator iterator(*constraints);
        while (!iterator.isAtEnd() && ok) {
            ok = iterator.current()->apply(m_state);
            iterator.next();
        }
    }
    addKind(m_state, constraints->kind());
    if (!ok)
        m_failures++;
    return ok;
}

int CUnifyEngine::run(CFeature *state, CUnifyFeatures *features)
{
    m_state = state;
    CUnifyStateGuard guard(state);
    int result = 0;
    CUnifyResult output(m_state, features, &result);
    m_steps = 0;
    {
        CConstituentTraversor traversor(constraintsOf(m_state), features);
        while (!result && m_steps < CUnifyLimits::instance()->maxSteps()) {
            if (apply(traversor.current()->constraints()))
                result = traversor.advance();
            else
                result = traversor.backtrack();
        }
        if (!result)
            traversor.cancel();
    }
    return result == 1;
}

class CUnifyRun {
public:
    int unify(CUnifyFeatures *features) __asm__("FUN_08e5dab0");

private:
    void prepare() __asm__("FUN_08e6f478");
    int size() __asm__("FUN_08e5d9a8");

    int m_0[19];
    int m_steps;
    int m_failures;
    int m_lookups;
    int m_unifications;
    int m_limit;
    int m_sizeBefore;
    int m_sizeAfter;
};

int CUnifyRun::unify(CUnifyFeatures *features)
{
    prepare();
    CUnifyStatistics::instance()->reset();
    m_limit = features->m_steps;
    m_sizeBefore = size();
    CUnifyEngine engine;
    int ok = engine.run((CFeature *)this, features);
    m_steps = engine.steps();
    m_failures = engine.failures();
    m_lookups = CUnifyStatistics::instance()->m_lookups;
    m_unifications = CUnifyStatistics::instance()->m_unifications;
    m_sizeAfter = size();
    return ok;
}
