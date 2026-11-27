/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tuner.app;

import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.interapp.HMIAudioManagementListener;
import de.audi.atip.sysapp.SysApp;
import de.audi.tghu.tuner.app.AbstractTuner;
import de.audi.tghu.tuner.app.AnnouncementHandler;
import de.audi.tghu.tuner.app.TunerProxyManager;
import de.audi.tghu.tuner.app.TunerStatus;
import de.audi.tghu.tuner.app.Utilities;
import de.audi.tghu.tuner.app.amfm.AMFMTuner;
import de.audi.tghu.tuner.ifc.ISimpleTuner;
import org.dsi.ifc.audiomanagement.DSIAudioManagement;
import org.dsi.ifc.audiomanagement.DSIAudioManagementListener;
import org.dsi.ifc.base.DSIBase;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;

public class TunerAudioMgmt
implements DSIAudioManagementListener,
HMIAudioManagementListener {
    public static int activeAnnouncement = 14;
    public static int lastAnnouncement = 14;
    public static int activeAnnouncementConnection = -1;
    private static int activeConnection = -1;
    static boolean hasAudioConnection;
    public static boolean isAudible;
    static boolean found;
    static boolean initialized;
    private static TunerAudioMgmt instance;
    private int activeEntCon = -1;
    private int lastActiveEntConnection = -1;
    private DSIAudioManagement dsiAudio;
    private ChoiceModelApp announcementCombiModel;
    private boolean amAvailable = true;
    private int volumelockState = -1;
    private static final int ANNOUNCEMENT_OFF = 0;
    private static final int ANNOUNCEMENT_TA = 1;
    private static final int ANNOUNCEMENT_PTY31 = 2;
    private static final int VOLUMELOCK_UNDEF = -1;
    private static final int VOLUMELOCK_RELEASED = 0;
    private static final int VOLUMELOCK_REQUESTED = 1;
    private static final int COMBI_TA = 1;
    private static final int COMBI_PTY31 = 2;

    public TunerAudioMgmt() {
        AbstractTuner.logTunerAudio = Utilities.getLogChannel("App.Tuner.Audio");
        AbstractTuner.logTunerAnnounce = Utilities.getLogChannel("App.Tuner.Announce");
        this.announcementCombiModel = SysApp.getInstance().getModelBank().combiTAPTYStatusChoice;
        this.announcementCombiModel.setValue(0);
    }

    public static synchronized TunerAudioMgmt getInstance() {
        if (instance == null) {
            instance = new TunerAudioMgmt();
        }
        return instance;
    }

    public void setDeviceService(DSIBase dSIBase) {
        this.dsiAudio = (DSIAudioManagement)dSIBase;
        if (dSIBase != null) {
            found = true;
            if (activeAnnouncement == 14) {
                this.announcementEnded(activeAnnouncementConnection);
            }
        } else {
            found = false;
            isAudible = false;
            hasAudioConnection = false;
            initialized = false;
        }
    }

    public boolean isSDSActive() {
        return activeConnection == 112 || activeConnection == 113;
    }

    public void asyncException(int n, String string, int n2) {
        AbstractTuner.logTunerAudio.log(10000000, 65589, (Object)string, (long)n2, (long)n);
    }

    public void audioFocusLost() {
        AbstractTuner.logTunerAudio.log(1000000, "TunerAudioMgmt.audioFocusLost() --> reset volumelock state");
        this.volumelockState = -1;
        this.returnAnnouncementAudio();
    }

    public void deinit() {
        try {
            this.dsiAudio.releaseConnection(13);
            this.dsiAudio.releaseConnection(14);
            this.dsiAudio.releaseConnection(12);
            this.dsiAudio.releaseConnection(26);
        }
        catch (DSIFatalException dSIFatalException) {
            AbstractTuner.logTunerAudio.log(1000, "DSIFatalException occured!", (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            AbstractTuner.logTunerAudio.log(1000, "DSINonFatalException occured!", (Throwable)dSINonFatalException);
        }
    }

    public void errorConnection(int n, int n2) {
        AbstractTuner.logTunerAudio.log(10000, 65590, (long)n, (long)n2);
        this.stopConnection(n);
        if (n == 5) {
            this.volumelockState = -1;
        }
    }

    public void fadedIn(int n) {
        switch (n) {
            case 12: 
            case 13: 
            case 14: 
            case 26: 
            case 28: {
                AbstractTuner.logTunerAudio.log(1000000, 65591, (long)n);
                Utilities.getStartupManager().triggerFirstAudio();
                isAudible = true;
                break;
            }
            case 31: 
            case 32: 
            case 33: 
            case 34: {
                if (activeAnnouncement == 14) {
                    this.returnAnnouncementAudio();
                    break;
                }
                AbstractTuner.logTunerAudio.log(1000000, 65592, (long)n);
                Utilities.getStartupManager().triggerFirstAudio();
                isAudible = false;
                break;
            }
            default:
        }
    }

    public void init() {
        if (TunerStatus.hasAudioFocus && !isAudible) {
            AbstractTuner.logTunerAudio.log(10000000, 65593);
            this.requestAudioChannel(this.getConnectionForActiveTuner());
            this.demute();
        }
        initialized = true;
    }

    public void pauseConnection(int n) {
        switch (n) {
            case 12: 
            case 13: 
            case 14: 
            case 26: {
                AbstractTuner.logTunerAudio.log(1000000, 65594, (long)n);
                isAudible = false;
                Utilities.getLogChannel("Benchmark").log(10000000, "Tuner ready, triggerFirstAudio");
                Utilities.getStartupManager().triggerFirstAudio();
                this.stopAudioDone(n);
                break;
            }
            case 31: {
                AbstractTuner.logTunerAudio.log(1000000, 65595, (long)n);
                if (activeAnnouncement != 2 && activeAnnouncement != 3 && activeAnnouncement != 4) {
                    this.announcementEnded(n);
                    activeAnnouncementConnection = -1;
                }
                this.releaseAudioChannel(n);
                this.stopAudioDone(n);
                break;
            }
            case 33: {
                AbstractTuner.logTunerAudio.log(1000000, 65595, (long)n);
                activeAnnouncementConnection = n;
                if (activeAnnouncement != 1 && activeAnnouncement != 3 && activeAnnouncement != 4) {
                    this.announcementEnded(n);
                }
                this.returnAnnouncementAudio();
                this.stopAudioDone(n);
                activeAnnouncementConnection = -1;
                break;
            }
            case 34: {
                AbstractTuner.logTunerAudio.log(1000000, 65595, (long)n);
                activeAnnouncementConnection = n;
                if (activeAnnouncement != 1 && activeAnnouncement != 2 && activeAnnouncement != 4) {
                    this.announcementEnded(n);
                }
                this.returnAnnouncementAudio();
                this.stopAudioDone(n);
                activeAnnouncementConnection = -1;
                break;
            }
            case 32: {
                AbstractTuner.logTunerAudio.log(1000000, 65595, (long)n);
                activeAnnouncementConnection = n;
                if (activeAnnouncement != 2 && activeAnnouncement != 3 && activeAnnouncement != 1) {
                    this.announcementEnded(n);
                }
                this.returnAnnouncementAudio();
                this.stopAudioDone(n);
                activeAnnouncementConnection = -1;
                break;
            }
            default:
        }
    }

    public void requestAudioChannel(int n) {
        if (this.dsiAudio == null) {
            AbstractTuner.logTunerMain.log(10000, 65596);
            return;
        }
        if (!this.amAvailable) {
            AbstractTuner.logTunerMain.log(10000, "Skipping connection request, cause audiomangement is not available");
            return;
        }
        if (n == 13 || n == 14 || n == 12 || n == 26 || n == 28) {
            this.lastActiveEntConnection = n;
        } else if (n == 31 || n == 33 || n == 32 || n == 34) {
            activeAnnouncementConnection = n;
        }
        try {
            this.dsiAudio.requestConnection(n);
            SysApp.getInstance().getModelBank().activeEntertainmentConnectionChoice.setValue(n);
            AbstractTuner.logTunerAudio.log(10000000, 65597, (long)n);
        }
        catch (DSINonFatalException dSINonFatalException) {
            AbstractTuner.logTunerAudio.log(1000, "DSINonFatalException occured!", (Throwable)dSINonFatalException);
        }
        catch (DSIFatalException dSIFatalException) {
            AbstractTuner.logTunerAudio.log(1000, "DSIFatalException occured!", (Throwable)dSIFatalException);
        }
    }

    public void releaseAudioChannel(int n) {
        if (this.dsiAudio == null) {
            AbstractTuner.logTunerMain.log(10000, 65598);
            return;
        }
        try {
            this.dsiAudio.releaseConnection(n);
            AbstractTuner.logTunerAudio.log(10000000, 65599, (long)n);
        }
        catch (DSINonFatalException dSINonFatalException) {
            AbstractTuner.logTunerAudio.log(1000, "DSINonFatalException occured!", (Throwable)dSINonFatalException);
        }
        catch (DSIFatalException dSIFatalException) {
            AbstractTuner.logTunerAudio.log(1000, "DSIFatalException occured!", (Throwable)dSIFatalException);
        }
    }

    public void demute(int n) {
        int n2 = AbstractTuner.getModelPool().bandChoice.getValue();
        if (n2 == n) {
            this.demute();
        } else {
            AbstractTuner.logTunerAudio.log(1000000, 65600, (long)n, (long)n2);
        }
    }

    public void demute() {
        if (this.dsiAudio == null) {
            AbstractTuner.logTunerMain.log(10000, 65601);
            return;
        }
        if (TunerStatus.hasAudioFocus) {
            try {
                this.dsiAudio.releaseConnection(8);
                AbstractTuner.logTunerAudio.log(10000000, 65602);
            }
            catch (DSINonFatalException dSINonFatalException) {
                AbstractTuner.logTunerAudio.log(1000, "DSINonFatalException occured!", (Throwable)dSINonFatalException);
            }
            catch (DSIFatalException dSIFatalException) {
                AbstractTuner.logTunerAudio.log(1000, "DSIFatalException occured!", (Throwable)dSIFatalException);
            }
        } else {
            AbstractTuner.logTunerMain.log(10000, 65603);
        }
    }

    public void responseActiveConnection(int n, int n2) {
        AbstractTuner.logTunerAudio.log(10000000, 65604, (long)n);
    }

    public void responseActiveEntertainmentConnection(int n, int n2) {
        AbstractTuner.logTunerAudio.log(10000000, 65605, (long)n2, (long)n);
        this.setActiveEntCon(n);
    }

    public void lockVolume(int n) {
        boolean bl = this.verifyVolumelockRequest("lockVolume", n);
        if (bl) {
            if (this.volumelockState == 1) {
                AbstractTuner.logTunerAudio.log(10000000, "TunerAudioMgmt.lockVolume( %1 ) --> ignore call (already requested)", (long)n);
                return;
            }
            AbstractTuner.logTunerAudio.log(1000000, "TunerAudioMgmt.lockVolume( %1 ) --> request volume lock", (long)n);
            try {
                this.dsiAudio.requestConnection(5);
                this.volumelockState = 1;
            }
            catch (DSINonFatalException dSINonFatalException) {
                AbstractTuner.logTunerAudio.log(1000, "DSINonFatalException occured!", (Throwable)dSINonFatalException);
            }
            catch (DSIFatalException dSIFatalException) {
                AbstractTuner.logTunerAudio.log(1000, "DSIFatalException occured!", (Throwable)dSIFatalException);
            }
        }
    }

    public void unlockVolume(int n) {
        boolean bl = this.verifyVolumelockRequest("unlockVolume", n);
        if (bl) {
            if (this.volumelockState == 0) {
                AbstractTuner.logTunerAudio.log(10000000, "TunerAudioMgmt.unlockVolume( %1 ) --> ignore call (already released)", (long)n);
                return;
            }
            AbstractTuner.logTunerAudio.log(1000000, "TunerAudioMgmt.unlockVolume( %1 ) --> release volume lock", (long)n);
            try {
                this.dsiAudio.releaseConnection(5);
                this.volumelockState = 0;
            }
            catch (DSINonFatalException dSINonFatalException) {
                AbstractTuner.logTunerAudio.log(1000, "DSINonFatalException occured!", (Throwable)dSINonFatalException);
            }
            catch (DSIFatalException dSIFatalException) {
                AbstractTuner.logTunerAudio.log(1000, "DSIFatalException occured!", (Throwable)dSIFatalException);
            }
        }
    }

    private boolean verifyVolumelockRequest(String string, int n) {
        if (!TunerStatus.hasAudioFocus) {
            AbstractTuner.logTunerAudio.log(1000000, "TunerAudioMgmt.%1( %2 ) --> ignore call (no audio focus)", (Object)string, (long)n);
            return false;
        }
        if (this.dsiAudio == null) {
            AbstractTuner.logTunerAudio.log(10000, "TunerAudioMgmt.%1( %2 ) --> ignore call (DSI not available)", (Object)string, (long)n);
            return false;
        }
        int n2 = AbstractTuner.getModelPool().bandChoice.getValue();
        if (n2 != n) {
            AbstractTuner.logTunerAudio.log(1000000, "TunerAudioMgmt.%1( %2 ) --> ignore call (not active band %3)", (Object)string, (long)n, (long)n2);
            return false;
        }
        return true;
    }

    public void stopAudioDone(int n) {
        if (!initialized) {
            return;
        }
        AbstractTuner.logTunerAudio.log(10000000, 65610, (long)n);
        try {
            this.dsiAudio.stopAudioDone(n);
        }
        catch (DSINonFatalException dSINonFatalException) {
            AbstractTuner.logTunerAudio.log(1000, "DSINonFatalException occured!", (Throwable)dSINonFatalException);
        }
        catch (DSIFatalException dSIFatalException) {
            AbstractTuner.logTunerAudio.log(1000, "DSIFatalException occured!", (Throwable)dSIFatalException);
        }
    }

    public void returnAnnouncementAudio() {
        if (!initialized || activeAnnouncementConnection == -1) {
            AbstractTuner.logTunerAudio.log(10000000, 65611, initialized, (long)activeAnnouncementConnection);
            return;
        }
        AbstractTuner.logTunerAudio.log(10000000, 65612);
        try {
            this.dsiAudio.releaseConnection(activeAnnouncementConnection);
        }
        catch (DSINonFatalException dSINonFatalException) {
            AbstractTuner.logTunerAudio.log(1000, "DSINonFatalException occured!", (Throwable)dSINonFatalException);
        }
        catch (DSIFatalException dSIFatalException) {
            AbstractTuner.logTunerAudio.log(1000, "DSIFatalException occured!", (Throwable)dSIFatalException);
        }
    }

    public void startConnection(int n) {
        AbstractTuner.logTunerAudio.log(1000000, 65613, (long)n);
        activeConnection = n;
        try {
            switch (n) {
                case 12: 
                case 13: 
                case 14: 
                case 26: 
                case 28: {
                    this.announcementEnded(activeAnnouncementConnection);
                    this.dsiAudio.fadeToConnection(n);
                    hasAudioConnection = true;
                    break;
                }
                case 32: {
                    if (activeAnnouncement == 14) {
                        this.returnAnnouncementAudio();
                        break;
                    }
                    activeAnnouncementConnection = n;
                    Utilities.getSysApp().getModelBank().taStatusChoice.setValue(1);
                    this.announcementCombiModel.setValue(1);
                    this.dsiAudio.fadeToConnection(n);
                    break;
                }
                case 34: {
                    if (activeAnnouncement == 14) {
                        this.returnAnnouncementAudio();
                        break;
                    }
                    activeAnnouncementConnection = n;
                    Utilities.getSysApp().getModelBank().taStatusChoice.setValue(2);
                    this.announcementCombiModel.setValue(2);
                    TunerProxyManager.getInstance().getSDSHandler().sendPauseEvent();
                    this.dsiAudio.fadeToConnection(n);
                    break;
                }
                case 33: {
                    if (activeAnnouncement == 14) {
                        this.returnAnnouncementAudio();
                        break;
                    }
                    activeAnnouncementConnection = n;
                    Utilities.getSysApp().getModelBank().taStatusChoice.setValue(2);
                    this.announcementCombiModel.setValue(2);
                    TunerProxyManager.getInstance().getSDSHandler().sendPauseEvent();
                    this.dsiAudio.fadeToConnection(n);
                    break;
                }
                case 31: {
                    if (activeAnnouncement == 14) {
                        this.returnAnnouncementAudio();
                        break;
                    }
                    activeAnnouncementConnection = n;
                    Utilities.getSysApp().getModelBank().taStatusChoice.setValue(1);
                    this.announcementCombiModel.setValue(1);
                    TunerProxyManager.getInstance().getSDSHandler().sendPauseEvent();
                    this.dsiAudio.fadeToConnection(n);
                    break;
                }
                default: {
                    if (activeAnnouncement == 14) {
                        this.announcementEnded(activeAnnouncementConnection);
                    }
                    break;
                }
            }
        }
        catch (DSINonFatalException dSINonFatalException) {
            AbstractTuner.logTunerAudio.log(1000, "DSINonFatalException occured!", (Throwable)dSINonFatalException);
        }
        catch (DSIFatalException dSIFatalException) {
            AbstractTuner.logTunerAudio.log(1000, "DSIFatalException occured!", (Throwable)dSIFatalException);
        }
        ISimpleTuner iSimpleTuner;
        switch (n) {
            case 12: 
            case 13: 
            case 14: {
                iSimpleTuner = AMFMTuner.getInstance();
                break;
            }
            case 26: {
                iSimpleTuner = TunerProxyManager.getInstance().getDABTuner();
                break;
            }
            case 28: {
                iSimpleTuner = TunerProxyManager.getInstance().getSDARSTuner();
                break;
            }
            default: {
                iSimpleTuner = null;
            }
        }
        if (iSimpleTuner != null) {
            AbstractTuner.logTunerAudio.log(10000000, "TunerAudioMgmt.startConnection(%1) --> updateVolumelock", (long)n);
            iSimpleTuner.updateVolumelock();
        }
    }

    public void stopConnection(int n) {
        switch (n) {
            case 12: 
            case 13: 
            case 14: 
            case 26: 
            case 28: {
                AbstractTuner.logTunerAudio.log(1000000, 65614, (long)n);
                hasAudioConnection = false;
                isAudible = false;
                this.stopAudioDone(n);
                break;
            }
            case 31: 
            case 32: 
            case 33: 
            case 34: {
                if (n == activeAnnouncementConnection) {
                    this.announcementEnded(n);
                    activeAnnouncementConnection = -1;
                }
                this.stopAudioDone(n);
                break;
            }
            default:
        }
    }

    private void announcementEnded(int n) {
        AbstractTuner.logTunerAudio.log(1000000, 65615, (long)n);
        Utilities.getSysApp().getModelBank().taStatusChoice.setValue(0);
        SysApp.getInstance().getModelBank().combiTAPTYStatusChoice.setValue(0);
        TunerProxyManager.getInstance().getSDSHandler().sendResumeEvent(false);
        if (activeAnnouncement != 14 && TunerStatus.hasAudioFocus) {
            AnnouncementHandler.getInstance().abortAnnouncement();
        }
        lastAnnouncement = activeAnnouncement;
        activeAnnouncement = 14;
    }

    public int getConnectionForActiveTuner() {
        return this.getConnectionByComponentId(AbstractTuner.getModelPool().bandChoice.getValue());
    }

    public int getConnectionByComponentId(int n) {
        int n2 = -1;
        switch (n) {
            case 5: {
                n2 = 26;
                break;
            }
            case 1: {
                n2 = 12;
                break;
            }
            case 2: {
                n2 = 14;
                break;
            }
            case 3: {
                n2 = 13;
                break;
            }
            case 7: {
                n2 = 28;
                break;
            }
            default: {
                n2 = 12;
            }
        }
        return n2;
    }

    public void restoreEntertainmentAudio() {
        if (this.amAvailable && TunerStatus.hasAudioFocus && this.lastActiveEntConnection != -1 && !TunerStatus.timReadOutActive) {
            this.requestAudioChannel(this.lastActiveEntConnection);
        }
    }

    public void releaseEntertainmentAudio() {
        if (this.lastActiveEntConnection != -1) {
            this.releaseAudioChannel(this.lastActiveEntConnection);
        }
    }

    public void updateAMAvailable(boolean bl, int n) {
    }

    public void updateAMAvailable(boolean bl) {
        this.amAvailable = bl;
        if (this.amAvailable) {
            this.restoreEntertainmentAudio();
        }
    }

    public void setActiveEntCon(int n) {
        this.activeEntCon = n;
    }

    public int getActiveEntCon() {
        return this.activeEntCon;
    }

    static {
        found = false;
    }
}

