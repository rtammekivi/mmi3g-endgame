/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.car.hmi.evolution;

import de.audi.atip.base.AbstractHMIActivator;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.car.hmi.evolution.CarScreenFactory;

public class Activator
extends AbstractHMIActivator {
    public Activator() {
        super(6, "Car", "Evolution");
    }

    protected AbstractScreenFactory getScreenFactory() {
        return CarScreenFactory.getInstance();
    }
}

