/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app.tmc.readout;

import de.audi.atip.hmi.HMIService;
import de.audi.atip.log.LogChannel;
import de.audi.atip.thread.ATIPThreadPool;
import de.audi.tghu.info.app.InfoHMIApplication;
import de.audi.tghu.info.app.tmc.TMCConst;
import de.audi.tghu.info.app.tmc.TMCListRowBuilder;
import de.audi.tghu.info.app.tmc.readout.TMCReadOutAllQueue;
import de.audi.tghu.info.app.tmc.readout.TMCReadOutMessage;
import de.audi.tghu.info.app.tmc.readout.TMCReadOutOnRoadQueue;
import de.audi.tghu.info.app.tmc.readout.TMCReadOutOnRouteQueue;
import de.audi.tghu.info.app.tmc.readout.TMCReadOutQueueListener;
import de.audi.tghu.info.app.tmc.readout.UrgentPopupHandler;
import de.audi.tghu.tts.DefaultTTSManagerListener;
import de.audi.tghu.tts.TTSManager;
import java.util.ArrayList;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.tmc.DSITmcOnRoute;
import org.dsi.ifc.tmc.DSITmcOnRouteListener;
import org.dsi.ifc.tmc.TmcMessageExt;

public class AppTMCReadOut
implements DSITmcOnRouteListener {
    static final long READ_OUT_DURATION = 20000L;
    static final long REPEAT_SLOT = 2000L;
    private LogChannel logChMain;
    private LogChannel logChDsi;
    private TTSManager ttsManager;
    private DSITmcOnRoute dsiTmcOnRoute;
    private TMCReadOutAllQueue tmcMsgQueue;
    private ReadOutSync sync;
    private UrgentPopupHandler urgentPopupHandler;

    public AppTMCReadOut(LogChannel logChannel, LogChannel logChannel2, TTSManager tTSManager, HMIService hMIService, ATIPThreadPool aTIPThreadPool) {
        this.logChMain = logChannel;
        this.logChDsi = logChannel2;
        this.ttsManager = tTSManager;
        this.tmcMsgQueue = new TMCReadOutAllQueue(this.logChMain, new TMCReadOutOnRouteQueue(this.logChMain, hMIService), new TMCReadOutOnRoadQueue(this.logChMain, hMIService), new TMCReadOutOnRoadQueue(this.logChMain, hMIService));
        this.sync = new ReadOutSync();
        this.tmcMsgQueue.setQueueListener(this.sync);
        aTIPThreadPool.execute(this.sync);
        this.ttsManager.setTTSManagerListener(this.sync);
        this.urgentPopupHandler = new UrgentPopupHandler(this.logChMain);
    }

    public void setHmiApplication(InfoHMIApplication infoHMIApplication) {
        this.urgentPopupHandler.setHmiApplication(infoHMIApplication);
    }

    public void setListRowBuilder(TMCListRowBuilder tMCListRowBuilder) {
        this.urgentPopupHandler.setListRowBuilder(tMCListRowBuilder);
    }

    public TMCReadOutAllQueue getGeneralReadOutQueue() {
        return this.tmcMsgQueue;
    }

    public TTSManager getTTSManager() {
        return this.ttsManager;
    }

    public void setTmcOnRoute(DSITmcOnRoute dSITmcOnRoute) {
        this.logChMain.log(10000000, 328468);
        this.dsiTmcOnRoute = dSITmcOnRoute;
        try {
            this.dsiTmcOnRoute.setNotification(new short[]{1, 2}, (DSIListener)this);
            this.logChMain.log(10000000, 328469);
        }
        catch (DSIFatalException dSIFatalException) {
            this.logChMain.log(10000, "[AppTMCReadOut#setTmcOnRoute] %1: cannot register as listener with %2" + dSIFatalException, (Object)(org.dsi.ifc.tmc.DSITmcOnRoute.class).getName());
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logChMain.log(100000, 328470, (Object)dSINonFatalException, (Object)(org.dsi.ifc.tmc.DSITmcOnRoute.class).getName());
        }
    }

    public void setReadOutMode(int n) {
        this.logChMain.log(10000000, 328471, (long)n);
        this.tmcMsgQueue.setReadOutMode(n);
    }

    boolean isCurrentlySpeaking() {
        this.logChMain.log(10000000, 328472);
        return this.sync.isCurrentlySpeaking();
    }

    TMCReadOutMessage getCurrentMessage() {
        this.logChMain.log(10000000, 328473);
        return this.sync.getCurrentMessage();
    }

    long getCurrentMessageId() {
        this.logChMain.log(10000000, 328474);
        return this.sync.getCurrentMessageId();
    }

    public void stop() {
        this.logChMain.log(10000000, 328475);
    }

    public void updateDistanceToDestination(long l) {
        this.logChMain.log(10000000, 328476, l);
        this.sync.distanceToDestinationUpdated(l);
    }

    public int repeatOrAbortTmcMessageReadOutSince(long l) {
        this.logChMain.log(10000000, 328477, l);
        return this.sync.repeatOrAbortTmcMessageReadOutSince(l);
    }

    public void setTimeForAnnouncement(long l) {
        this.logChMain.log(10000000, 328478, l);
        this.sync.setTimeForAnnouncement(l);
    }

    public void urgentPopupRemoved() {
        this.logChMain.log(10000000, 328479);
        this.urgentPopupHandler.urgentPopupRemoved();
    }

    public void updateUrgentMessages(TmcMessageExt[] tmcMessageExtArray, int n) {
        if (n == 1) {
            this.logChDsi.log(10000000, 328480, (long)tmcMessageExtArray.length);
            if (!TMCConst.readOutTmcMessagesDeactivated()) {
                this.tmcMsgQueue.updateTmcUrgentMessages(tmcMessageExtArray);
            } else {
                this.logChDsi.log(10000000, 328481);
            }
            this.urgentPopupHandler.updateTmcUrgentMessages(tmcMessageExtArray);
        } else {
            this.logChDsi.log(10000000, 328482);
        }
    }

    public void tmcMessage(TmcMessageExt tmcMessageExt) {
        this.logChDsi.log(10000000, 328483);
    }

    public void updateTmcMessagesAhead(TmcMessageExt[] tmcMessageExtArray, int n) {
        if (n == 1) {
            if (TMCConst.readOutTmcMessagesDeactivated()) {
                this.logChDsi.log(10000000, 328484);
            } else {
                this.logChDsi.log(10000000, 328485, (long)tmcMessageExtArray.length);
                this.checkOnRoute(tmcMessageExtArray);
            }
        } else {
            this.logChDsi.log(10000000, 328486);
        }
    }

    private void checkOnRoute(TmcMessageExt[] tmcMessageExtArray) {
        this.logChDsi.log(10000000, 328487);
        ArrayList arrayList = new ArrayList(50);
        ArrayList arrayList2 = new ArrayList(50);
        for (int i = 0; i < tmcMessageExtArray.length; ++i) {
            if (tmcMessageExtArray[i].isOnRoute()) {
                arrayList.add(tmcMessageExtArray[i]);
                continue;
            }
            arrayList2.add(tmcMessageExtArray[i]);
        }
        this.logChDsi.log(10000000, 328488, (long)arrayList.size(), (long)arrayList2.size());
        this.tmcMsgQueue.updateTmcOnRouteMessages((TmcMessageExt[])(Object)arrayList.toArray(new TmcMessageExt[arrayList.size()]));
        this.tmcMsgQueue.updateTmcOnRoadMessages((TmcMessageExt[])(Object)arrayList2.toArray(new TmcMessageExt[arrayList2.size()]));
    }

    public void asyncException(int n, String string, int n2) {
        this.logChDsi.log(10000000, 328489, (Object)new Integer(n), (Object)string, (Object)new Integer(n2));
    }

    class ReadOutSync
    extends DefaultTTSManagerListener
    implements TMCReadOutQueueListener,
    Runnable {
        private boolean currentlySpeaking = false;
        private boolean currentlyRepeating = false;
        private TMCReadOutMessage msg;
        private long timeStamp;
        private long timespan;
        private long timeOfLastSpokenMessage;
        private boolean speakingAborted = false;

        public ReadOutSync() {
            super(AppTMCReadOut.this.logChMain);
            AppTMCReadOut.this.logChMain.log(10000000, 328490);
        }

        public synchronized void distanceToDestinationUpdated(long l) {
            AppTMCReadOut.this.logChMain.log(10000000, 328491);
            AppTMCReadOut.this.tmcMsgQueue.setDistanceToTarget(l);
            this.notify();
        }

        synchronized int repeatOrAbortTmcMessageReadOutSince(long l) {
            AppTMCReadOut.this.logChMain.log(10000000, 328492, l);
            if (this.msg == null) {
                AppTMCReadOut.this.logChMain.log(10000000, 328493);
                return 1;
            }
            if (this.currentlySpeaking == true) {
                AppTMCReadOut.this.logChMain.log(10000000, 328494);
                AppTMCReadOut.this.ttsManager.abort();
                return 3;
            }
            if (this.timeOfLastSpokenMessage >= l) {
                AppTMCReadOut.this.logChMain.log(10000000, 328495, this.timeOfLastSpokenMessage);
                if (this.hasTimeForRepeating()) {
                    AppTMCReadOut.this.logChMain.log(10000000, 328496);
                    AppTMCReadOut.this.ttsManager.singleSpeak(this.msg.getReadOutString());
                    this.currentlyRepeating = true;
                    return 0;
                }
                AppTMCReadOut.this.logChMain.log(10000000, 328497);
                return 2;
            }
            AppTMCReadOut.this.logChMain.log(10000000, 328498, this.timeOfLastSpokenMessage, l);
            return 2;
        }

        synchronized boolean isCurrentlySpeaking() {
            AppTMCReadOut.this.logChMain.log(10000000, 328499);
            return this.currentlySpeaking;
        }

        synchronized TMCReadOutMessage getCurrentMessage() {
            AppTMCReadOut.this.logChMain.log(10000000, 328500);
            return this.msg;
        }

        synchronized long getCurrentMessageId() {
            AppTMCReadOut.this.logChMain.log(10000000, 328501);
            if (this.msg == null) {
                return -1L;
            }
            return this.msg.getMessageID();
        }

        public synchronized void setTimeForAnnouncement(long l) {
            AppTMCReadOut.this.logChMain.log(10000000, 328502, l);
            this.timespan = l;
            this.timeStamp = System.currentTimeMillis();
            this.notify();
        }

        public synchronized void run() {
            AppTMCReadOut.this.logChMain.log(10000000, 328503);
            Thread.currentThread().setName(Thread.currentThread().getName() + "AppTMCReadOut");
            while (true) {
                if ((this.msg = AppTMCReadOut.this.tmcMsgQueue.getTmcMessage()) == null || this.currentlySpeaking || !this.hasTimeForSpeaking() || this.currentlyRepeating) {
                    try {
                        AppTMCReadOut.this.logChMain.log(10000000, 328504, this.currentlySpeaking, (Object)new Boolean(this.hasTimeForSpeaking()), (Object)this.msg);
                        this.wait();
                    }
                    catch (InterruptedException interruptedException) {
                        interruptedException.printStackTrace();
                    }
                    continue;
                }
                AppTMCReadOut.this.logChMain.log(10000000, 328505, (Object)this.msg.getReadOutString(), this.msg.getMessageID());
                AppTMCReadOut.this.ttsManager.singleSpeak(this.msg.getReadOutString());
                this.currentlySpeaking = true;
            }
        }

        private boolean hasTimeForSpeaking() {
            AppTMCReadOut.this.logChMain.log(10000000, 328506);
            long l = System.currentTimeMillis();
            return l - this.timeStamp < this.timespan - 20000L;
        }

        private boolean hasTimeForRepeating() {
            AppTMCReadOut.this.logChMain.log(10000000, 328507);
            long l = System.currentTimeMillis();
            return l - this.timeStamp < this.timespan - 2000L;
        }

        public synchronized void sessionStopped() {
            AppTMCReadOut.this.logChMain.log(10000000, 328508, (Object)this.msg.getReadOutString(), this.msg.getMessageID());
            if (!this.speakingAborted) {
                AppTMCReadOut.this.logChMain.log(10000000, 328509);
                AppTMCReadOut.this.tmcMsgQueue.speakingFinished(this.msg);
            } else {
                AppTMCReadOut.this.logChMain.log(10000000, 328510);
            }
            this.currentlySpeaking = false;
            this.currentlyRepeating = false;
            this.notify();
        }

        public synchronized void speakingFinished() {
            AppTMCReadOut.this.logChMain.log(10000000, 328511, (Object)this.msg.getReadOutString(), this.msg.getMessageID());
            this.speakingAborted = false;
            this.timeOfLastSpokenMessage = System.currentTimeMillis();
        }

        public synchronized void speakingAborted() {
            AppTMCReadOut.this.logChMain.log(10000000, 328512, (Object)this.msg.getReadOutString(), this.msg.getMessageID());
            this.speakingAborted = true;
        }

        public synchronized void containsMessages() {
            AppTMCReadOut.this.logChMain.log(10000000, 328513);
            this.notify();
        }
    }
}

