/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tone.hmi.evolution;

import de.audi.atip.base.AbstractHMIActivator;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.tone.hmi.evolution.ToneScreenFactory;

public class Activator
extends AbstractHMIActivator {
    public Activator() {
        super(10, "Tone", "Evolution");
    }

    protected AbstractScreenFactory getScreenFactory() {
        return ToneScreenFactory.getInstance();
    }
}

