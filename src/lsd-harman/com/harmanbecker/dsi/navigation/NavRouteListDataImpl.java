/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.navigation;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.navigation.NavRouteListData;

public final class NavRouteListDataImpl
extends NavRouteListData
implements DSIStreamElement {
    public NavRouteListDataImpl() {
    }

    public NavRouteListDataImpl(int n, int n2, int n3, String string, boolean bl) {
        super(n, n2, n3, string, bl);
    }

    public NavRouteListDataImpl(NavRouteListData navRouteListData) {
        super(navRouteListData.startDistance, navRouteListData.endDistance, navRouteListData.remainingTravelTime, navRouteListData.streetname, navRouteListData.isIpd);
    }

    public short getComponentType() {
        return 11;
    }

    public short getElementType() {
        return 34;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.startDistance = dataInputStream.readInt();
        this.endDistance = dataInputStream.readInt();
        this.remainingTravelTime = dataInputStream.readInt();
        try {
            this.streetname = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.streetname = "Invalid String";
        }
        this.isIpd = dataInputStream.readBoolean();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.startDistance);
        dataOutputStream.writeInt(this.endDistance);
        dataOutputStream.writeInt(this.remainingTravelTime);
        if (null != this.streetname) {
            dataOutputStream.writeUTF(this.streetname);
        } else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeBoolean(this.isIpd);
        return true;
    }
}

