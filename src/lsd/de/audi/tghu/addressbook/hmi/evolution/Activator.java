/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.addressbook.hmi.evolution;

import de.audi.atip.base.AbstractHMIActivator;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.addressbook.hmi.evolution.AddressBookScreenFactory;

public class Activator
extends AbstractHMIActivator {
    public Activator() {
        super(7, "AddressBook", "Evolution");
    }

    protected AbstractScreenFactory getScreenFactory() {
        return AddressBookScreenFactory.getInstance();
    }
}

