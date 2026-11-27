/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carsuspensioncontrol;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carsuspensioncontrol.AirSuspensionCapabilities;

public final class AirSuspensionCapabilitiesImpl
extends AirSuspensionCapabilities
implements DSIStreamElement {
    public AirSuspensionCapabilitiesImpl() {
    }

    public AirSuspensionCapabilitiesImpl(int n, int n2, int n3, int n4, int n5, int n6, int n7, int n8, int n9, int n10, int n11, int n12, int n13, int n14, int n15) {
        super(n, n2, n3, n4, n5, n6, n7, n8, n9, n10, n11, n12, n13, n14, n15);
    }

    public AirSuspensionCapabilitiesImpl(AirSuspensionCapabilities airSuspensionCapabilities) {
        super(airSuspensionCapabilities.deviceInfo, airSuspensionCapabilities.modelInfo, airSuspensionCapabilities.trailermode, airSuspensionCapabilities.carJackMode, airSuspensionCapabilities.loadingMode, airSuspensionCapabilities.profileHighMode1, airSuspensionCapabilities.profileHighMode2, airSuspensionCapabilities.profileSportMode1, airSuspensionCapabilities.profileSportMode2, airSuspensionCapabilities.profileDynamicMode, airSuspensionCapabilities.profileComfortMode, airSuspensionCapabilities.profileAutomaticMode, airSuspensionCapabilities.profileDRC1, airSuspensionCapabilities.profileDRC2, airSuspensionCapabilities.profileDRC3);
    }

    public short getComponentType() {
        return 33;
    }

    public short getElementType() {
        return 2;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.deviceInfo = dataInputStream.readInt();
        this.modelInfo = dataInputStream.readInt();
        this.trailermode = dataInputStream.readInt();
        this.carJackMode = dataInputStream.readInt();
        this.loadingMode = dataInputStream.readInt();
        this.profileHighMode1 = dataInputStream.readInt();
        this.profileHighMode2 = dataInputStream.readInt();
        this.profileSportMode1 = dataInputStream.readInt();
        this.profileSportMode2 = dataInputStream.readInt();
        this.profileDynamicMode = dataInputStream.readInt();
        this.profileComfortMode = dataInputStream.readInt();
        this.profileAutomaticMode = dataInputStream.readInt();
        this.profileDRC1 = dataInputStream.readInt();
        this.profileDRC2 = dataInputStream.readInt();
        this.profileDRC3 = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.deviceInfo);
        dataOutputStream.writeInt(this.modelInfo);
        dataOutputStream.writeInt(this.trailermode);
        dataOutputStream.writeInt(this.carJackMode);
        dataOutputStream.writeInt(this.loadingMode);
        dataOutputStream.writeInt(this.profileHighMode1);
        dataOutputStream.writeInt(this.profileHighMode2);
        dataOutputStream.writeInt(this.profileSportMode1);
        dataOutputStream.writeInt(this.profileSportMode2);
        dataOutputStream.writeInt(this.profileDynamicMode);
        dataOutputStream.writeInt(this.profileComfortMode);
        dataOutputStream.writeInt(this.profileAutomaticMode);
        dataOutputStream.writeInt(this.profileDRC1);
        dataOutputStream.writeInt(this.profileDRC2);
        dataOutputStream.writeInt(this.profileDRC3);
        return true;
    }
}

