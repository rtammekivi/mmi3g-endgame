/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.li.aih;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.navi.app.HMIListenerManager;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.li.aih.AddressInputHandler;
import org.dsi.ifc.navigation.Location;

public class AddAndPositionAIH
extends AddressInputHandler {
    public CommandList handleCompleteLocation(Location location, LogChannel logChannel) {
        this.logRouteInformations(logChannel, "AddAndPositionAIH#handleCompleteLocation()", location);
        return HMIListenerManager.getInstance().getAddressInputRouteListener().addAndPositionDestination(location);
    }
}

