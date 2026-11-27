/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carclimate;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carclimate.ACDistributionCapabilities;

public final class ACDistributionCapabilitiesImpl
extends ACDistributionCapabilities
implements DSIStreamElement {
    public ACDistributionCapabilitiesImpl() {
    }

    public ACDistributionCapabilitiesImpl(boolean bl, boolean bl2, boolean bl3, boolean bl4, boolean bl5, boolean bl6, boolean bl7, boolean bl8) {
        super(bl, bl2, bl3, bl4, bl5, bl6, bl7, bl8);
    }

    public ACDistributionCapabilitiesImpl(ACDistributionCapabilities aCDistributionCapabilities) {
        super(aCDistributionCapabilities.airDistribution_Auto, aCDistributionCapabilities.airDistribution_UP_DOWN, aCDistributionCapabilities.airDistribution_UP, aCDistributionCapabilities.airDistribution_UP_MIDDLE, aCDistributionCapabilities.airDistribution_MIDDLE, aCDistributionCapabilities.airDistribution_MIDDLE_DOWN, aCDistributionCapabilities.airDistribution_DOWN, aCDistributionCapabilities.airDistribution_All);
    }

    public short getComponentType() {
        return 30;
    }

    public short getElementType() {
        return 1;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.airDistribution_Auto = dataInputStream.readBoolean();
        this.airDistribution_UP_DOWN = dataInputStream.readBoolean();
        this.airDistribution_UP = dataInputStream.readBoolean();
        this.airDistribution_UP_MIDDLE = dataInputStream.readBoolean();
        this.airDistribution_MIDDLE = dataInputStream.readBoolean();
        this.airDistribution_MIDDLE_DOWN = dataInputStream.readBoolean();
        this.airDistribution_DOWN = dataInputStream.readBoolean();
        this.airDistribution_All = dataInputStream.readBoolean();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeBoolean(this.airDistribution_Auto);
        dataOutputStream.writeBoolean(this.airDistribution_UP_DOWN);
        dataOutputStream.writeBoolean(this.airDistribution_UP);
        dataOutputStream.writeBoolean(this.airDistribution_UP_MIDDLE);
        dataOutputStream.writeBoolean(this.airDistribution_MIDDLE);
        dataOutputStream.writeBoolean(this.airDistribution_MIDDLE_DOWN);
        dataOutputStream.writeBoolean(this.airDistribution_DOWN);
        dataOutputStream.writeBoolean(this.airDistribution_All);
        return true;
    }
}

