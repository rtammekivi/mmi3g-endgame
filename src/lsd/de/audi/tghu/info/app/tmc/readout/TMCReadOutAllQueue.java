/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app.tmc.readout;

import de.audi.atip.log.LogChannel;
import de.audi.atip.sysapp.SysConst;
import de.audi.tghu.info.app.tmc.readout.TMCReadOutMessage;
import de.audi.tghu.info.app.tmc.readout.TMCReadOutOnRoadQueue;
import de.audi.tghu.info.app.tmc.readout.TMCReadOutOnRouteQueue;
import de.audi.tghu.info.app.tmc.readout.TMCReadOutQueue;
import de.audi.tghu.info.app.tmc.readout.TMCReadOutQueueListener;
import org.dsi.ifc.tmc.TmcMessageExt;

public class TMCReadOutAllQueue
implements TMCReadOutQueue,
TMCReadOutQueueListener {
    private static final int ON_ROUTE_QUEUE = 1;
    private static final int ON_ROAD_QUEUE = 2;
    private static final int URGENT_QUEUE = 3;
    private LogChannel logCh;
    private TMCReadOutOnRouteQueue onRouteQueue;
    private TMCReadOutOnRoadQueue urgentQueue;
    private TMCReadOutOnRoadQueue onRoadQueue;
    private TMCReadOutQueueListener listener;
    private int lastUsedQueue = 0;
    private int readOutMode = 0;

    public TMCReadOutAllQueue(LogChannel logChannel, TMCReadOutOnRouteQueue tMCReadOutOnRouteQueue, TMCReadOutOnRoadQueue tMCReadOutOnRoadQueue, TMCReadOutOnRoadQueue tMCReadOutOnRoadQueue2) {
        this.logCh = logChannel;
        this.onRouteQueue = tMCReadOutOnRouteQueue;
        this.onRoadQueue = tMCReadOutOnRoadQueue;
        this.urgentQueue = tMCReadOutOnRoadQueue2;
        this.onRouteQueue.setQueueListener(this);
        this.onRoadQueue.setQueueListener(this);
        this.urgentQueue.setQueueListener(this);
    }

    public String getOnRouteQueueContent() {
        return this.onRouteQueue.getMessageQueueContent();
    }

    public String getOnRoadQueueContent() {
        return this.onRoadQueue.getMessageQueueContent();
    }

    public String getUrgentQueueContent() {
        return this.urgentQueue.getMessageQueueContent();
    }

    public synchronized TMCReadOutMessage getTmcMessage() {
        this.logCh.log(10000000, 328417, (long)this.readOutMode);
        TMCReadOutMessage tMCReadOutMessage = this.urgentQueue.getTmcMessage();
        if (tMCReadOutMessage != null) {
            this.logCh.log(10000000, 328418, (Object)tMCReadOutMessage);
            this.lastUsedQueue = 3;
            return tMCReadOutMessage;
        }
        tMCReadOutMessage = this.onRouteQueue.getTmcMessage();
        if (tMCReadOutMessage != null && this.readOutMode != 1) {
            this.logCh.log(10000000, 328419, (Object)tMCReadOutMessage);
            this.lastUsedQueue = 1;
            return tMCReadOutMessage;
        }
        tMCReadOutMessage = this.onRoadQueue.getTmcMessage();
        if (tMCReadOutMessage != null && this.readOutMode == 0) {
            this.logCh.log(10000000, 328420, (Object)tMCReadOutMessage);
            this.lastUsedQueue = 2;
            return tMCReadOutMessage;
        }
        this.logCh.log(10000000, 328421);
        return null;
    }

    public synchronized void setDistanceToTarget(long l) {
        this.logCh.log(10000000, 328422, l);
        this.onRouteQueue.setDistanceToTarget(l);
    }

    public void setQueueListener(TMCReadOutQueueListener tMCReadOutQueueListener) {
        this.logCh.log(10000000, 328423);
        this.listener = tMCReadOutQueueListener;
    }

    public synchronized void speakingFinished(TMCReadOutMessage tMCReadOutMessage) {
        this.logCh.log(10000000, 328424);
        switch (this.lastUsedQueue) {
            case 2: {
                this.logCh.log(10000000, 328425, (Object)tMCReadOutMessage);
                this.onRoadQueue.speakingFinished(tMCReadOutMessage);
                break;
            }
            case 1: {
                this.logCh.log(10000000, 328426, (Object)tMCReadOutMessage);
                this.onRouteQueue.speakingFinished(tMCReadOutMessage);
                break;
            }
            case 3: {
                this.logCh.log(10000000, 328427, (Object)tMCReadOutMessage);
                this.urgentQueue.speakingFinished(tMCReadOutMessage);
                break;
            }
            default: {
                this.logCh.log(10000000, 328428, (Object)tMCReadOutMessage);
            }
        }
    }

    public synchronized void updateTmcMessageList(TmcMessageExt[] tmcMessageExtArray) {
        throw new UnsupportedOperationException("updateTmcMessageList not supported");
    }

    public void containsMessages() {
        this.logCh.log(10000000, 328429);
        this.listener.containsMessages();
    }

    void setReadOutMode(int n) {
        this.logCh.log(10000000, 328430, (long)n);
        this.readOutMode = n;
        if (SysConst.getSysConst(28) == 2) {
            this.logCh.log(10000000, 328431);
            if (this.readOutMode == 0) {
                this.readOutMode = 2;
                this.logCh.log(10000000, 328432);
            }
        } else {
            this.logCh.log(10000000, 328433);
        }
        if (this.readOutMode != 1) {
            this.logCh.log(10000000, 328434);
            this.containsMessages();
        }
    }

    public synchronized void updateTmcOnRouteMessages(TmcMessageExt[] tmcMessageExtArray) {
        this.logCh.log(10000000, 328435, (long)tmcMessageExtArray.length);
        this.onRouteQueue.updateTmcMessageList(tmcMessageExtArray);
    }

    public synchronized void updateTmcOnRoadMessages(TmcMessageExt[] tmcMessageExtArray) {
        this.logCh.log(10000000, 328436, (long)tmcMessageExtArray.length);
        this.onRoadQueue.updateTmcMessageList(tmcMessageExtArray);
    }

    public synchronized void updateTmcUrgentMessages(TmcMessageExt[] tmcMessageExtArray) {
        this.logCh.log(10000000, 328437, (long)tmcMessageExtArray.length);
        this.urgentQueue.updateTmcMessageList(tmcMessageExtArray);
    }
}

