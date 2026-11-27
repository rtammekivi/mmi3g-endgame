/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tuner.hmi.evolution;

import de.audi.atip.base.AbstractHMIActivator;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.tuner.hmi.evolution.TunerScreenFactory;

public class Activator
extends AbstractHMIActivator {
    public Activator() {
        super(1, "Tuner", "Evolution");
    }

    protected AbstractScreenFactory getScreenFactory() {
        return TunerScreenFactory.getInstance();
    }
}

