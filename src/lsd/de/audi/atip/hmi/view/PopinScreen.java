/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.view;

import de.audi.atip.hmi.view.PopinListener;
import de.audi.atip.hmi.view.Screen;

public interface PopinScreen
extends Screen {
    public void showPopin(PopinListener var1, boolean var2);

    public void hidePopin(PopinListener var1, boolean var2);

    public boolean isConnected();
}

