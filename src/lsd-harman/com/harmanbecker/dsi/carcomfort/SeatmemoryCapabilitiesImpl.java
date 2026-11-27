/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carcomfort;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carcomfort.SeatmemoryCapabilities;

public final class SeatmemoryCapabilitiesImpl
extends SeatmemoryCapabilities
implements DSIStreamElement {
    public SeatmemoryCapabilitiesImpl() {
    }

    public SeatmemoryCapabilitiesImpl(int n, int n2, int n3, int n4, int n5, int n6, int n7, int n8) {
        super(n, n2, n3, n4, n5, n6, n7, n8);
    }

    public SeatmemoryCapabilitiesImpl(SeatmemoryCapabilities seatmemoryCapabilities) {
        super(seatmemoryCapabilities.seatmemoryFront, seatmemoryCapabilities.seatmemoryRear, seatmemoryCapabilities.comfortSideView, seatmemoryCapabilities.couchPosition, seatmemoryCapabilities.seatSymmetry, seatmemoryCapabilities.coDriverSeatSwitcher, seatmemoryCapabilities.seatmemoryRearLeft, seatmemoryCapabilities.seatmemoryRearRight);
    }

    public short getComponentType() {
        return 31;
    }

    public short getElementType() {
        return 1;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.seatmemoryFront = dataInputStream.readInt();
        this.seatmemoryRear = dataInputStream.readInt();
        this.comfortSideView = dataInputStream.readInt();
        this.couchPosition = dataInputStream.readInt();
        this.seatSymmetry = dataInputStream.readInt();
        this.coDriverSeatSwitcher = dataInputStream.readInt();
        this.seatmemoryRearLeft = dataInputStream.readInt();
        this.seatmemoryRearRight = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.seatmemoryFront);
        dataOutputStream.writeInt(this.seatmemoryRear);
        dataOutputStream.writeInt(this.comfortSideView);
        dataOutputStream.writeInt(this.couchPosition);
        dataOutputStream.writeInt(this.seatSymmetry);
        dataOutputStream.writeInt(this.coDriverSeatSwitcher);
        dataOutputStream.writeInt(this.seatmemoryRearLeft);
        dataOutputStream.writeInt(this.seatmemoryRearRight);
        return true;
    }
}

