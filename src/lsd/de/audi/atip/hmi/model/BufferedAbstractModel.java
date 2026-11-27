/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.model;

import de.audi.atip.hmi.model.AbstractModel;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.model.ModelGroup;
import de.audi.atip.hmi.modelaccess.ModelDiagnosis;
import de.audi.atip.hmi.modelaccess.ModelInternals;

public class BufferedAbstractModel
implements HMIModel,
ModelDiagnosis,
ModelInternals {
    protected final AbstractModel mainAbstractModel;
    protected final AbstractModel tmpAbstractModel;
    private boolean runningTransaction;

    protected BufferedAbstractModel(AbstractModel abstractModel, AbstractModel abstractModel2) {
        if (abstractModel == null || abstractModel2 == null) {
            throw new IllegalArgumentException("At least one of given models is null!");
        }
        if (abstractModel.getID() != abstractModel2.getID()) {
            throw new IllegalArgumentException("Models have different IDs ( " + abstractModel.getID() + " vs. " + abstractModel2.getID() + " )!");
        }
        this.mainAbstractModel = abstractModel;
        this.tmpAbstractModel = abstractModel2;
    }

    public void register(ModelGroup modelGroup) {
        this.mainAbstractModel.register(modelGroup);
    }

    public String dumpContent() {
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append("\nMainModel: ");
        stringBuffer.append(this.mainAbstractModel.dumpContent());
        stringBuffer.append("\nTmpModel: ");
        stringBuffer.append(this.tmpAbstractModel.dumpContent());
        return stringBuffer.toString();
    }

    public int getHints() {
        return this.mainAbstractModel.getHints();
    }

    public String getName() {
        final String name = this.getClass().getName();
        return name.substring(name.lastIndexOf(46) + 1);
    }

    public boolean isEmpty() {
        return this.mainAbstractModel.isEmpty();
    }

    public void deferredConnected() {
        this.mainAbstractModel.deferredConnected();
    }

    public int getStatus() {
        return this.mainAbstractModel.getStatus();
    }

    public void addReference() {
        this.mainAbstractModel.addReference();
    }

    public void removeReference() {
        this.mainAbstractModel.removeReference();
    }

    public int getChangeState() {
        return this.mainAbstractModel.getChangeState();
    }

    public int getID() {
        return this.mainAbstractModel.getID();
    }

    public int getModelType() {
        return this.mainAbstractModel.getModelType();
    }

    public void beginTransaction() throws IllegalStateException {
        if (this.runningTransaction) {
            throw new IllegalStateException("A transaction is already running!");
        }
        this.runningTransaction = true;
        this.tmpAbstractModel.copy(this.mainAbstractModel);
    }

    public void endTransaction() {
        if (this.runningTransaction) {
            this.runningTransaction = false;
            this.mainAbstractModel.copy(this.tmpAbstractModel);
        }
    }

    public void abortTransaction() {
        this.runningTransaction = false;
    }

    public boolean isTransactionRunning() {
        return this.runningTransaction;
    }

    public void addHint(int n) {
        this.mainAbstractModel.addHint(n);
    }

    public void removeHint(int n) {
        this.mainAbstractModel.removeHint(n);
    }

    public void resetHints() {
        this.mainAbstractModel.resetHints();
    }

    public boolean fireEvent(int n) {
        return this.getActiveModel().fireEvent(n);
    }

    public void setStatus(int n) {
        this.getActiveModel().setStatus(n);
    }

    public AbstractModel getActiveModel() {
        if (this.runningTransaction) {
            return this.tmpAbstractModel;
        }
        return this.mainAbstractModel;
    }

    public AbstractModel getInactiveModel() {
        if (this.runningTransaction) {
            return this.mainAbstractModel;
        }
        return this.tmpAbstractModel;
    }

    public int getEventID() {
        return this.mainAbstractModel.getEventID();
    }

    protected AbstractModel getMainModel() {
        return this.mainAbstractModel;
    }
}

