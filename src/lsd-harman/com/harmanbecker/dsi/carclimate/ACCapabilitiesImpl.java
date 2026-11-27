/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carclimate;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import com.harmanbecker.dsi.carclimate.ACDistributionCapabilitiesImpl;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carclimate.ACCapabilities;
import org.dsi.ifc.carclimate.ACDistributionCapabilities;

public final class ACCapabilitiesImpl
extends ACCapabilities
implements DSIStreamElement {
    public ACCapabilitiesImpl() {
    }

    public ACCapabilitiesImpl(int n, int n2, int n3, int n4, int n5, int n6, int n7, int n8, ACDistributionCapabilities aCDistributionCapabilities, ACDistributionCapabilities aCDistributionCapabilities2, int n9, int n10) {
        super(n, n2, n3, n4, n5, n6, n7, n8, aCDistributionCapabilities, aCDistributionCapabilities2, n9, n10);
    }

    public ACCapabilitiesImpl(ACCapabilities aCCapabilities) {
        super(aCCapabilities.econ, aCCapabilities.aircirculation, aCCapabilities.rearhandling, aCCapabilities.solar, aCCapabilities.setupButton, aCCapabilities.indirectAirVentilation, aCCapabilities.middleExhaustion, aCCapabilities.syncMode, aCCapabilities.aCDistributionFront, aCCapabilities.aCDistributionFond, aCCapabilities.aCHeater, aCCapabilities.aCQuickheater);
    }

    public short getComponentType() {
        return 30;
    }

    public short getElementType() {
        return 2;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.econ = dataInputStream.readInt();
        this.aircirculation = dataInputStream.readInt();
        this.rearhandling = dataInputStream.readInt();
        this.solar = dataInputStream.readInt();
        this.setupButton = dataInputStream.readInt();
        this.indirectAirVentilation = dataInputStream.readInt();
        this.middleExhaustion = dataInputStream.readInt();
        this.syncMode = dataInputStream.readInt();
        ACDistributionCapabilitiesImpl aCDistributionCapabilitiesImpl = new ACDistributionCapabilitiesImpl();
        aCDistributionCapabilitiesImpl.decodePayload(dataInputStream);
        this.aCDistributionFront = aCDistributionCapabilitiesImpl;
        ACDistributionCapabilitiesImpl aCDistributionCapabilitiesImpl2 = new ACDistributionCapabilitiesImpl();
        aCDistributionCapabilitiesImpl2.decodePayload(dataInputStream);
        this.aCDistributionFond = aCDistributionCapabilitiesImpl2;
        this.aCHeater = dataInputStream.readInt();
        this.aCQuickheater = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        ACDistributionCapabilitiesImpl aCDistributionCapabilitiesImpl;
        dataOutputStream.writeInt(this.econ);
        dataOutputStream.writeInt(this.aircirculation);
        dataOutputStream.writeInt(this.rearhandling);
        dataOutputStream.writeInt(this.solar);
        dataOutputStream.writeInt(this.setupButton);
        dataOutputStream.writeInt(this.indirectAirVentilation);
        dataOutputStream.writeInt(this.middleExhaustion);
        dataOutputStream.writeInt(this.syncMode);
        if (null != this.aCDistributionFront) {
            aCDistributionCapabilitiesImpl = new ACDistributionCapabilitiesImpl(this.aCDistributionFront);
            aCDistributionCapabilitiesImpl.encodePayload(dataOutputStream);
        } else {
            aCDistributionCapabilitiesImpl = new ACDistributionCapabilitiesImpl(this.aCDistributionFront);
            aCDistributionCapabilitiesImpl.encodePayload(dataOutputStream);
        }
        if (null != this.aCDistributionFond) {
            aCDistributionCapabilitiesImpl = new ACDistributionCapabilitiesImpl(this.aCDistributionFond);
            aCDistributionCapabilitiesImpl.encodePayload(dataOutputStream);
        } else {
            aCDistributionCapabilitiesImpl = new ACDistributionCapabilitiesImpl(this.aCDistributionFond);
            aCDistributionCapabilitiesImpl.encodePayload(dataOutputStream);
        }
        dataOutputStream.writeInt(this.aCHeater);
        dataOutputStream.writeInt(this.aCQuickheater);
        return true;
    }
}

