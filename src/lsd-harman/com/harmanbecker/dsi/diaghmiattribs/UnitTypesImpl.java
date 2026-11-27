/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.diaghmiattribs;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.diaghmiattribs.UnitTypes;

public final class UnitTypesImpl
extends UnitTypes
implements DSIStreamElement {
    public UnitTypesImpl() {
    }

    public UnitTypesImpl(int n, int n2, int n3, int n4, int n5, int n6, int n7) {
        super(n, n2, n3, n4, n5, n6, n7);
    }

    public UnitTypesImpl(UnitTypes unitTypes) {
        super(unitTypes.temperatureUnit, unitTypes.distanceSpeedUnit, unitTypes.pressureUnit, unitTypes.volumeUnit, unitTypes.clockFormat, unitTypes.dateFormat, unitTypes.consumptionUnit);
    }

    public short getComponentType() {
        return 60;
    }

    public short getElementType() {
        return 1;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.temperatureUnit = dataInputStream.readInt();
        this.distanceSpeedUnit = dataInputStream.readInt();
        this.pressureUnit = dataInputStream.readInt();
        this.volumeUnit = dataInputStream.readInt();
        this.clockFormat = dataInputStream.readInt();
        this.dateFormat = dataInputStream.readInt();
        this.consumptionUnit = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.temperatureUnit);
        dataOutputStream.writeInt(this.distanceSpeedUnit);
        dataOutputStream.writeInt(this.pressureUnit);
        dataOutputStream.writeInt(this.volumeUnit);
        dataOutputStream.writeInt(this.clockFormat);
        dataOutputStream.writeInt(this.dateFormat);
        dataOutputStream.writeInt(this.consumptionUnit);
        return true;
    }
}

