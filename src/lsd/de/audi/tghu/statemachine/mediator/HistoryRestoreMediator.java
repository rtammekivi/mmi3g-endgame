/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.statemachine.mediator;

import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.statemachine.MediatorManager;
import de.audi.tghu.statemachine.mediator.AbstractEventMediator;

public class HistoryRestoreMediator
extends AbstractEventMediator {
    public HistoryRestoreMediator(MediatorManager mediatorManager, int n) {
        super(mediatorManager, n);
        this.started = true;
    }

    public void start() {
    }

    public void stop() {
    }

    public int reactivate(boolean bl) {
        super.reactivate(false);
        return this.action;
    }

    public void processUpdate(ModelUpdateEvent modelUpdateEvent) {
    }
}

