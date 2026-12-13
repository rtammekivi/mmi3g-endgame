

void CSensorPhalanx::ApplyCalib()
{
    int n = mNewCalib;
    if (n != 1)
        return;
    mNewCalib = 0;
    Trace(2, "New Calib Request is detected");
    Trace(2, "Reset SensorPhalanx with (%ld)", mCalibValue);
    m14 = -1;
    mCalib = 0;
    mWheel.Idle();
    mPol.Reset();
    mKalman.ResetAll(mCalibValue);
    m1c = mCalibValue;
    Trace(2, "New DiagCalib data %d", m1c);
    if (mCalibValue != 0) {
        m10 = 0;
        mCalib = 3;
    } else {
        m10 = 0;
        if (gSenCfg.mNoWheel == 2 || gSenCfg.mNoWheel == 3) {
            mCalib = 5;
        } else {
            mCalib = 0;
            m14 = 0;
            Trace(4, "CheckNewCalib: Data insufficient, Calibration necessary");
            goto run;
        }
    }
    m14 = n;
run:
    Run(1);
    PrintInfo();
    e14(mCalib);
    CalibChanged();
}

void CSenName::Put(const char *key, const char *val)
{
    if (((key == 0) | (val == 0)) != 0)
        return;
    if (strlen(key) > 30)
        return;
    int n = strlen(val);
    if (n > 100)
        return;
    int i;
    for (i = 0; key[i] != 0; i++)
        if (key[i] == '"')
            return;
    for (i = 0; val[i] != 0; i++)
        if (val[i] == '"')
            return;
    char buf[500];
    CmdParser p;
    char kbuf[31];
    char vbuf[101];
    int pos;
    int add;
    buf[0] = 0;
    pos = 0;
    p.init(mText, 0, 0);
    add = 1;
    while (p.m_ok != 0 && !p.atEnd()) {
        p.skipDelims();
        char *k = p.word(kbuf, 31);
        char *v = p.quoted(vbuf, 101);
        if (((k != 0) & (v != 0)) == 0)
            continue;
        if (strlen(k) == 0)
            continue;
        if (strIcmp(key, k) == 0) {
            if (n > 0)
                pos += snprintf(buf + pos, 500 - pos, "%s \"%s\" ", key, val);
            add = 0;
        } else {
            pos += snprintf(buf + pos, 500 - pos, "%s \"%s\" ", k, v);
        }
    }
    if (add != 0)
        if (n > 0)
            snprintf(buf + pos, 500 - pos, "%s \"%s\" ", key, val);
    Set(buf);
}

const char *CSensorPhalanx::Seb(const char *arg, int n)
{
    CmdParser p;
    char key[32];
    char val[100];
    char *v;
    if (arg != 0) {
        p.init(arg + 1, 0, 0);
        p.skipDelims();
        if (p.expect("MILAGE")) {
            if (p.expect("RESET")) {
                mMilage2 = mMilage;
            } else if (p.expect("TIMER")) {
                mMilageStep = p.longValue() * 100;
                mMilageNext = mTicks + mMilageStep;
            }
            snprintf(mText, 80, "DMILAGE=%d", mMilage - mMilage2);
            senPhalanx->Trace(1, "PPD#SEB:MILAGE %d", mMilage - mMilage2);
        } else if (p.expect("CLR")) {
            if (p.expect("ALL")) {
                mName.Set("");
            } else {
                char *k = p.word(key, 30);
                mName.Remove(k);
            }
            strcpy(mText, "OK");
        } else if (p.expect("ADD")) {
            char *k = p.word(key, 30);
            char *q = p.quoted(val, 100);
            mName.Add(k, q);
            strcpy(mText, "OK");
        } else if (p.expect("GET")) {
            char *k = p.word(key, 30);
            if (mName.Find(k, &v))
                snprintf(mText, 80, "SEB GET %s \"%s\"", k, v);
            else
                snprintf(mText, 80, "SEB GET %s", k);
        } else if (p.expect("PRINT")) {
            ReadConfig();
            strcpy(mText, "OK");
        } else if (p.expect("PLAN")) {
            long id = p.longValue();
            char *s = p.quoted(key, 100);
            const char *t = s ? s : "";
            senPhalanx->Trace(1, "PPD#SEB:PLAN %d \"%s\"", id, t);
            strcpy(mText, "OK");
        } else if (p.expect("EVENT")) {
            long id = p.longValue();
            char *s = p.quoted(key, 100);
            const char *t = s ? s : "";
            senPhalanx->Trace(1, "PPD#SEB:EVENT %d \"%s\"", id, t);
            strcpy(mText, "OK");
        } else {
            strcpy(mText, "Unknown subcommand");
        }
    }
    return mText;
}

