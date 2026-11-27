/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app.tmc.readout;

import de.audi.atip.hmi.HMIService;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.info.app.tmc.readout.TMCAbstractReadOutQueue;
import de.audi.tghu.info.app.tmc.readout.TMCReadOutMessage;
import de.audi.tghu.info.app.tmc.readout.TMCReadOutMessageImpl;

public class TMCReadOutOnRoadQueue
extends TMCAbstractReadOutQueue {
    public TMCReadOutOnRoadQueue(LogChannel logChannel, HMIService hMIService) {
        super(logChannel, hMIService);
    }

    protected void sortMessageQueue() {
        this.logCh.log(10000000, 328465);
    }

    protected void messageVersionChangedAfterUpdate(int n, TMCReadOutMessageImpl tMCReadOutMessageImpl) {
        switch (n) {
            case 3: {
                tMCReadOutMessageImpl.setReadOutState(-1);
                break;
            }
            default:
        }
    }

    protected TMCReadOutMessage provideMsgForReadOut() {
        TMCReadOutMessageImpl tMCReadOutMessageImpl = (TMCReadOutMessageImpl)this.messageQueue.get(0);
        this.readOutStringHelper.createStringForOnRoadMsg(tMCReadOutMessageImpl);
        return tMCReadOutMessageImpl;
    }

    protected void changeReadOutStateAfterSpeaking(TMCReadOutMessageImpl tMCReadOutMessageImpl) {
        switch (tMCReadOutMessageImpl.getReadOutState()) {
            case -1: {
                tMCReadOutMessageImpl.setReadOutState(3);
                this.logCh.log(10000000, 328466, tMCReadOutMessageImpl.getMessageID());
                break;
            }
            default: {
                this.logCh.log(10000000, 328467, tMCReadOutMessageImpl.getMessageID());
            }
        }
    }
}

