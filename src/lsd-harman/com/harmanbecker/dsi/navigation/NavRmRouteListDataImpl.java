/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.navigation;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.navigation.NavRmRouteListData;

public final class NavRmRouteListDataImpl
extends NavRmRouteListData
implements DSIStreamElement {
    public NavRmRouteListDataImpl() {
    }

    public NavRmRouteListDataImpl(long l, String string) {
        super(l, string);
    }

    public NavRmRouteListDataImpl(NavRmRouteListData navRmRouteListData) {
        super(navRmRouteListData.routeId, navRmRouteListData.name);
    }

    public short getComponentType() {
        return 11;
    }

    public short getElementType() {
        return 43;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.routeId = dataInputStream.readLong();
        try {
            this.name = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.name = "Invalid String";
        }
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeLong(this.routeId);
        if (null != this.name) {
            dataOutputStream.writeUTF(this.name);
        } else {
            dataOutputStream.writeUTF("");
        }
        return true;
    }
}

