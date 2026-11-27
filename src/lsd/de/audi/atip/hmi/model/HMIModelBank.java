/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.model;

import de.audi.atip.hmi.model.HMIModel;

public interface HMIModelBank {
    public static final int ID_MULTIPLIER = 10000;

    public int[] getAllModelIds();

    public HMIModel getModel(int var1);
}

