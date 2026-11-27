/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tuner.app;

import de.audi.tghu.tuner.app.AbstractTuner;
import de.audi.tghu.tuner.app.AppTuner;
import de.audi.tghu.tuner.app.TunerAudioMgmt;
import de.audi.tghu.tuner.app.TunerStatus;
import de.audi.tghu.tuner.app.Utilities;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.tunerannouncement.DSITunerAnnouncement;
import org.dsi.ifc.tunerannouncement.DSITunerAnnouncementListener;

public class AnnouncementHandler
extends AbstractTuner
implements DSITunerAnnouncementListener {
    private static final int FILTER_MASK_NONE = 0;
    private static final int FILTER_MASK_TRAFFIC = 9;
    private static final int FILTER_MASK_DAB_ADD = 8176;
    private static final int FILTER_MASK_ALARM = 6;
    private static final int FILTER_MASK_AMFM_TA = 1;
    private static final int FILTER_MASK_DAB_TA = 8;
    private static AnnouncementHandler instance;
    private static DSITunerAnnouncement dsi;
    private static int activeFilter;
    private boolean tPStatus = false;
    private boolean tpPowerStateBackup = true;
    private boolean availabilityNotified = false;

    private AnnouncementHandler() {
        AbstractTuner.logTunerAnnounce = Utilities.getLogChannel("App.Tuner.Announce");
        Utilities.getSysApp().getModelBank().taStationNameLabel.setText("");
    }

    public static int getActiveFilter() {
        return activeFilter;
    }

    public static AnnouncementHandler getInstance() {
        if (instance == null) {
            instance = new AnnouncementHandler();
            AbstractTuner.logTunerAnnounce.log(10000000, 65616);
        }
        return instance;
    }

    public void asyncException(int n, String string, int n2) {
        AbstractTuner.logTunerAnnounce.log(100000, 65617, (Object)string, (long)n, (long)n2);
    }

    public void setActiveFilter(int filter) {
        AbstractTuner.logTunerAnnounce.log(1000000, 65618);
        filter |= 0x6;
        this.setFilter(filter);
        if ((filter & 0x1) == 0x1) {
            AbstractTuner.getModelPool().taActiveChoice.setValue(0);
        }
        else {
            AbstractTuner.getModelPool().taActiveChoice.setValue(1);
        }
        this.setNotification(new short[] { 1, 4, 3 });
    }

    public void setDeviceService(DSITunerAnnouncement dSITunerAnnouncement) {
        dsi = dSITunerAnnouncement;
    }

    public void setTpByPowerState(boolean bl) {
        if (bl) {
            this.switchTrafficAnnouncements(this.tpPowerStateBackup);
        } else {
            this.tpPowerStateBackup = AbstractTuner.getModelPool().taActiveChoice.getValue() == 0;
            this.switchTrafficAnnouncements(false);
        }
    }

    public void switchAdditionalDABAnnouncements(boolean bl) {
        int n = AbstractTuner.getModelPool().tunSetupAnnouncementChoice.getValue();
        if (bl && n == 0 || !bl && n == 1) {
            return;
        }
        AbstractTuner.getModelPool().tunSetupAnnouncementChoice.setValue(bl ? 0 : 1);
        if (bl) {
            AbstractTuner.logTunerAnnounce.log(10000000, 65619);
            activeFilter |= 0x1FF0;
        } else {
            AbstractTuner.logTunerAnnounce.log(10000000, 65620);
            activeFilter ^= 0x1FF0;
        }
        this.setFilter(activeFilter);
    }

    public void switchAlarmAnnouncements(boolean bl) {
        if (bl) {
            AbstractTuner.logTunerAnnounce.log(10000000, 65621);
            activeFilter |= 6;
        } else {
            AbstractTuner.logTunerAnnounce.log(10000000, 65622);
            activeFilter ^= 6;
        }
        this.setFilter(activeFilter);
    }

    public void switchTrafficAnnouncements(boolean bl) {
        int n = AbstractTuner.getModelPool().taActiveChoice.getValue();
        if (bl && n == 0 || !bl && n == 1) {
            return;
        }
        AbstractTuner.getModelPool().taActiveChoice.setValue(bl ? 0 : 1);
        if (!Utilities.isNAR()) {
            if (bl) {
                if (this.tPStatus) {
                    Utilities.getSysApp().getModelBank().tpTitleChoice.setValue(1);
                } else {
                    Utilities.getSysApp().getModelBank().tpTitleChoice.setValue(2);
                }
            } else {
                Utilities.getSysApp().getModelBank().tpTitleChoice.setValue(0);
            }
        }
        if (bl) {
            AbstractTuner.logTunerAnnounce.log(10000000, 65623);
            activeFilter |= 9;
        } else {
            AbstractTuner.logTunerAnnounce.log(10000000, 65624);
            activeFilter ^= 9;
        }
        this.setFilter(activeFilter);
        AbstractTuner.getStorage().storeTASetup(activeFilter);
    }

    public void updateAvailability(int n, int n2) {
        if (n2 == 1) {
            AbstractTuner.logTunerAnnounce.log(10000000, 65625, (long)n);
            if ((n & 1) == 1 || (n & 8) == 8) {
                this.tPStatus = true;
            } else {
                this.tPStatus = false;
            }
            if (Utilities.isNAR()) {
                return;
            }
            if (AbstractTuner.getModelPool().taActiveChoice.getValue() == 0) {
                if (this.tPStatus) {
                    Utilities.getSysApp().getModelBank().tpTitleChoice.setValue(1);
                } else {
                    Utilities.getSysApp().getModelBank().tpTitleChoice.setValue(2);
                }
            } else {
                Utilities.getSysApp().getModelBank().tpTitleChoice.setValue(0);
            }
        } else {
            AbstractTuner.logTunerAnnounce.log(10000000, 65626, (long)n);
        }
    }

    public void updateFilter(int n, int n2) {
        if (n2 == 1) {
            AbstractTuner.logTunerAnnounce.log(10000000, 65627, (long)n);
            n <<= 8;
            activeFilter = n >>= 8;
            if (!this.availabilityNotified) {
                this.availabilityNotified = true;
                this.setNotification(new short[]{2});
            }
        }
    }

    public void updateStationName(String string, int n) {
        if (n == 1) {
            AbstractTuner.logTunerAnnounce.log(10000000, 65628, (Object)string);
            if (string != null) {
                if (string.trim().equals("")) {
                    if (TunerAudioMgmt.activeAnnouncement == 14) {
                        AbstractTuner.getModelPool().taStationLabel.setText(string);
                    }
                } else {
                    AbstractTuner.getModelPool().taStationLabel.setText(string);
                    Utilities.getSysApp().getModelBank().taStationNameLabel.setText(string);
                }
            }
        }
    }

    public void updateStatus(int i, int i2) {
        if (i2 == 1) {
            AbstractTuner.logTunerAnnounce.log(10000000, 65629, i);
            TunerAudioMgmt tunerAudioMgmt = TunerAudioMgmt.getInstance();
            switch (i) {
                case 1:
                    if (TunerAudioMgmt.activeAnnouncement != 14 && TunerAudioMgmt.activeAnnouncement != 1) {
                        tunerAudioMgmt.returnAnnouncementAudio();
                    }
                    TunerAudioMgmt.activeAnnouncement = i;
                    if (AbstractTuner.getModelPool().taActiveChoice.getValue() == 0) {
                        tunerAudioMgmt.requestAudioChannel(31);
                    }
                    break;
                case 2:
                    TunerAudioMgmt.activeAnnouncement = i;
                    tunerAudioMgmt.requestAudioChannel(33);
                    break;
                case 3:
                    TunerAudioMgmt.activeAnnouncement = i;
                    tunerAudioMgmt.requestAudioChannel(34);
                    break;
                case 4:
                    TunerAudioMgmt.activeAnnouncement = i;
                    if (AbstractTuner.getModelPool().taActiveChoice.getValue() == 0) {
                        tunerAudioMgmt.requestAudioChannel(32);
                    }
                    break;
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                default:
                    AbstractTuner.logTunerAnnounce.log(10000000, 65630);
                    if (TunerAudioMgmt.activeAnnouncement != 14) {
                        tunerAudioMgmt.returnAnnouncementAudio();
                        if (TunerStatus.scanModeIsActive) {
                            AbstractTuner.logTunerAnnounce.log(10000000, 65631);
                            AppTuner.getInstance().setScanMode(true);
                        }
                    }
                    TunerAudioMgmt.activeAnnouncement = 14;
                    TunerAudioMgmt.lastAnnouncement = 14;
                    break;
            }
        }
    }

    public void abortAnnouncement() {
        if (dsi == null) {
            return;
        }
        try {
            AbstractTuner.logTunerAnnounce.log(10000000, "aborting all announcements");
            dsi.abort(15);
        }
        catch (DSINonFatalException dSINonFatalException) {
            AbstractTuner.logTunerAnnounce.log(10000000, 65633);
        }
        catch (DSIFatalException dSIFatalException) {
            AbstractTuner.logTunerAnnounce.log(10000000, 65634);
        }
    }

    private void setFilter(int n) {
        if (dsi == null) {
            return;
        }
        try {
            AbstractTuner.logTunerAnnounce.log(10000000, 65635, (long)n);
            dsi.setFilter(n);
        }
        catch (DSINonFatalException dSINonFatalException) {
            AbstractTuner.logTunerAnnounce.log(10000000, 65633);
        }
        catch (DSIFatalException dSIFatalException) {
            AbstractTuner.logTunerAnnounce.log(10000000, 65634);
        }
    }

    private void setNotification(short[] sArray) {
        if (dsi != null) {
            try {
                AbstractTuner.logTunerAnnounce.log(10000000, 65636);
                dsi.setNotification(sArray, (DSIListener)this);
            }
            catch (DSIFatalException dSIFatalException) {
                AbstractTuner.logTunerAnnounce.log(10000000, 65637);
            }
            catch (DSINonFatalException dSINonFatalException) {
                AbstractTuner.logTunerAnnounce.log(10000000, 65638);
            }
        }
    }

    public boolean isTPStatus() {
        return this.tPStatus;
    }

    static {
        activeFilter = 0;
    }
}

