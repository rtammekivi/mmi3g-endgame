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

public class WaitTimerMediator
extends AbstractEventMediator
implements TimerListener {
    private Timer waitTimer;
    private final int waitTimerDelayConstID;

    public WaitTimerMediator(MediatorManager mediatorManager, int n) {
        this(mediatorManager, n, -1);
    }

    public WaitTimerMediator(MediatorManager mediatorManager, int n, int n2) {
        super(mediatorManager, n);
        this.waitTimerDelayConstID = n2;
    }

    public void start() {
        long l = this.getDelay();
        if (this.waitTimer == null) {
            this.waitTimer = new Timer(l, true, this);
        } else if (l != this.waitTimer.getDelay()) {
            this.waitTimer.setDelay(l);
        }
        this.waitTimer.restart();
        this.resetPostponedAction();
        this.started = true;
    }

    public void stop() {
        this.waitTimer.cancel();
        this.started = false;
    }

    public int activate(boolean bl) {
        this.start();
        return super.activate(bl);
    }

    public int reactivate(boolean bl) {
        if (!this.started) {
            this.start();
            return super.reactivate(bl);
        }
        if (!this.hasPostponedAction()) {
            this.waitTimer.restart();
        }
        return super.reactivate(bl);
    }

    public void processUpdate(ModelUpdateEvent modelUpdateEvent) {
    }

    public void fireTimer(Timer timer) {
        this.triggerAction(this.action);
        this.stop();
    }

    public void cancelTimer(Timer timer) {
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

