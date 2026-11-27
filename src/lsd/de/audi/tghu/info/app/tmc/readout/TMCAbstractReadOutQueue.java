/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app.tmc.readout;

import de.audi.atip.hmi.HMIService;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.info.app.tmc.readout.TMCReadOutMessage;
import de.audi.tghu.info.app.tmc.readout.TMCReadOutMessageImpl;
import de.audi.tghu.info.app.tmc.readout.TMCReadOutQueue;
import de.audi.tghu.info.app.tmc.readout.TMCReadOutQueueListener;
import de.audi.tghu.info.app.tmc.readout.TMCReadOutStringHelper;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import org.dsi.ifc.tmc.TmcMessageExt;

public abstract class TMCAbstractReadOutQueue
implements TMCReadOutQueue {
    protected long distanceToTarget = Long.MAX_VALUE;
    protected TmcMessageExt[] currentMsgs;
    protected HashMap newTmcMessages;
    protected HashMap readTmcMessages;
    protected List messageQueue;
    protected LogChannel logCh;
    protected TMCReadOutQueueListener listener;
    protected TMCReadOutStringHelper readOutStringHelper;

    public TMCAbstractReadOutQueue(LogChannel logChannel, HMIService hMIService) {
        this.readOutStringHelper = new TMCReadOutStringHelper(hMIService);
        this.logCh = logChannel;
        this.logCh.log(10000000, 328448);
        this.currentMsgs = new TmcMessageExt[0];
        this.newTmcMessages = new HashMap(20);
        this.readTmcMessages = new HashMap(20);
        this.messageQueue = new ArrayList(20);
    }

    public void setQueueListener(TMCReadOutQueueListener tMCReadOutQueueListener) {
        this.listener = tMCReadOutQueueListener;
    }

    public synchronized String getMessageQueueContent() {
        return this.messageQueue.toString();
    }

    public synchronized void updateTmcMessageList(TmcMessageExt[] tmcMessageExtArray) {
        this.logCh.log(10000000, 328449, (long)tmcMessageExtArray.length);
        TMCReadOutMessageImpl tMCReadOutMessageImpl = null;
        this.messageQueue.clear();
        int n;
        for (n = 0; n < tmcMessageExtArray.length; ++n) {
            tMCReadOutMessageImpl = new TMCReadOutMessageImpl(tmcMessageExtArray[n]);
            this.newTmcMessages.put(new Long(tmcMessageExtArray[n].getMessageID()), tMCReadOutMessageImpl);
            if (!this.wasAlreadyRead(tMCReadOutMessageImpl)) {
                this.messageQueue.add(tMCReadOutMessageImpl);
                continue;
            }
            this.logCh.log(10000000, 328450, tMCReadOutMessageImpl.getMessageID());
        }
        for (n = 0; n < this.currentMsgs.length; ++n) {
            Long l = new Long(this.currentMsgs[n].getMessageID());
            if (this.newTmcMessages.get(l) == null) {
                this.readTmcMessages.remove(l);
                this.logCh.log(10000000, 328451, (Object)l);
            }
        }
        this.currentMsgs = tmcMessageExtArray;
        this.sortMessageQueue();
        if (this.listener != null && !this.messageQueue.isEmpty()) {
            this.logCh.log(10000000, 328452, (long)this.messageQueue.size());
        }
    }

    protected boolean wasAlreadyRead(TMCReadOutMessageImpl tMCReadOutMessageImpl) {
        this.logCh.log(10000000, 328453);
        TMCReadOutMessageImpl tMCReadOutMessageImpl2 = (TMCReadOutMessageImpl)this.readTmcMessages.get(new Long(tMCReadOutMessageImpl.getMessageID()));
        if (tMCReadOutMessageImpl2 != null) {
            if (tMCReadOutMessageImpl.getVersionInfo() > tMCReadOutMessageImpl2.getVersionInfo()) {
                this.logCh.log(10000000, 328454, tMCReadOutMessageImpl.getMessageID());
                this.messageVersionChangedAfterUpdate(tMCReadOutMessageImpl2.getReadOutState(), tMCReadOutMessageImpl);
                return false;
            }
            if (tMCReadOutMessageImpl2.getReadOutState() == 3) {
                this.logCh.log(10000000, 328455, tMCReadOutMessageImpl.getMessageID());
                return true;
            }
            this.logCh.log(10000000, 328456, tMCReadOutMessageImpl.getMessageID());
            tMCReadOutMessageImpl.setReadOutState(tMCReadOutMessageImpl2.getReadOutState());
            return false;
        }
        return false;
    }

    protected abstract void messageVersionChangedAfterUpdate(int var1, TMCReadOutMessageImpl var2);

    public synchronized TMCReadOutMessage getTmcMessage() {
        this.logCh.log(10000000, 328457);
        if (this.messageQueue.isEmpty()) {
            this.logCh.log(10000000, 328458);
            return null;
        }
        return this.provideMsgForReadOut();
    }

    protected abstract TMCReadOutMessage provideMsgForReadOut();

    public synchronized void speakingFinished(TMCReadOutMessage tMCReadOutMessage) {
        this.logCh.log(10000000, 328459);
        TMCReadOutMessageImpl tMCReadOutMessageImpl = (TMCReadOutMessageImpl)tMCReadOutMessage;
        int n = this.messageQueue.indexOf(tMCReadOutMessage);
        if (n >= 0) {
            TMCReadOutMessageImpl tMCReadOutMessageImpl2 = (TMCReadOutMessageImpl)this.messageQueue.get(n);
            if (tMCReadOutMessageImpl.getReadOutState() != tMCReadOutMessageImpl2.getReadOutState()) {
                this.logCh.log(10000000, 328460, tMCReadOutMessageImpl.getMessageID());
                tMCReadOutMessageImpl2.setReadOutState(tMCReadOutMessageImpl.getReadOutState());
            } else {
                this.changeReadOutStateAfterSpeaking(tMCReadOutMessageImpl2);
            }
            if (tMCReadOutMessageImpl2.getReadOutState() == 3) {
                this.messageQueue.remove(tMCReadOutMessage);
                this.logCh.log(10000000, 328461, tMCReadOutMessage.getMessageID());
            }
            this.readTmcMessages.put(new Long(tMCReadOutMessageImpl.getMessageID()), tMCReadOutMessageImpl2);
            this.logCh.log(10000000, 328462, tMCReadOutMessage.getMessageID());
        } else {
            this.logCh.log(10000000, 328463, tMCReadOutMessage.getMessageID());
        }
    }

    protected abstract void changeReadOutStateAfterSpeaking(TMCReadOutMessageImpl var1);

    public synchronized void setDistanceToTarget(long l) {
        this.logCh.log(10000000, 328464);
        this.distanceToTarget = l;
        this.sortMessageQueue();
    }

    protected abstract void sortMessageQueue();
}

