/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carcomfort;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carcomfort.RDKSensorStatus;

public final class RDKSensorStatusImpl
extends RDKSensorStatus
implements DSIStreamElement {
    public RDKSensorStatusImpl() {
    }

    public RDKSensorStatusImpl(boolean bl, boolean bl2, boolean bl3, boolean bl4, boolean bl5) {
        super(bl, bl2, bl3, bl4, bl5);
    }

    public RDKSensorStatusImpl(RDKSensorStatus rDKSensorStatus) {
        super(rDKSensorStatus.frontLeftSensor, rDKSensorStatus.frontRightSensor, rDKSensorStatus.rearLeftSensor, rDKSensorStatus.rearRightSensor, rDKSensorStatus.spareWheel);
    }

    public short getComponentType() {
        return 31;
    }

    public short getElementType() {
        return 8;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.frontLeftSensor = dataInputStream.readBoolean();
        this.frontRightSensor = dataInputStream.readBoolean();
        this.rearLeftSensor = dataInputStream.readBoolean();
        this.rearRightSensor = dataInputStream.readBoolean();
        this.spareWheel = dataInputStream.readBoolean();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeBoolean(this.frontLeftSensor);
        dataOutputStream.writeBoolean(this.frontRightSensor);
        dataOutputStream.writeBoolean(this.rearLeftSensor);
        dataOutputStream.writeBoolean(this.rearRightSensor);
        dataOutputStream.writeBoolean(this.spareWheel);
        return true;
    }
}

