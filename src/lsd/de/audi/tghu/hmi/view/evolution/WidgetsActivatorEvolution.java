/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.evolution;

import de.audi.tghu.fwhmi.HMITerminalRegistry;
import de.audi.tghu.hmi.view.WidgetsActivator;
import de.audi.tghu.hmi.view.evolution.HMITerminalImplEvolution;

public class WidgetsActivatorEvolution
extends WidgetsActivator {
    protected void registerTerminals() {
        int n = 4000000;
        String string = System.getProperty("ImageCacheMain");
        if (string != null) {
            n = Integer.parseInt(string);
        }
        HMITerminalImplEvolution hMITerminalImplEvolution = new HMITerminalImplEvolution(0, n, 200000, 200000);
        HMITerminalRegistry.registerTerminal(0, "Evolution", hMITerminalImplEvolution);
    }
}