void CSensorPhalanx::Gyro(const GyroIn *g)
{
    if (gSenCfg.mOdo == 0) {
        mTicks += (unsigned short)(g->time - mTick);
        mTick = g->time;
        int run = 0;
        if (gSenCfg.mNoWheel != 0) {
            mOdoCount++;
            mGpsWheel.time = g->time;
            if (gpsAge(&mGpsCheck)->Age() > 19999) {
                if (mGpsLost == 0) {
                    mGpsLost = 1;
                    Trace(2, "GPS virtual wheel stopped");
                    e27();
                }
            } else {
                CGpsCheck *c = &mGpsCheck;
                unsigned short t = c->m1c4;
                long d = c->m24c;
                if (t != mGpsTime) {
                    unsigned int dt = t - mGpsTime;
                    if (dt > 149) {
                        mGpsSpeed = 0;
                    } else {
                        mGpsSpeed = (d - mGpsDist) * 100 / (int)dt;
                        if (mGpsSpeed > 1800)
                            mGpsSpeed = 1800;
                        if (mGpsSpeed < -3600)
                            mGpsSpeed = -3600;
                    }
                    mGpsDist = mGpsCheck.m24c;
                    mGpsTime = t;
                }
                unsigned int dt = (unsigned short)g->time - t;
                if (dt <= 149) {
                    d += mGpsSpeed * (int)dt / 100;
                    if (d < 0)
                        d = 0;
                }
                if (d > 199)
                    mGpsWheel.ct[0] += d / 36;
            }
            if (mGpsLost == 0) {
                if (gpsAge(&mGpsCheck)->Age() > 2000) {
                    mGpsAge = gpsAge(&mGpsCheck)->Age() / 10;
                    e26((unsigned short)mGpsAge);
                } else if (mGpsAge != 0) {
                    mGpsAge = 0;
                    e26(0);
                }
            }
            wheelProcess(&mWheel, &mGpsWheel, &mData);
            mPol.Apply(&mData);
            mStill.Update(&mData);
            if (gpsAge(&mGpsCheck)->Age() > 10000)
                mKalman.RequestReset();
            GyroKalman *k = &mKalman;
            float a = mData.Dist();
            float b = mData.Turn();
            k->mDistAcc += a;
            k->mTurnAcc += b;
            k->mWheelMoves = 0;
            run = mGpsLost == 0;
        }
        mKalman.Gyro(g);
        Step(1, run);
    }
}

static inline short sabs(short v)
{
    short a;
    if (v < 0)
        a = -v;
    else
        a = v;
    return a;
}

void CSensorPhalanx::Tick(int force)
{
    mRec.count2++;
    if (!(fabsf(mDist) > gCfg878)) {
        if (fabsf(mTurnSum) < 10.0f && !mPol.BackChanged() && (unsigned short)(mTick - mRec.time) <= 200 &&
            force == 0)
            return;
    }
    mRec.dist = (int)mDist;
    mDist -= mRec.dist;
    mDistSum += sabs(mRec.dist);
    mMilage += sabs(mRec.dist);
    mRec.milage = mMilage;
    mRec.time = mTick;
    mRec.f[0] = -mTurnSum;
    mRec.heading = mKalman.HeadingDeg();
    float p = mKalman.mP[3][3];
    mRec.f[1] = p > 39.4784203f ? 360.0f : sqrtf(p) * 57.2957764f;
    mRec.f[2] = sqrtf(mKalman.mP[5][5]);
    mRec.f[3] = sqrtf(mKalman.mP[4][4]);
    mRec.speed = mSpeed;
    mRec.f[7] = m50c;
    mRec.f[5] = md08;
    mRec.f[6] = mLatAcc;
    mRec.f[4] = mKalman.mScaleSum;
    mRec.count++;
    mKalman.GetPosition(&mRec.pos[1], &mRec.pos[0]);
    mGpsCheck.Tick();
    e15(&mRec);
    mTurnSum = 0.0f;
    ApplyCalib();
}
