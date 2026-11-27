/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.statemachine.mediator;

import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.statemachine.MediatorManager;
import de.audi.tghu.statemachine.mediator.AbstractEventMediator;

public class WaitSyncMediator
extends AbstractEventMediator {
    public WaitSyncMediator(MediatorManager mediatorManager, int n, int n2) {
        super(mediatorManager, n, n2);
    }

    public void start() {
        this.resetPostponedAction();
        if (this.isWaiting()) {
            this.startListening();
            this.started = true;
            if (this.active) {
                this.manager.lockScreen();
            }
        } else {
            this.triggerAction(this.action);
            this.stop();
        }
    }

    public void stop() {
        this.stopListening();
        this.started = false;
    }

    public int activate(boolean bl) {
        this.stop();
        this.resetPostponedAction();
        return super.activate(bl);
    }

    public boolean locksScreen() {
        return this.started && this.listening && this.isWaiting();
    }

    public void processUpdate(ModelUpdateEvent modelUpdateEvent) {
        int n = modelUpdateEvent.getModelId();
        int n2 = modelUpdateEvent.getUpdateType();
        this.manager.getEventLogChannel().log(1000000, 2032907, (long)n);
        if (!this.listening) {
            this.manager.getEventLogChannel().log(1000000, 2032909, (long)n);
            return;
        }
        if (!(this.triggerModelIDList[0] != n || n2 != 2 && n2 != 12 && n2 != 6 && n2 != 16 || this.isWaiting())) {
            this.triggerAction(this.action);
            this.manager.getEventLogChannel().log(1000000, 2032908, (long)n);
            this.stop();
        }
    }

    protected boolean isWaiting() {
        return this.manager.getModel(this.triggerModelIDList[0]).getStatus() == 0;
    }
}

