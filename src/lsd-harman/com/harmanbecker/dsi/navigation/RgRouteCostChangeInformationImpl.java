/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.navigation;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import com.harmanbecker.dsi.navigation.CalculatedRouteListElementImpl;
import com.harmanbecker.dsi.navigation.NavRectangleImpl;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.navigation.CalculatedRouteListElement;
import org.dsi.ifc.navigation.NavRectangle;
import org.dsi.ifc.navigation.RgRouteCostChangeInformation;

public final class RgRouteCostChangeInformationImpl
extends RgRouteCostChangeInformation
implements DSIStreamElement {
    public RgRouteCostChangeInformationImpl() {
    }

    public RgRouteCostChangeInformationImpl(CalculatedRouteListElement calculatedRouteListElement, CalculatedRouteListElement calculatedRouteListElement2, int n, NavRectangle navRectangle) {
        super(calculatedRouteListElement, calculatedRouteListElement2, n, navRectangle);
    }

    public RgRouteCostChangeInformationImpl(RgRouteCostChangeInformation rgRouteCostChangeInformation) {
        super(rgRouteCostChangeInformation.OldRoute, rgRouteCostChangeInformation.NewRoute, rgRouteCostChangeInformation.TmcMsgId, rgRouteCostChangeInformation.BoundingRectangle);
    }

    public short getComponentType() {
        return 11;
    }

    public short getElementType() {
        return 10;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        CalculatedRouteListElementImpl calculatedRouteListElementImpl = new CalculatedRouteListElementImpl();
        calculatedRouteListElementImpl.decodePayload(dataInputStream);
        this.OldRoute = calculatedRouteListElementImpl;
        CalculatedRouteListElementImpl calculatedRouteListElementImpl2 = new CalculatedRouteListElementImpl();
        calculatedRouteListElementImpl2.decodePayload(dataInputStream);
        this.NewRoute = calculatedRouteListElementImpl2;
        this.TmcMsgId = dataInputStream.readInt();
        NavRectangleImpl navRectangleImpl = new NavRectangleImpl();
        navRectangleImpl.decodePayload(dataInputStream);
        this.BoundingRectangle = navRectangleImpl;
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        if (null != this.OldRoute) {
            CalculatedRouteListElementImpl dSIStreamElement;
            (dSIStreamElement = new CalculatedRouteListElementImpl(this.OldRoute)).encodePayload(dataOutputStream);
        } else {
            CalculatedRouteListElementImpl dSIStreamElement;
            (dSIStreamElement = new CalculatedRouteListElementImpl(this.OldRoute)).encodePayload(dataOutputStream);
        }
        if (null != this.NewRoute) {
            CalculatedRouteListElementImpl dSIStreamElement;
            (dSIStreamElement = new CalculatedRouteListElementImpl(this.NewRoute)).encodePayload(dataOutputStream);
        } else {
            CalculatedRouteListElementImpl dSIStreamElement;
            (dSIStreamElement = new CalculatedRouteListElementImpl(this.NewRoute)).encodePayload(dataOutputStream);
        }
        dataOutputStream.writeInt(this.TmcMsgId);
        if (null != this.BoundingRectangle) {
            NavRectangleImpl dSIStreamElement;
            (dSIStreamElement = new NavRectangleImpl(this.BoundingRectangle)).encodePayload(dataOutputStream);
        } else {
            NavRectangleImpl dSIStreamElement;
            (dSIStreamElement = new NavRectangleImpl(this.BoundingRectangle)).encodePayload(dataOutputStream);
        }
        return true;
    }
}

