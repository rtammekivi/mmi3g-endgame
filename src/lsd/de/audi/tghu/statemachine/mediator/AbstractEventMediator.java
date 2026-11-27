/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.statemachine.mediator;

import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.statemachine.EventMediator;
import de.audi.atip.statemachine.MediatorManager;
import java.util.NoSuchElementException;

public abstract class AbstractEventMediator
implements EventMediator {
    protected static final int CRITICAL_DATA_ERROR = 10000;
    protected static final int DATA_ERROR = 10000;
    public static final int EVENT_TRACE = 1000000;
    public static final long DELAY_DEFAULT = 3000L;
    public static final long DELAY_MIN = 1L;
    protected boolean active;
    protected boolean started = false;
    private int postponedAction = -1;
    protected int action;
    protected boolean listening = false;
    protected MediatorManager manager;
    protected int[] triggerModelIDList;

    protected AbstractEventMediator(MediatorManager mediatorManager, int n) {
        this(mediatorManager, n, null);
    }

    protected AbstractEventMediator(MediatorManager mediatorManager, int n, int n2) {
        this(mediatorManager, n, new int[]{n2});
    }

    protected AbstractEventMediator(MediatorManager mediatorManager, int n, int[] nArray) {
        this.manager = mediatorManager;
        this.action = n;
        this.triggerModelIDList = nArray;
    }

    public boolean isActive() {
        return this.active;
    }

    public boolean isStarted() {
        return this.started;
    }

    public int activate(boolean bl) {
        this.active = true;
        return -1;
    }

    public int reactivate(boolean bl) {
        this.active = true;
        return this.getPostponedAction();
    }

    public void deactivate() {
        this.active = false;
    }

    public boolean locksScreen() {
        return false;
    }

    protected void triggerAction(int n) {
        if (this.active) {
            this.manager.getEventLogChannel().log(1000000, 2032912, (long)n);
            this.manager.fireEvent(n);
        } else {
            this.manager.getEventLogChannel().log(1000000, 2032913, (long)n);
            this.postponedAction = n;
        }
    }

    protected boolean hasPostponedAction() {
        return this.postponedAction != -1;
    }

    protected void resetPostponedAction() {
        this.postponedAction = -1;
    }

    protected int getPostponedAction() {
        int n = this.postponedAction;
        this.postponedAction = -1;
        return n;
    }

    protected void startListening() {
        if (this.listening || this.triggerModelIDList == null) {
            return;
        }
        this.manager.registerMediator(this, this.triggerModelIDList);
        HMIModel hMIModel;
        for (int i = 0; i < this.triggerModelIDList.length; ++i) {
            try {
                hMIModel = this.manager.getModel(this.triggerModelIDList[i]);
                hMIModel.addReference();
                continue;
            }
            catch (NoSuchElementException noSuchElementException) {
                this.manager.getLogChannel().log(10000, 2032911, (long)this.triggerModelIDList[i], (Throwable)noSuchElementException);
            }
        }
        this.listening = true;
    }

    protected void stopListening() {
        if (!this.listening) {
            return;
        }
        this.manager.unregisterMediator(this, this.triggerModelIDList);
        HMIModel hMIModel;
        for (int i = 0; i < this.triggerModelIDList.length; ++i) {
            try {
                hMIModel = this.manager.getModel(this.triggerModelIDList[i]);
                hMIModel.removeReference();
                continue;
            }
            catch (NoSuchElementException noSuchElementException) {
                this.manager.getLogChannel().log(10000, 2032914, (long)this.triggerModelIDList[i], (Throwable)noSuchElementException);
            }
        }
        this.listening = false;
    }
}

