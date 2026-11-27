/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.swdl.hmi.evolution;

import de.audi.atip.base.AbstractHMIActivator;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.swdl.hmi.evolution.SWDLScreenFactory;

public class Activator
extends AbstractHMIActivator {
    public Activator() {
        super(17, "SWDL", "Evolution");
    }

    protected AbstractScreenFactory getScreenFactory() {
        return SWDLScreenFactory.getInstance();
    }
}

