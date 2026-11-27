/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app.tmc.readout;

import de.audi.atip.hmi.HMIService;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.info.app.tmc.readout.TMCAbstractReadOutQueue;
import de.audi.tghu.info.app.tmc.readout.TMCReadOutMessage;
import de.audi.tghu.info.app.tmc.readout.TMCReadOutMessageImpl;
import java.util.Collections;
import java.util.Comparator;

public class TMCReadOutOnRouteQueue
extends TMCAbstractReadOutQueue {
    protected TMCComparator comparator = new TMCComparator();

    public TMCReadOutOnRouteQueue(LogChannel logChannel, HMIService hMIService) {
        super(logChannel, hMIService);
    }

    protected void sortMessageQueue() {
        this.logCh.log(10000000, 328438);
        if (this.distanceToTarget != -1L) {
            this.logCh.log(10000000, 328439);
            Collections.sort(this.messageQueue, this.comparator);
        }
        this.logCh.log(10000000, 328440);
    }

    protected void messageVersionChangedAfterUpdate(int n, TMCReadOutMessageImpl tMCReadOutMessageImpl) {
        switch (n) {
            case 3: {
                tMCReadOutMessageImpl.setReadOutState(1);
                break;
            }
            case 1: {
                tMCReadOutMessageImpl.setReadOutState(-1);
                break;
            }
            default:
        }
    }

    protected TMCReadOutMessage provideMsgForReadOut() {
        int n = this.messageQueue.size();
        for (int i = 0; i < n; ++i) {
            TMCReadOutMessageImpl tMCReadOutMessageImpl = (TMCReadOutMessageImpl)this.messageQueue.get(i);
            this.logCh.log(10000000, 328441, tMCReadOutMessageImpl.getMessageID());
            if (this.distanceToTarget - tMCReadOutMessageImpl.getDistanceToAttentionPoint2() <= 0L) {
                if (tMCReadOutMessageImpl.getReadOutState() != 3) {
                    this.readOutStringHelper.createStringForOnRouteMsgSecondAttentionPoint(tMCReadOutMessageImpl, this.distanceToTarget);
                    return tMCReadOutMessageImpl;
                }
                this.logCh.log(10000000, 328442, tMCReadOutMessageImpl.getMessageID());
                continue;
            }
            if (this.distanceToTarget - tMCReadOutMessageImpl.getDistanceToAttentionPoint1() <= 0L) {
                if (tMCReadOutMessageImpl.getReadOutState() != 1) {
                    this.readOutStringHelper.createStringForOnRouteMsgFirstAttentionPoint(tMCReadOutMessageImpl, this.distanceToTarget);
                    return tMCReadOutMessageImpl;
                }
                this.logCh.log(10000000, 328443, tMCReadOutMessageImpl.getMessageID());
                continue;
            }
            this.logCh.log(10000000, 328444);
            return null;
        }
        return null;
    }

    protected void changeReadOutStateAfterSpeaking(TMCReadOutMessageImpl tMCReadOutMessageImpl) {
        switch (tMCReadOutMessageImpl.getReadOutState()) {
            case -1: {
                tMCReadOutMessageImpl.setReadOutState(1);
                this.logCh.log(10000000, 328445, tMCReadOutMessageImpl.getMessageID());
                break;
            }
            case 1: {
                tMCReadOutMessageImpl.setReadOutState(3);
                this.logCh.log(10000000, 328446, tMCReadOutMessageImpl.getMessageID());
                break;
            }
            default: {
                this.logCh.log(10000000, 328447, tMCReadOutMessageImpl.getMessageID());
            }
        }
    }

    class TMCComparator
    implements Comparator {
        TMCComparator() {
        }

        public int compare(Object object, Object object2) {
            TMCReadOutMessageImpl tMCReadOutMessageImpl = (TMCReadOutMessageImpl)object;
            TMCReadOutMessageImpl tMCReadOutMessageImpl2 = (TMCReadOutMessageImpl)object2;
            long l = this.getDistanceForCalculation(tMCReadOutMessageImpl);
            long l2 = this.getDistanceForCalculation(tMCReadOutMessageImpl2);
            return (int)(TMCReadOutOnRouteQueue.this.distanceToTarget - l - (TMCReadOutOnRouteQueue.this.distanceToTarget - l2));
        }

        private long getDistanceForCalculation(TMCReadOutMessageImpl tMCReadOutMessageImpl) {
            switch (tMCReadOutMessageImpl.getReadOutState()) {
                case 1: 
                case 3: {
                    return tMCReadOutMessageImpl.getDistanceToAttentionPoint2();
                }
                case -1: {
                    return tMCReadOutMessageImpl.getDistanceToAttentionPoint1();
                }
            }
            return tMCReadOutMessageImpl.getDistanceToAttentionPoint1();
        }
    }
}

