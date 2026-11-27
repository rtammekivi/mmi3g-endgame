/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.navigation;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import com.harmanbecker.dsi.navigation.NavRmRouteListDataImpl;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.navigation.NavRmRouteListArrayData;
import org.dsi.ifc.navigation.NavRmRouteListData;

public final class NavRmRouteListArrayDataImpl
extends NavRmRouteListArrayData
implements DSIStreamElement {
    public NavRmRouteListArrayDataImpl() {
    }

    public NavRmRouteListArrayDataImpl(int n, NavRmRouteListData[] navRmRouteListDataArray) {
        super(n, navRmRouteListDataArray);
    }

    public NavRmRouteListArrayDataImpl(NavRmRouteListArrayData navRmRouteListArrayData) {
        super(navRmRouteListArrayData.rmId, navRmRouteListArrayData.routeList);
    }

    public short getComponentType() {
        return 11;
    }

    public short getElementType() {
        return 45;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.rmId = dataInputStream.readInt();
        int n = dataInputStream.readInt();
        this.routeList = new NavRmRouteListData[n];
        if (0 < n) {
            for (int i = 0; i < n; ++i) {
                NavRmRouteListDataImpl navRmRouteListDataImpl = new NavRmRouteListDataImpl();
                navRmRouteListDataImpl.decodePayload(dataInputStream);
                this.routeList[i] = navRmRouteListDataImpl;
            }
        }
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.rmId);
        if (null != this.routeList) {
            dataOutputStream.writeInt(this.routeList.length);
            for (int i = 0; i < this.routeList.length; ++i) {
                NavRmRouteListDataImpl navRmRouteListDataImpl = new NavRmRouteListDataImpl(this.routeList[i]);
                navRmRouteListDataImpl.encodePayload(dataOutputStream);
            }
        } else {
            dataOutputStream.writeInt(0);
        }
        return true;
    }
}

