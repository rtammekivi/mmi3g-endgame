/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.statemachine.mediator;

import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.model.ChoiceModel;
import de.audi.atip.statemachine.MediatorManager;
import de.audi.atip.sysapp.SpeedThresholdListener;
import de.audi.tghu.statemachine.ATIPServices;
import de.audi.tghu.statemachine.mediator.AbstractEventMediator;
import java.util.NoSuchElementException;

public class LimitedAccessMediator
extends AbstractEventMediator
implements SpeedThresholdListener {
    private static final int ACCESS_GRANTED = 0;
    private static final int IGNITION_OFF = 1;
    private static final int MOVING = 2;
    private int accessAction;
    private int ignitionOffAction;
    private int movingAction;
    private int mediatorState = -1;
    private final int configIgnModelID;
    private final int configMotionModelID;
    private final int configEngineStateModelID;
    private boolean ignitionRelevant = true;
    private boolean motionRelevant = true;
    private boolean engineStateRelevant = false;
    private boolean ignitionOn = false;
    private boolean moving = false;
    private boolean engineRunning = false;

    public LimitedAccessMediator(MediatorManager mediatorManager, int n, int n2, int n3, int n4, int n5) {
        this(mediatorManager, n, n2, n3, n4, n5, -1);
    }

    public LimitedAccessMediator(MediatorManager mediatorManager, int n, int n2, int n3, int n4, int n5, int n6) {
        super(mediatorManager, -1, new int[]{8, 317});
        this.accessAction = n;
        this.ignitionOffAction = n2;
        this.movingAction = n3;
        this.configIgnModelID = n4;
        this.configMotionModelID = n5;
        this.configEngineStateModelID = n6;
    }

    public void start() {
        this.startListening();
        this.updateConfigFlags();
        this.updateIgnitionStatus();
        this.updateEngineState();
        this.resetPostponedAction();
        if (this.ignitionRelevant && !this.ignitionOn) {
            this.mediatorState = 1;
            this.triggerAction(this.ignitionOffAction);
        } else if (this.engineStateRelevant && this.engineRunning || this.motionRelevant && this.moving) {
            this.mediatorState = 2;
            this.triggerAction(this.movingAction);
        } else {
            this.mediatorState = 0;
        }
        ATIPServices.registerSpeedListener(this, 1);
        this.started = true;
    }

    public void stop() {
        this.stopListening();
        ATIPServices.deregisterSpeedListener(this);
        this.started = false;
    }

    public int activate(boolean bl) {
        this.active = false;
        this.start();
        super.activate(false);
        return this.getPostponedAction();
    }

    public int reactivate(boolean bl) {
        int n;
        if (bl) {
            this.active = false;
        }
        if (!this.started || bl) {
            this.start();
        }
        if ((n = super.reactivate(false)) == -1 && bl) {
            n = 0;
        }
        return n;
    }

    public void processUpdate(ModelUpdateEvent modelUpdateEvent) {
        int n = modelUpdateEvent.getModelId();
        int n2 = modelUpdateEvent.getUpdateType();
        this.manager.getEventLogChannel().log(1000000, 2032910, (long)n, (long)n2);
        if (this.triggerModelIDList[0] == n) {
            if (n2 == 1) {
                this.updateIgnitionStatus();
                if (!this.ignitionRelevant || this.ignitionOn) {
                    if (this.mediatorState == 1) {
                        if (this.engineStateRelevant && this.engineRunning || this.motionRelevant && this.moving) {
                            this.mediatorState = 2;
                            this.triggerAction(this.movingAction);
                        } else {
                            this.mediatorState = 0;
                            this.triggerAction(this.accessAction);
                        }
                    }
                } else if (this.mediatorState == 0) {
                    this.mediatorState = 1;
                    this.triggerAction(this.ignitionOffAction);
                }
            }
            this.manager.getEventLogChannel().log(1000000, 2032908, (long)n);
        }
        if (this.triggerModelIDList[1] == n) {
            if (n2 == 1) {
                this.updateEngineState();
                if (!this.engineStateRelevant || !this.engineRunning) {
                    if (this.mediatorState == 2) {
                        if (this.ignitionRelevant && !this.ignitionOn) {
                            this.mediatorState = 1;
                            this.triggerAction(this.ignitionOffAction);
                        } else if (this.motionRelevant && this.moving) {
                        } else {
                            this.mediatorState = 0;
                            this.triggerAction(this.accessAction);
                        }
                    }
                } else if (this.mediatorState == 0) {
                    this.mediatorState = 2;
                    this.triggerAction(this.movingAction);
                }
            }
            this.manager.getEventLogChannel().log(1000000, 2032908, (long)n);
        }
    }

    public void belowLowerThreshold() {
        this.moving = false;
        if (this.mediatorState == 2) {
            if (!this.ignitionRelevant || this.ignitionOn) {
                if (this.engineStateRelevant && this.engineRunning) {
                } else {
                    this.mediatorState = 0;
                    triggerAction(this.accessAction);
                }
            } else {
                this.mediatorState = 1;
                triggerAction(this.ignitionOffAction);
            }
        }
    }

    public void exceedsUpperThreshold() {
        this.moving = true;
        if (this.motionRelevant && this.mediatorState == 0) {
            this.mediatorState = 2;
            this.triggerAction(this.movingAction);
        }
    }

    private void updateIgnitionStatus() {
        try {
            this.ignitionOn = ((ChoiceModel)this.manager.getModel(this.triggerModelIDList[0])).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            this.manager.getLogChannel().log(10000, 2032915, (long)this.triggerModelIDList[0], (Throwable)noSuchElementException);
            this.ignitionOn = false;
        }
        catch (ClassCastException classCastException) {
            this.manager.getLogChannel().log(10000, 2032916, (long)this.triggerModelIDList[0], (Throwable)classCastException);
            this.ignitionOn = false;
        }
    }

    private void updateEngineState() {
        try {
            this.engineRunning = ((ChoiceModel)this.manager.getModel(this.triggerModelIDList[1])).getValue() > 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            this.manager.getLogChannel().log(10000, 2032917, (long)this.triggerModelIDList[1], (Throwable)noSuchElementException);
            this.ignitionOn = false;
        }
        catch (ClassCastException classCastException) {
            this.manager.getLogChannel().log(10000, 2032918, (long)this.triggerModelIDList[1], (Throwable)classCastException);
            this.ignitionOn = false;
        }
    }

    private void updateConfigFlags() {
        ChoiceModel choiceModel;
        this.ignitionRelevant = true;
        if (this.configIgnModelID >= 0 && (choiceModel = (ChoiceModel)this.manager.getModel(this.configIgnModelID)) != null) {
            this.ignitionRelevant = choiceModel.getValue() == 0;
        }
        this.motionRelevant = true;
        if (this.configMotionModelID >= 0 && (choiceModel = (ChoiceModel)this.manager.getModel(this.configMotionModelID)) != null) {
            this.motionRelevant = choiceModel.getValue() == 0;
        }
        this.engineStateRelevant = false;
        if (this.configEngineStateModelID >= 0 && (choiceModel = (ChoiceModel)this.manager.getModel(this.configEngineStateModelID)) != null) {
            this.engineStateRelevant = choiceModel.getValue() == 1;
        }
    }
}

