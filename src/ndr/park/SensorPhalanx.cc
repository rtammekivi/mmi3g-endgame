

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
