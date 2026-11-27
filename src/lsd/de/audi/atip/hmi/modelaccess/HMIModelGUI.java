/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.modelaccess;

import de.audi.atip.hmi.modelaccess.HMIModelBase;

public interface HMIModelGUI
extends HMIModelBase {
    public int getModelType();

    public void addReference();

    public void removeReference();

    public int getChangeState();
}

