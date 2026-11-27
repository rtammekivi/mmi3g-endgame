/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carkombi;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carkombi.SSettingsCapabilities;

public final class SSettingsCapabilitiesImpl
extends SSettingsCapabilities
implements DSIStreamElement {
    public SSettingsCapabilitiesImpl() {
    }

    public SSettingsCapabilitiesImpl(int n, int n2, int n3, int n4, int n5, int n6, int n7, int n8, int n9, int n10, int n11, int n12) {
        super(n, n2, n3, n4, n5, n6, n7, n8, n9, n10, n11, n12);
    }

    public SSettingsCapabilitiesImpl(SSettingsCapabilities sSettingsCapabilities) {
        super(sSettingsCapabilities.date, sSettingsCapabilities.dateFormat, sSettingsCapabilities.clock, sSettingsCapabilities.clockFormat, sSettingsCapabilities.clockSource, sSettingsCapabilities.language, sSettingsCapabilities.temperatureUnit, sSettingsCapabilities.distanceUnit, sSettingsCapabilities.distanceSpeedUnit, sSettingsCapabilities.pressureUnit, sSettingsCapabilities.volumeUnit, sSettingsCapabilities.consumptionUnit);
    }

    public short getComponentType() {
        return 51;
    }

    public short getElementType() {
        return 13;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.date = dataInputStream.readInt();
        this.dateFormat = dataInputStream.readInt();
        this.clock = dataInputStream.readInt();
        this.clockFormat = dataInputStream.readInt();
        this.clockSource = dataInputStream.readInt();
        this.language = dataInputStream.readInt();
        this.temperatureUnit = dataInputStream.readInt();
        this.distanceUnit = dataInputStream.readInt();
        this.distanceSpeedUnit = dataInputStream.readInt();
        this.pressureUnit = dataInputStream.readInt();
        this.volumeUnit = dataInputStream.readInt();
        this.consumptionUnit = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.date);
        dataOutputStream.writeInt(this.dateFormat);
        dataOutputStream.writeInt(this.clock);
        dataOutputStream.writeInt(this.clockFormat);
        dataOutputStream.writeInt(this.clockSource);
        dataOutputStream.writeInt(this.language);
        dataOutputStream.writeInt(this.temperatureUnit);
        dataOutputStream.writeInt(this.distanceUnit);
        dataOutputStream.writeInt(this.distanceSpeedUnit);
        dataOutputStream.writeInt(this.pressureUnit);
        dataOutputStream.writeInt(this.volumeUnit);
        dataOutputStream.writeInt(this.consumptionUnit);
        return true;
    }
}

