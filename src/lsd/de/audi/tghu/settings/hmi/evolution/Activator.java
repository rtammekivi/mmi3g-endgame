/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.hmi.evolution;

import de.audi.atip.base.AbstractHMIActivator;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.settings.hmi.evolution.SettingsScreenFactory;

public class Activator
extends AbstractHMIActivator {
    public Activator() {
        super(11, "Settings", "Evolution");
    }

    protected AbstractScreenFactory getScreenFactory() {
        return SettingsScreenFactory.getInstance();
    }
}

