/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.navigation;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import com.harmanbecker.dsi.navigation.RouteDestinationImpl;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.navigation.Route;
import org.dsi.ifc.navigation.RouteDestination;

public final class RouteImpl
extends Route
implements DSIStreamElement {
    public RouteImpl() {
    }

    public RouteImpl(RouteDestination[] routeDestinationArray, String string, long l, long l2) {
        super(routeDestinationArray, string, l, l2);
    }

    public RouteImpl(Route route) {
        super(route.routelist, route.routename, route.routeID, route.indexOfCurrentDestination);
    }

    public short getComponentType() {
        return 11;
    }

    public short getElementType() {
        return 26;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        int n = dataInputStream.readInt();
        this.routelist = new RouteDestination[n];
        if (0 < n) {
            for (int i = 0; i < n; ++i) {
                RouteDestinationImpl routeDestinationImpl = new RouteDestinationImpl();
                routeDestinationImpl.decodePayload(dataInputStream);
                this.routelist[i] = routeDestinationImpl;
            }
        }
        try {
            this.routename = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.routename = "Invalid String";
        }
        this.routeID = dataInputStream.readLong();
        this.indexOfCurrentDestination = dataInputStream.readLong();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        if (null != this.routelist) {
            dataOutputStream.writeInt(this.routelist.length);
            for (int i = 0; i < this.routelist.length; ++i) {
                RouteDestinationImpl routeDestinationImpl = new RouteDestinationImpl(this.routelist[i]);
                routeDestinationImpl.encodePayload(dataOutputStream);
            }
        } else {
            dataOutputStream.writeInt(0);
        }
        if (null != this.routename) {
            dataOutputStream.writeUTF(this.routename);
        } else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeLong(this.routeID);
        dataOutputStream.writeLong(this.indexOfCurrentDestination);
        return true;
    }
}

