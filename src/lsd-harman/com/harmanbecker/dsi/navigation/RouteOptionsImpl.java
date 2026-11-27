/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.navigation;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.navigation.RouteOptions;

public final class RouteOptionsImpl
extends RouteOptions
implements DSIStreamElement {
    public RouteOptionsImpl() {
    }

    public RouteOptionsImpl(long l, long l2) {
        super(l, l2);
    }

    public RouteOptionsImpl(RouteOptions routeOptions) {
        super(routeOptions.routeOptions, routeOptions.routeOptions2);
    }

    public short getComponentType() {
        return 11;
    }

    public short getElementType() {
        return 15;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.routeOptions = dataInputStream.readLong();
        this.routeOptions2 = dataInputStream.readLong();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeLong(this.routeOptions);
        dataOutputStream.writeLong(this.routeOptions2);
        return true;
    }
}

