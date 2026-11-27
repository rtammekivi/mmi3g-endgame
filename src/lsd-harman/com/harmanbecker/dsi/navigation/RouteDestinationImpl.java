/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.navigation;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import com.harmanbecker.dsi.navigation.LocationImpl;
import com.harmanbecker.dsi.navigation.RouteOptionsImpl;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.RouteDestination;
import org.dsi.ifc.navigation.RouteOptions;

public final class RouteDestinationImpl
extends RouteDestination
implements DSIStreamElement {
    public RouteDestinationImpl() {
    }

    public RouteDestinationImpl(Location location, RouteOptions routeOptions, int n) {
        super(location, routeOptions, n);
    }

    public RouteDestinationImpl(RouteDestination routeDestination) {
        super(routeDestination.RouteLocation, routeDestination.routeOptions, routeDestination.destinationType);
    }

    public short getComponentType() {
        return 11;
    }

    public short getElementType() {
        return 28;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        LocationImpl locationImpl = new LocationImpl();
        locationImpl.decodePayload(dataInputStream);
        this.RouteLocation = locationImpl;
        RouteOptionsImpl routeOptionsImpl = new RouteOptionsImpl();
        routeOptionsImpl.decodePayload(dataInputStream);
        this.routeOptions = routeOptionsImpl;
        this.destinationType = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        if (null != this.RouteLocation) {
            LocationImpl dSIStreamElement;
            (dSIStreamElement = new LocationImpl(this.RouteLocation)).encodePayload(dataOutputStream);
        } else {
            LocationImpl dSIStreamElement;
            (dSIStreamElement = new LocationImpl(this.RouteLocation)).encodePayload(dataOutputStream);
        }
        if (null != this.routeOptions) {
            RouteOptionsImpl dSIStreamElement;
            (dSIStreamElement = new RouteOptionsImpl(this.routeOptions)).encodePayload(dataOutputStream);
        } else {
            RouteOptionsImpl dSIStreamElement;
            (dSIStreamElement = new RouteOptionsImpl(this.routeOptions)).encodePayload(dataOutputStream);
        }
        dataOutputStream.writeInt(this.destinationType);
        return true;
    }
}

