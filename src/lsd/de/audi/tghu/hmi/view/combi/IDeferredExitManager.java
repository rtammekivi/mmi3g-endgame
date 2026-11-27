/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.atip.hmi.modelaccess.ButtonModelGUI;

public interface IDeferredExitManager {
    public static final long DEFERRED_AUTO_EXIT_TIME = 2000L;

    public void triggerAutoExit(ButtonModelGUI var1);
}

