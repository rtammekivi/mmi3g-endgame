/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carclimate;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carclimate.ACAirVolume;

public final class ACAirVolumeImpl
extends ACAirVolume
implements DSIStreamElement {
    public ACAirVolumeImpl() {
    }

    public ACAirVolumeImpl(int n, boolean bl, int n2) {
        super(n, bl, n2);
    }

    public ACAirVolumeImpl(ACAirVolume aCAirVolume) {
        super(aCAirVolume.airVolume, aCAirVolume.airVolumeAuto, aCAirVolume.airVolumeRegulated);
    }

    public short getComponentType() {
        return 30;
    }

    public short getElementType() {
        return 5;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.airVolume = dataInputStream.readInt();
        this.airVolumeAuto = dataInputStream.readBoolean();
        this.airVolumeRegulated = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.airVolume);
        dataOutputStream.writeBoolean(this.airVolumeAuto);
        dataOutputStream.writeInt(this.airVolumeRegulated);
        return true;
    }
}

