/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.navigation;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import com.harmanbecker.dsi.navigation.SegmentIDImpl;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.navigation.CalculatedRouteListElement;
import org.dsi.ifc.navigation.SegmentID;

public final class CalculatedRouteListElementImpl
extends CalculatedRouteListElement
implements DSIStreamElement {
    public CalculatedRouteListElementImpl() {
    }

    public CalculatedRouteListElementImpl(long l, long l2, long l3, long l4, boolean bl, boolean bl2, boolean bl3, boolean bl4, boolean bl5, boolean bl6, SegmentID[] segmentIDArray, int n) {
        super(l, l2, l3, l4, bl, bl2, bl3, bl4, bl5, bl6, segmentIDArray, n);
    }

    public CalculatedRouteListElementImpl(CalculatedRouteListElement calculatedRouteListElement) {
        super(calculatedRouteListElement.distance, calculatedRouteListElement.eta, calculatedRouteListElement.motorwayLength, calculatedRouteListElement.tollLength, calculatedRouteListElement.hasTunnel, calculatedRouteListElement.hasFerry, calculatedRouteListElement.isTimeRestricted, calculatedRouteListElement.hasCarTrain, calculatedRouteListElement.isSeasonalRestricted, calculatedRouteListElement.needsVignette, calculatedRouteListElement.segmentIDList, calculatedRouteListElement.calculationState);
    }

    public short getComponentType() {
        return 11;
    }

    public short getElementType() {
        return 8;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.distance = dataInputStream.readLong();
        this.eta = dataInputStream.readLong();
        this.motorwayLength = dataInputStream.readLong();
        this.tollLength = dataInputStream.readLong();
        this.hasTunnel = dataInputStream.readBoolean();
        this.hasFerry = dataInputStream.readBoolean();
        this.isTimeRestricted = dataInputStream.readBoolean();
        this.hasCarTrain = dataInputStream.readBoolean();
        this.isSeasonalRestricted = dataInputStream.readBoolean();
        this.needsVignette = dataInputStream.readBoolean();
        int n = dataInputStream.readInt();
        this.segmentIDList = new SegmentID[n];
        if (0 < n) {
            for (int i = 0; i < n; ++i) {
                SegmentIDImpl segmentIDImpl = new SegmentIDImpl();
                segmentIDImpl.decodePayload(dataInputStream);
                this.segmentIDList[i] = segmentIDImpl;
            }
        }
        this.calculationState = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeLong(this.distance);
        dataOutputStream.writeLong(this.eta);
        dataOutputStream.writeLong(this.motorwayLength);
        dataOutputStream.writeLong(this.tollLength);
        dataOutputStream.writeBoolean(this.hasTunnel);
        dataOutputStream.writeBoolean(this.hasFerry);
        dataOutputStream.writeBoolean(this.isTimeRestricted);
        dataOutputStream.writeBoolean(this.hasCarTrain);
        dataOutputStream.writeBoolean(this.isSeasonalRestricted);
        dataOutputStream.writeBoolean(this.needsVignette);
        if (null != this.segmentIDList) {
            dataOutputStream.writeInt(this.segmentIDList.length);
            for (int i = 0; i < this.segmentIDList.length; ++i) {
                SegmentIDImpl segmentIDImpl = new SegmentIDImpl(this.segmentIDList[i]);
                segmentIDImpl.encodePayload(dataOutputStream);
            }
        } else {
            dataOutputStream.writeInt(0);
        }
        dataOutputStream.writeInt(this.calculationState);
        return true;
    }
}

