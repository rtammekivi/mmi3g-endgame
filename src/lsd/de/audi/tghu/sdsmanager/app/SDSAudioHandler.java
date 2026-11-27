// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.sdsmanager.app;

import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.audiomanagement.DSIAudioManagement;
import de.audi.atip.log.LogChannel;
import org.dsi.ifc.audiomanagement.DSIAudioManagementListener;
import de.audi.tghu.sdsmanager.app.AppSDSManager;
import de.audi.tghu.sdsmanager.app.SDSAdapter;

public class SDSAudioHandler implements DSIAudioManagementListener
{
    private static final int AUDIO_WAIT_TIMEOUT = 10000;
    static final int DOWNLINK_INACTIVE = 0;
    static final int DOWNLINK_REQUESTED = 1;
    static final int DOWNLINK_STARTED = 2;
    static final int DOWNLINK_PAUSED = 3;
    static final int DOWNLINK_RELEASED = -1;
    private static SDSAudioHandler instance;
    private LogChannel lc;
    private DSIAudioManagement audioManagement;
    long timeAudioRequest;
    Thread waitingThread;
    private boolean sdsAudioActive;
    private boolean keepDownlink;
    private boolean stopAudioDoneDownlinkPending;
    private boolean stopAudioDoneUplinkPending;
    private int downlinkStatus;
    
    static SDSAudioHandler getInstance(final LogChannel logChannel) {
        if (SDSAudioHandler.instance == null) {
            SDSAudioHandler.instance = new SDSAudioHandler(logChannel);
        }
        return SDSAudioHandler.instance;
    }
    
    static SDSAudioHandler getInstance() {
        return SDSAudioHandler.instance;
    }
    
    private SDSAudioHandler(final LogChannel lc) {
        this.timeAudioRequest = 0L;
        this.sdsAudioActive = false;
        this.keepDownlink = false;
        this.stopAudioDoneDownlinkPending = false;
        this.stopAudioDoneUplinkPending = false;
        this.downlinkStatus = 0;
        this.lc = lc;
        this.lc.log(10000000, 1310832);
    }
    
    void stop() {
        SDSAudioHandler.instance = null;
    }
    
    void setAudioDSI(final DSIAudioManagement audioManagement) {
        this.lc.log(10000000, 1310833, audioManagement);
        this.audioManagement = audioManagement;
    }
    
    void unsetAudioDSI() {
        this.audioManagement = null;
    }
    
    boolean waitForAudio(final boolean b) {
        this.lc.log(10000000, 1310834, b, b ? "request" : "release");
        if (System.getProperty("os.name").indexOf("QNX") == -1) {
            return true;
        }
        this.waitingThread = Thread.currentThread();
        boolean b2 = b ? this.sdsAudioActive : (!this.sdsAudioActive);
        int n;
        for (n = 0; !b2 && n == 0; b2 = (b ? this.sdsAudioActive : (!this.sdsAudioActive))) {
            final long n2 = System.currentTimeMillis() - this.timeAudioRequest;
            if (n2 > 10000L) {
                this.lc.log(100000, 1310835, n2);
                return false;
            }
            try {
                Thread.sleep(100L);
            }
            catch (final Exception ex) {
                this.lc.log(10000000, 1310836, System.currentTimeMillis() - this.timeAudioRequest);
                n = 1;
            }
        }
        synchronized (this) {
            Thread.interrupted();
            this.waitingThread = null;
            this.lc.log(10000000, 1310837, System.currentTimeMillis() - this.timeAudioRequest);
        }
        return b2;
    }
    
