/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carservice;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carservice.SOilLevelData;

public final class SOilLevelDataImpl
extends SOilLevelData
implements DSIStreamElement {
    public SOilLevelDataImpl() {
    }

    public SOilLevelDataImpl(short s, short s2, boolean bl, boolean bl2, boolean bl3, boolean bl4, boolean bl5, boolean bl6, boolean bl7, boolean bl8, boolean bl9, boolean bl10, boolean bl11, boolean bl12, boolean bl13) {
        super(s, s2, bl, bl2, bl3, bl4, bl5, bl6, bl7, bl8, bl9, bl10, bl11, bl12, bl13);
    }

    public SOilLevelDataImpl(SOilLevelData sOilLevelData) {
        super(sOilLevelData.oilRefill, sOilLevelData.oilLevel, sOilLevelData.oilSystemActive, sOilLevelData.notUnderHotRunningConditions, sOilLevelData.congestionWarningActive, sOilLevelData.indicationActive, sOilLevelData.minWarnActive, sOilLevelData.sensorErrorActive, sOilLevelData.tiltActive, sOilLevelData.underFillWarninActive, sOilLevelData.oilLevelNotAvailable, sOilLevelData.oilOk, sOilLevelData.runningMotorActive, sOilLevelData.motorAltActive, sOilLevelData.checkOilActive);
    }

    public short getComponentType() {
        return 50;
    }

    public short getElementType() {
        return 3;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.oilRefill = dataInputStream.readShort();
        this.oilLevel = dataInputStream.readShort();
        this.oilSystemActive = dataInputStream.readBoolean();
        this.notUnderHotRunningConditions = dataInputStream.readBoolean();
        this.congestionWarningActive = dataInputStream.readBoolean();
        this.indicationActive = dataInputStream.readBoolean();
        this.minWarnActive = dataInputStream.readBoolean();
        this.sensorErrorActive = dataInputStream.readBoolean();
        this.tiltActive = dataInputStream.readBoolean();
        this.underFillWarninActive = dataInputStream.readBoolean();
        this.oilLevelNotAvailable = dataInputStream.readBoolean();
        this.oilOk = dataInputStream.readBoolean();
        this.runningMotorActive = dataInputStream.readBoolean();
        this.motorAltActive = dataInputStream.readBoolean();
        this.checkOilActive = dataInputStream.readBoolean();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeShort(this.oilRefill);
        dataOutputStream.writeShort(this.oilLevel);
        dataOutputStream.writeBoolean(this.oilSystemActive);
        dataOutputStream.writeBoolean(this.notUnderHotRunningConditions);
        dataOutputStream.writeBoolean(this.congestionWarningActive);
        dataOutputStream.writeBoolean(this.indicationActive);
        dataOutputStream.writeBoolean(this.minWarnActive);
        dataOutputStream.writeBoolean(this.sensorErrorActive);
        dataOutputStream.writeBoolean(this.tiltActive);
        dataOutputStream.writeBoolean(this.underFillWarninActive);
        dataOutputStream.writeBoolean(this.oilLevelNotAvailable);
        dataOutputStream.writeBoolean(this.oilOk);
        dataOutputStream.writeBoolean(this.runningMotorActive);
        dataOutputStream.writeBoolean(this.motorAltActive);
        dataOutputStream.writeBoolean(this.checkOilActive);
        return true;
    }
}

