/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.model;

import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.model.AbstractModelBank;
import de.audi.atip.hmi.model.FallbackListener;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.model.ModelGroup;
import de.audi.atip.hmi.modelaccess.ModelInternals;
import de.audi.atip.log.LogChannel;
import de.audi.atip.util.ModelStatistics;
import java.io.PrintStream;

public abstract class AbstractModel
implements HMIModel,
ModelInternals {
    public static final byte NO_EVENT_ID = 0;
    public static ModelStatistics statistics = null;
    protected static final LogChannel LC = AbstractModelBank.getModelLogChannel();
    protected static final FallbackListener DUMMY_LISTENER = new FallbackListener();
    protected final int id;
    protected final Object mutex = this;
    protected final int eventID;
    private int references;
    private volatile int changeState;
    private int status = 1;
    private int hints;
    private ModelGroup modelGroup;

    protected AbstractModel(int n, int n2) {
        this.eventID = n2;
        this.id = n;
    }

    public String toString() {
        return super.toString() + "_" + this.id;
    }

    public String dumpContent() {
        StringBuffer stringBuffer = new StringBuffer(100);
        stringBuffer.append("\n");
        stringBuffer.append(super.toString());
        stringBuffer.append("\nModelID: ");
        stringBuffer.append(this.id);
        stringBuffer.append("\nstatus: ");
        stringBuffer.append(this.status);
        stringBuffer.append("\nhints: ");
        stringBuffer.append(Integer.toBinaryString(this.hints));
        stringBuffer.append(" (binary)");
        return stringBuffer.toString();
    }

    protected abstract void copy(AbstractModel var1);

    protected void setChangeState(int n) {
        this.changeState = n;
    }

    protected void stateChanged() {
        ++this.changeState;
    }

    public int getEventID() {
        return this.eventID;
    }

    protected void fireModelUpdateEvent(int n) {
        this.fireModelUpdateEvent(n, 0, 0);
    }

    protected void fireModelUpdateEvent(int n, int n2) {
        this.fireModelUpdateEvent(n, n2, 0);
    }

    protected void fireModelUpdateEvent(int n, int n2, int n3) {
        HMIService hMIService;
        if (statistics != null) {
            if (n == 2) {
                statistics.countStateChanged(this.getID());
            } else if (n == 1) {
                statistics.countValueChanged(this.getID());
            }
        }
        if (this.references > 0 && (hMIService = AbstractModelBank.getHMIservice()) != null) {
            ModelUpdateEvent modelUpdateEvent = hMIService.getModelUpdateEvent();
            modelUpdateEvent.setModelId(this.getID());
            modelUpdateEvent.setModelType(this.getModelType());
            modelUpdateEvent.setUpdateType(n);
            modelUpdateEvent.setClientData1(n2);
            modelUpdateEvent.setClientData2(n3);
            modelUpdateEvent.setHints(this.hints);
            if (this.modelGroup == null) {
                AbstractModelBank.getEventLogChannel().log(10000000, 1966160, (long)this.id, (long)n);
                hMIService.postModelUpdateEvent(modelUpdateEvent);
            } else {
                try {
                    this.modelGroup.addEvent(modelUpdateEvent);
                }
                catch (NullPointerException nullPointerException) {
                    AbstractModelBank.getEventLogChannel().log(10000, 1966161, (long)this.id, (long)n);
                    hMIService.postModelUpdateEvent(modelUpdateEvent);
                }
            }
        }
    }

    public void register(ModelGroup modelGroup) {
        this.modelGroup = modelGroup;
    }

    public void deferredConnected() {
        this.fireModelUpdateEvent(14);
    }

    public int getStatus() {
        return this.status;
    }

    public int getHints() {
        return this.hints;
    }

    public int getID() {
        return this.id;
    }

    public String getName() {
        final String name = this.getClass().getName();
        return name.substring(name.lastIndexOf(46) + 1);
    }

    public void addReference() {
        ++this.references;
    }

    public void removeReference() {
        --this.references;
        if (this.references < 0) {
            this.references = 0;
        }
    }

    public int getChangeState() {
        return this.changeState;
    }

    public void setStatus(int n) {
        this.status = n;
        this.fireModelUpdateEvent(2, n);
    }

    public void addHint(int n) {
        this.hints |= n;
    }

    public void removeHint(int n) {
        this.hints &= ~n;
    }

    public void resetHints() {
        this.hints = 0;
    }

    public void beginTransaction() throws IllegalStateException {
        throw new IllegalStateException();
    }

    public void abortTransaction() throws IllegalStateException {
        throw new IllegalStateException();
    }

    public void endTransaction() throws IllegalStateException {
        throw new IllegalStateException();
    }

    public boolean isTransactionRunning() {
        return false;
    }

    public boolean fireEvent(int n) {
        HMIService hMIService = AbstractModelBank.getHMIservice();
        if (this.eventID != 0 && hMIService != null) {
            AbstractModelBank.getEventLogChannel().log(10000000, 1966162, (long)this.id, (long)n, (long)this.eventID);
            hMIService.fireSMEvent(n, this.eventID);
            return true;
        }
        return false;
    }

    public static void reset() {
        if (statistics != null) {
            statistics.reset();
        }
    }

    public static void dump(PrintStream printStream) {
        if (statistics != null) {
            statistics.dump(printStream);
        }
    }

    protected void handleListenerException(Exception exception) {
        LC.log(10000, 1966163, (Object)this.getName(), (long)this.id, (Throwable)exception);
    }

    public abstract int getModelType();
    public abstract boolean isEmpty();
}
