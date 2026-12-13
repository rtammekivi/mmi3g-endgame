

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
                mMilageNext = mOdo.ticks + mMilageStep;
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