    private void requestAudioConnection(final int n) {
        this.lc.log(10000000, 1310838, n);
        try {
            this.audioManagement.requestConnection(n);
        }
        catch (final DSIFatalException ex) {
            this.lc.log(10000, 1310839, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.lc.log(10000, 1310840, ex2);
        }
        catch (final NullPointerException ex3) {
            this.lc.log(10000, 1310841);
        }
    }
    
    void requestSDSAudioConnection() {
        this.lc.log(10000000, 1310842, this.downlinkStatus);
        this.initTimeAudioRequest();
        this.requestAudioConnection(113);
        if (this.downlinkStatus == 0) {
            this.downlinkStatus = 1;
            this.requestAudioConnection(112);
        }
    }
    
    private void fadeToAudioConnection(final int n) {
        this.lc.log(10000000, 1310843, n);
        try {
            this.audioManagement.fadeToConnection(n);
        }
        catch (final DSIFatalException ex) {
            this.lc.log(10000, 1310844, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.lc.log(10000, 1310845, ex2);
        }
        catch (final NullPointerException ex3) {
            this.lc.log(10000, 1310846);
        }
    }
    
    private void releaseAudioConnection(final int n) {
        this.lc.log(10000000, 1310847, n);
        try {
            this.audioManagement.releaseConnection(n);
        }
        catch (final DSIFatalException ex) {
            this.lc.log(10000, 1310848, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.lc.log(10000, 1310849, ex2);
        }
        catch (final NullPointerException ex3) {
            this.lc.log(10000, 1310850);
        }
    }
    
    void releaseSDSAudioConnection(final boolean b) {
        this.lc.log(10000000, "releaseSDSAudioConnection: aborting=%1", b);
        this.initTimeAudioRequest();
        if (b) {
            this.lc.log(10000000, "releaseSDSAudioConnection: Aborting in progress, releasing SDS downlink!");
            this.releaseAudioConnection(112);
        }
        else if (this.keepDownlink) {
            this.lc.log(10000000, 1310852);
        }
        else if (AppSDSManager.getInstance().isSSSPaused()) {
            this.lc.log(100000, 1310853);
        }
        else {
            this.releaseAudioConnection(112);
        }
        this.releaseAudioConnection(113);
    }
    
    void releaseSDSAudioConnection() {
        this.releaseSDSAudioConnection(false);
    }
    
    void sendPendingStopAudioDone() {
        this.lc.log(10000000, 1310854);
        if (this.stopAudioDoneUplinkPending) {
            this.lc.log(10000000, 1310855);
            this.stopAudioDoneUplinkPending = false;
            this.stopAudioDone(113);
        }
        if (this.stopAudioDoneDownlinkPending) {
            this.lc.log(10000000, 1310856);
            this.stopAudioDoneDownlinkPending = false;
            this.stopAudioDone(112);
        }
    }
    
    private void stopAudioDone(final int n) {
        this.lc.log(10000000, 1310857, n);
        try {
            this.audioManagement.stopAudioDone(n);
        }
        catch (final DSIFatalException ex) {
            this.lc.log(10000, 1310858, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.lc.log(10000, 1310859, ex2);
        }
        catch (final NullPointerException ex3) {
            this.lc.log(10000, 1310860);
        }
    }
    
    public void errorConnection(final int n, final int n2) {
        if (!isSDSConnection(n)) {
            return;
        }
        this.lc.log(10000, 1310861, n, n2);
        if (n == 112) {
            this.lc.log(10000000, 1310862);
            this.downlinkStatus = 0;
        }
        this.triggerStopAudioDone(n);
        this.lc.log(10000000, 1310863);
        AppSDSManager.getInstance().abortSDSSession();
    }
    
    public void stopConnection(final int n) {
        if (!isSDSConnection(n)) {
            return;
        }
        this.lc.log(10000000, 1310864, n);
        if (n == 112) {
            this.lc.log(10000000, 1310865);
            this.downlinkStatus = 0;
        }
        this.triggerStopAudioDone(n);
        final boolean sssPaused = AppSDSManager.getInstance().isSSSPaused();
        final boolean sdsInactive = SDSAdapter.getInstance().isSDSInactive();
        this.lc.log(10000000, 1310866, sssPaused, sdsInactive);
        if (sssPaused || sdsInactive) {
            this.lc.log(10000000, 1310867);
        }
        else {
            this.lc.log(10000000, 1310868);
            AppSDSManager.getInstance().abortSDSSession();
        }
    }
    
    public void pauseConnection(final int n) {
        this.lc.log(10000000, 1310869, n);
        if (!isSDSConnection(n)) {
            return;
        }
        if (n == 112) {
            this.lc.log(10000000, 1310870);
            this.downlinkStatus = 3;
        }
        this.triggerStopAudioDone(n);
        final SDSAdapter instance = SDSAdapter.getInstance();
        this.lc.log(10000000, "pauseConnection: Checking pause conditions!");
        if (AppSDSManager.getInstance().isSSSPaused() || instance.isSDSPaused()) {
            this.lc.log(10000000, "pauseConnection: SSS or SDS paused, NOT aborting session!");
        }
        else if (instance.isSDSEnding() || instance.isSDSInactive()) {
            this.lc.log(10000000, 1310872);
            this.releaseAudioConnection(n);
        }
        else {
            this.lc.log(10000000, "pauseConnection: SDS running and NOT paused, silently aborting session AND releasing connection!");
            AppSDSManager.getInstance().abortSDSSession(true);
            this.releaseAudioConnection(n);
        }
        this.lc.log(10000000, "pauseConnection: Finished!");
    }
    
    public void startConnection(int n) {
        if (SDSAudioHandler.isPhoneDownlink(n)) {
            this.lc.log(10000000, 1310874);
            this.setKeepDownlink(false);
            return;
        }
        this.lc.log(10000000, 1310875, (long)n, (long)this.downlinkStatus);
        switch (n) {
            case 112: {
                if (this.downlinkStatus == 1) {
                    this.lc.log(10000000, 1310876);
                    this.downlinkStatus = 2;
                    break;
                }
                if (this.downlinkStatus == 3) {
                    this.lc.log(10000000, 1310877);
                    this.downlinkStatus = 2;
                    break;
                }
                this.lc.log(10000000, 1310878);
                this.downlinkStatus = -1;
                this.releaseAudioConnection(n);
                return;
            }
            case 113: {
                this.lc.log(10000000, 1310879);
                return;
            }
            default: {
                return;
            }
        }
        this.lc.log(10000000, 1310880);
        this.fadeToAudioConnection(n);
    }
    
    public void fadedIn(final int n) {
        if (n != 112) {
            return;
        }
        this.lc.log(10000000, 1310881);
        this.sdsAudioActive = true;
        if (this.waitingThread != null) {
            this.lc.log(10000000, 1310882);
            this.waitingThread.interrupt();
        }
    }
    
    public void responseActiveConnection(final int n, final int n2) {
    }
    
    public void responseActiveEntertainmentConnection(final int n, final int n2) {
    }
    
    public void updateAMAvailable(final boolean b, final int n) {
        if (n != 1) {
            this.lc.log(10000000, 1310883, n);
            return;
        }
        this.lc.log(10000000, 1310884, b ? " available!" : "unavailable!");
    }
    
    public void asyncException(final int n, final String s, final int n2) {
        this.lc.log(10000, 1310885, new Integer(n), s, new Integer(n2));
    }
    
    private static boolean isPhoneDownlink(final int n) {
        return n == 99 || n == 104 || n == 103 || n == 98;
    }
    
    private static boolean isSDSConnection(final int n) {
        return n == 112 || n == 113;
    }
    
    private void triggerStopAudioDone(final int n) {
        this.lc.log(10000000, 1310886, n);
        final SDSAdapter instance = SDSAdapter.getInstance();
        if (instance.isSDSEnding() || instance.isSDSInactive()) {
            this.lc.log(10000000, 1310887);
            this.stopAudioDone(n);
        }
        else {
            this.lc.log(10000000, 1310888);
            switch (n) {
                case 112: {
                    this.stopAudioDoneDownlinkPending = true;
                    break;
                }
                case 113: {
                    this.stopAudioDoneUplinkPending = true;
                    break;
                }
                default: {
                    this.lc.log(100000, 1310889, n);
                    break;
                }
            }
        }
        if (n != 112 && !this.keepDownlink && !AppSDSManager.getInstance().isSSSPaused()) {
            this.lc.log(10000000, "triggerStopAudioDone: connection=%1 != %2 and not keeping downlink and SSS not paused, NOT interrupting waiting thread!", n, 112L);
            return;
        }
        this.sdsAudioActive = false;
        if (this.waitingThread != null) {
            this.lc.log(10000000, 1310891);
            try {
                this.waitingThread.interrupt();
            }
            catch (final Exception ex) {
                this.lc.log(100000, "triggerStopAudioDone: Exception occurred while interrupting waiting thread:\n%1", ex);
            }
        }
    }
    
    boolean getSDSAudioActive() {
        return this.sdsAudioActive;
    }
    
    boolean getKeepDownlink() {
        return this.keepDownlink;
    }
    
    void setKeepDownlink(final boolean keepDownlink) {
        this.lc.log(10000000, 1310892, keepDownlink);
        this.keepDownlink = keepDownlink;
    }
    
    void setDownlinkStatus(final int downlinkStatus) {
        this.downlinkStatus = downlinkStatus;
    }
    
    void initTimeAudioRequest() {
        this.timeAudioRequest = System.currentTimeMillis();
        this.lc.log(10000000, 1310893, this.timeAudioRequest);
    }
    
    static {
        SDSAudioHandler.instance = null;
    }
}
