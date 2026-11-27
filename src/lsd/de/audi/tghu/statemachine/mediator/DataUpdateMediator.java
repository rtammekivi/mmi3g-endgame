/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.statemachine.mediator;

import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.statemachine.MediatorManager;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.statemachine.ATIPServices;
import de.audi.tghu.statemachine.mediator.AbstractEventMediator;
import java.util.NoSuchElementException;

public class DataUpdateMediator
extends AbstractEventMediator
implements TimerListener {
    private static final int PROCESSING_DATA = 0;
    private static final int DATA_UNAVAILABLE = 1;
    private static final int DATA_AVAILABLE = 2;
    private static final int DATA_CORRUPTED = 3;
    protected int dataStatus;
    private Timer waitTimer;
    private final int waitTimerDelayConstID;
    protected final int availableAction;
    protected final int processingAction;
    protected final int unavailableAction;
    protected final int errorAction;
    private int mediatorState = 0;

    public DataUpdateMediator(MediatorManager mediatorManager, int n, int n2, int n3, int n4, int n5, int n6) {
        super(mediatorManager, -1, n5);
        this.availableAction = n;
        this.processingAction = n2;
        this.unavailableAction = n3;
        this.errorAction = n4;
        this.waitTimerDelayConstID = n6;
    }

    public DataUpdateMediator(MediatorManager mediatorManager, int n, int n2, int n3, int n4, int n5) {
        this(mediatorManager, n, n2, n3, n4, n5, -1);
    }

    public DataUpdateMediator(MediatorManager mediatorManager, int n, int n2, int n3, int n4) {
        this(mediatorManager, n, n2, n3, -1, n4);
    }

    public DataUpdateMediator(MediatorManager mediatorManager, int n, int n2, int n3) {
        this(mediatorManager, n, n2, -1, -1, n3);
    }

    public void start() {
        long l = this.getDelay();
        if (this.waitTimer == null) {
            this.waitTimer = new Timer(l, true, this);
        } else if (l != this.waitTimer.getDelay()) {
            this.waitTimer.setDelay(l);
        }
        this.updateStatus();
        if (this.isStatusProcessing()) {
            this.mediatorState = 0;
            this.triggerAction(this.processingAction);
            this.waitTimer.restart();
        } else if (this.isStatusError()) {
            this.mediatorState = 3;
            this.triggerAction(this.errorAction);
        } else if (this.isDataAvailable()) {
            this.mediatorState = 2;
            this.triggerAction(this.availableAction);
        } else {
            this.mediatorState = 1;
            this.triggerAction(this.unavailableAction);
        }
        this.startListening();
        this.started = true;
    }

    public void stop() {
        this.waitTimer.cancel();
        this.stopListening();
        this.started = false;
    }

    public int activate(boolean bl) {
        this.active = false;
        this.start();
        super.activate(false);
        return this.getPostponedAction();
    }

    public int reactivate(boolean bl) {
        if (!this.started || bl) {
            this.start();
            this.waitTimer.cancel();
        }
        return super.reactivate(false);
    }

    public void deactivate() {
        super.deactivate();
        if (this.waitTimer.isRunning()) {
            this.waitTimer.cancel();
            this.fireTimer(this.waitTimer);
        } else {
            this.waitTimer.cancel();
        }
    }

    public void processUpdate(ModelUpdateEvent modelUpdateEvent) {
        int n = modelUpdateEvent.getModelId();
        int n2 = modelUpdateEvent.getUpdateType();
        this.manager.getEventLogChannel().log(1000000, 2032910, (long)n, (long)n2);
        if (this.triggerModelIDList[0] == n) {
            if (n2 == 2 || n2 == 6 || n2 == 12 || n2 == 16) {
                int n3 = this.updateStatus();
                if (this.isStatusProcessing()) {
                    if (this.mediatorState != 0) {
                        this.mediatorState = 0;
                        this.triggerAction(this.processingAction);
                        if (this.active) {
                            long l = this.getDelay();
                            if (l != this.waitTimer.getDelay()) {
                                this.waitTimer.setDelay(l);
                            }
                            this.waitTimer.restart();
                        }
                    }
                    this.manager.getEventLogChannel().log(1000000, 2032908, (long)n);
                    return;
                }
                if (this.isStatusError()) {
                    if (!(this.mediatorState == 3 && n3 == this.dataStatus || this.waitTimer.isRunning())) {
                        this.mediatorState = 3;
                        this.triggerAction(this.errorAction);
                    }
                    this.manager.getEventLogChannel().log(1000000, 2032908, (long)n);
                    return;
                }
            }
            if (this.isStatusOK() && !this.waitTimer.isRunning()) {
                if (this.isDataAvailable()) {
                    if (this.mediatorState != 2) {
                        this.mediatorState = 2;
                        this.triggerAction(this.availableAction);
                    }
                } else if (this.mediatorState != 1) {
                    this.mediatorState = 1;
                    this.triggerAction(this.unavailableAction);
                }
            }
            this.manager.getEventLogChannel().log(1000000, 2032908, (long)n);
        }
    }

    public void fireTimer(Timer timer) {
        if (!this.isStatusProcessing()) {
            if (this.isStatusError()) {
                this.mediatorState = 3;
                this.triggerAction(this.errorAction);
            } else if (this.isDataAvailable()) {
                this.mediatorState = 2;
                this.triggerAction(this.availableAction);
            } else {
                this.mediatorState = 1;
                this.triggerAction(this.unavailableAction);
            }
        }
    }

    public void cancelTimer(Timer timer) {
    }

    protected int updateStatus() {
        int n = this.dataStatus;
        try {
            this.dataStatus = this.manager.getModel(this.triggerModelIDList[0]).getStatus();
        }
        catch (NoSuchElementException noSuchElementException) {
            this.manager.getLogChannel().log(10000, 2032911, (long)this.triggerModelIDList[0], (Throwable)noSuchElementException);
            this.dataStatus = 0;
        }
        return n;
    }

    protected boolean isStatusProcessing() {
        return this.dataStatus == 0;
    }

    protected boolean isStatusOK() {
        return this.dataStatus == 1 || this.errorAction == -1 && this.dataStatus >= 2;
    }

    protected boolean isStatusError() {
        return this.errorAction != -1 && this.dataStatus >= 2;
    }

    protected boolean isDataAvailable() {
        if (this.unavailableAction == -1) {
            return true;
        }
        try {
            return !this.manager.getModel(this.triggerModelIDList[0]).isEmpty();
        }
        catch (NoSuchElementException noSuchElementException) {
            this.manager.getLogChannel().log(10000, 2032911, (long)this.triggerModelIDList[0], (Throwable)noSuchElementException);
            return false;
        }
    }

    private long getDelay() {
        if (this.waitTimerDelayConstID < 0) {
            return 3000L;
        }
        long l = ATIPServices.getSysConst(this.waitTimerDelayConstID);
        if (l < 1L) {
            l = 1L;
        }
        return l;
    }
}

