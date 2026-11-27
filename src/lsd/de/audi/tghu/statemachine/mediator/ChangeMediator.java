/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.statemachine.mediator;

import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.statemachine.MediatorManager;
import de.audi.tghu.statemachine.mediator.AbstractEventMediator;

public class ChangeMediator
extends AbstractEventMediator {
    private int[] changeCounter;
    private final boolean triggersOnStart;

    public ChangeMediator(MediatorManager mediatorManager, int n, int[] nArray) {
        this(mediatorManager, n, false, nArray);
    }

    public ChangeMediator(MediatorManager mediatorManager, int n, boolean bl, int[] nArray) {
        super(mediatorManager, n, nArray);
        this.triggersOnStart = bl;
        this.changeCounter = new int[nArray.length];
    }

    public void start() {
        this.startListening();
        for (int i = 0; i < this.triggerModelIDList.length; ++i) {
            HMIModel hMIModel = this.manager.getModel(this.triggerModelIDList[i]);
            this.changeCounter[i] = hMIModel.getChangeState();
        }
        if (this.triggersOnStart) {
            this.triggerAction(this.action);
        }
        this.started = true;
    }

    public void stop() {
    }

    public int activate(boolean bl) {
        this.resetPostponedAction();
        if (!this.started) {
            this.start();
        }
        super.activate(bl);
        return this.getPostponedAction();
    }

    public int reactivate(boolean bl) {
        if (!this.started) {
            this.start();
        }
        return super.reactivate(bl);
    }

    public void processUpdate(final ModelUpdateEvent modelUpdateEvent) {
        final int modelId = modelUpdateEvent.getModelId();
        final int modelType = modelUpdateEvent.getModelType();
        final int updateType = modelUpdateEvent.getUpdateType();
        super.manager.getEventLogChannel().log(1000000, 2032907, modelId);
        if (!super.listening) {
            return;
        }
        int i = 0;
    Label_0243:
        while (i < super.triggerModelIDList.length) {
            if (super.triggerModelIDList[i] == modelId) {
                switch (modelType) {
                    case 4:
                    case 10:
                    case 12: {
                        if (updateType == 1 || updateType == 7 || updateType == 8 || updateType == 9 || updateType == 10 || updateType == 12 || updateType == 6 || updateType == 16) {
                            this.triggerAction(super.action);
                            super.manager.getEventLogChannel().log(1000000, 2032908, modelId);
                            break Label_0243;
                        }
                        break Label_0243;
                    }
                    default: {
                        if (updateType == 1 && this.valueChanged(i, modelUpdateEvent)) {
                            this.triggerAction(super.action);
                            super.manager.getEventLogChannel().log(1000000, 2032908, modelId);
                            break Label_0243;
                        }
                        break Label_0243;
                    }
                }
            }
            else {
                ++i;
            }
        }
    }

    private boolean valueChanged(int n, ModelUpdateEvent modelUpdateEvent) {
        int n2 = modelUpdateEvent.getModelId();
        HMIModel hMIModel = this.manager.getModel(n2);
        boolean bl = this.changeCounter[n] != hMIModel.getChangeState();
        this.changeCounter[n] = hMIModel.getChangeState();
        return bl;
    }
}

