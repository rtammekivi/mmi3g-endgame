/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tuner.app.sdars;

import de.audi.atip.hmi.model.ModelGroup;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.tuner.app.AbstractTuner;
import de.audi.tghu.tuner.app.TunerConfiguration;
import de.audi.tghu.tuner.app.TunerStatus;
import de.audi.tghu.tuner.app.sdars.SDARSTuner;
import de.audi.atip.hmi.modelaccess.HMIModelApp;

public class SDARSAdvisoryHandler
implements TimerListener {
    public static final int ADVISORY_NONE = 0;
    public static final int ADVISORY_UPDATE_CH = 1;
    public static final int ADVISORY_NOT_SUBSCRIBED = 2;
    public static final int ADVISORY_CH_NOT_SUBSCRIBED = 3;
    public static final int ADVISORY_UPDATE_SUBSCR = 4;
    public static final int ADVISORY_ERROR = 5;
    public static final int ADVISORY_ANTENNA = 6;
    public static final int ADVISORY_UPDATE_SUBSCR2 = 7;
    public static final int ADVISORY_UPDATE_CH_TIMER = 8;
    private Timer advisoryTimer;
    private ModelGroup advisoryGroup;
    private int activeAdvisory = 0;
    private boolean transactionRunning = false;

    public SDARSAdvisoryHandler() {
        AbstractTuner.getModelPool().tunSatMsgChoice.forceUpdate(true);
        this.advisoryGroup = new ModelGroup();
        this.advisoryGroup.add(AbstractTuner.getModelPool().tunSatUpdateChDoneLabel);
        this.advisoryGroup.add(AbstractTuner.getModelPool().tunSatMsgChoice);
    }

    private void startAdvisoryTimer() {
        if (this.advisoryTimer == null) {
            this.advisoryTimer = new Timer("AdvisoryTimer", 5, AbstractTuner.logTunerTimer, this, TunerConfiguration.getTimeSDARAdvisoryTimer(), true);
        }
        this.advisoryTimer.restart();
    }

    private void stopAdvisoryTimer() {
        if (this.advisoryTimer != null) {
            this.advisoryTimer.cancel();
        }
    }

    void flushAdvisoryGroup() {
        if (AbstractTuner.getBandState().getActiveTuner() == 7 && this.advisoryGroup != null) {
            this.advisoryGroup.flush();
        }
    }

    private void showAdvisory(int n, boolean bl) {
        this.activeAdvisory = n;
        if (!this.transactionRunning) {
            AbstractTuner.getModelPool().tunSatMsgChoice.setValue(n);
            this.flushAdvisoryGroup();
        }
        if (bl) {
            this.startAdvisoryTimer();
        } else {
            this.stopAdvisoryTimer();
        }
    }

    public void startAdvisoryTransaction() {
        this.transactionRunning = true;
    }

    public void finishAdvisoryTransaction() {
        if (this.transactionRunning) {
            this.transactionRunning = false;
            if (AbstractTuner.getModelPool().tunSatMsgChoice.getValue() != this.activeAdvisory) {
                AbstractTuner.getModelPool().tunSatMsgChoice.setValue(this.activeAdvisory);
            }
            this.flushAdvisoryGroup();
        }
    }

    public void requestAdvisory(int n) {
        if (n != 0) {
            switch (this.activeAdvisory) {
                case 6: {
                    n = 6;
                    break;
                }
                case 5: {
                    if (n != 6) {
                        n = 5;
                        break;
                    }
                    break;
                }
                case 2: {
                    if (n != 6 && n != 5 && n != 4) {
                        n = 2;
                        break;
                    }
                    break;
                }
                default:
            }
            switch (n) {
                case 1: {
                    this.showAdvisory(n, false);
                    break;
                }
                case 4: {
                    this.showAdvisory(n, false);
                    break;
                }
                case 3: {
                    this.showAdvisory(n, true);
                    break;
                }
                case 6: {
                    this.showAdvisory(n, false);
                    break;
                }
                case 2: {
                    this.showAdvisory(n, false);
                    break;
                }
                case 7: {
                    if (TunerStatus.hmiActive) {
                        this.showAdvisory(n, true);
                        break;
                    }
                    break;
                }
                case 8: {
                    if (TunerStatus.hmiActive) {
                        this.showAdvisory(1, true);
                        break;
                    }
                    break;
                }
                default: {
                    this.showAdvisory(n, false);
                    break;
                }
            }
        }
        else if (SDARSTuner.getInstance().tunerDeactivated) {
            this.showAdvisory(2, false);
        }
        else {
            this.showAdvisory(n, false);
        }
    }

    public void cancelTimer(Timer timer) {
    }

    public void fireTimer(Timer timer) {
        if (timer.equals(this.advisoryTimer)) {
            this.requestAdvisory(0);
        }
    }
}

