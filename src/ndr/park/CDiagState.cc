CValue &opAbs(CIOSObject *self, CArgList *args) __asm__("FUN_080889a8");
CValue &opAbs(CIOSObject *self, CArgList *args)
{
    CValue &r = self->value(-1);
    switch (r.type()) {
    case 1:
    case 4:
    case 6:
        if (r.asInt() < 0)
            r.assignInt(-r.asInt());
        break;
    case 2:
    case 3:
    case 5:
    case 8:
        break;
    case 7:
        if (r.asFloat() < 0.0f)
            r.assignFloat(-r.asFloat());
        break;
    }
    return r;
}

int CDiagState::check(const CValue &cv)
{
    CValue &v = (CValue &)cv;
    int old = mState;
    if (v.type() == 3) {
        if (mDelay > 0) {
            mNext = v.boolValue();
            enable(mNext);
        } else {
            mState = v.boolValue();
        }
    } else {
        switch (mLevel) {
        case 1:
            if (mDelay > 0) {
                mNext = v.equals(mOk);
                enable(mNext);
            } else {
                mState = v.equals(mOk);
            }
            break;
        case 2:
            if (mDelay > 0) {
                mNext = v.greater(mOk);
                enable(mNext);
            } else {
                mState = v.greater(mOk);
            }
            break;
        case 3:
            if (mDelay > 0) {
                if (old != 0)
                    mNext = v.equals(mFail);
                else
                    mNext = v.equals(mOk);
                enable(mNext);
            } else if (old != 0) {
                mState = v.equals(mFail);
            } else {
                mState = v.equals(mOk);
            }
            break;
        case 4:
            if (mDelay > 0) {
                if (mFail.greater(v) && v.greater(mOk))
                    mNext = 1;
                else
                    mNext = 0;
                enable(mNext);
            } else {
                if (mFail.greater(v) && v.greater(mOk))
                    mState = 1;
                else
                    mState = 0;
            }
            break;
        }
    }
    if (old != mState)
        return 1;
    return value(-1).type() == 0;
}

void COperator::notify(CIOSObject *src, int arg)
{
    mStack.clear();
    {
        CValue one(1L);
        update(one, -1);
    }
    for (int i = 0; i < mArgs.count(); i++) {
        CIOSObject *o = mArgs.objAt(i);
        if (o == this) {
            int op = mArgs.keyAt(i);
            int m = mode();
            if (m == 1)
                update(evaluate(op, &mStack), -1);
            else if (m == 2)
                update2(evaluate(op, &mStack), -1);
            mStack.clear();
        } else {
            mStack.add(o->id(), o);
        }
    }
    notifyListeners();
}
