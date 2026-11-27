/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.modelaccess;

import de.audi.atip.hmi.modelaccess.HMIModelBase;

public interface HMIModelApp
extends HMIModelBase {
    public void setStatus(int var1);

    public void addHint(int var1);

    public void removeHint(int var1);

    public void resetHints();

    public void abortTransaction() throws IllegalStateException;

    public void beginTransaction() throws IllegalStateException;

    public void endTransaction() throws IllegalStateException;

    public boolean isTransactionRunning();

    public boolean fireEvent(int var1);
}

