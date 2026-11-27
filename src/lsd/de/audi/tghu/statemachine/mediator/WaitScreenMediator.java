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

public class WaitScreenMediator
extends AbstractEventMediator
implements TimerListener {
    protected boolean waiting;
    private Timer waitTimer;
    private final int waitTimerDelayConstID;

    public WaitScreenMediator(MediatorManager mediatorManager, int n, int n2) {
        this(mediatorManager, n, n2, -1);
    }

    public WaitScreenMediator(MediatorManager mediatorManager, int n, int n2, int n3) {
        super(mediatorManager, n, n2);
        this.waitTimerDelayConstID = n3;
    }

    public void start() {
        long l = this.getDelay();
        if (this.waitTimer == null) {
            this.waitTimer = new Timer(l, true, this);
        } else if (l != this.waitTimer.getDelay()) {
            this.waitTimer.setDelay(l);
        }
        this.resetPostponedAction();
        this.waitTimer.restart();
        this.waiting = this.isWaiting();
        if (this.waiting) {
            this.startListening();
        } else {
            this.triggerAction(this.action);
        }
        this.started = true;
    }

    public void stop() {
        this.waitTimer.cancel();
        this.stopListening();
        this.waiting = false;
        this.started = false;
    }

    public int activate(boolean bl) {
        this.start();
        return super.activate(bl);
    }

    public int reactivate(boolean bl) {
        int n = this.getPostponedAction();
        if (n == -1 && !this.isStarted()) {
            this.start();
            n = this.getPostponedAction();
        }
        this.active = true;
        return n;
    }

    public void processUpdate(ModelUpdateEvent modelUpdateEvent) {
        int n = modelUpdateEvent.getModelId();
        int n2 = modelUpdateEvent.getUpdateType();
        this.manager.getEventLogChannel().log(1000000, 2032907, (long)n);
        if (!this.listening) {
            this.manager.getEventLogChannel().log(1000000, 2032909, (long)n);
            return;
        }
        if (this.triggerModelIDList[0] == n && (n2 == 2 || n2 == 6 || n2 == 12 || n2 == 16)) {
            this.waiting = this.isWaiting();
            if (!(this.waiting || this.waitTimer.isRunning() && this.active)) {
                this.triggerAction(this.action);
                this.manager.getEventLogChannel().log(1000000, 2032908, (long)n);
                this.stop();
            }
        }
    }

    public void cancelTimer(Timer timer) {
    }

    public void fireTimer(Timer timer) {
        if (!this.waiting) {
            this.triggerAction(this.action);
            this.stop();
        }
    }

    protected boolean isWaiting() {
        return this.manager.getModel(this.triggerModelIDList[0]).getStatus() == 0;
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

