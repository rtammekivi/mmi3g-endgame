/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carkombi;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carkombi.SClockModus;

public final class SClockModusImpl
extends SClockModus
implements DSIStreamElement {
    public SClockModusImpl() {
    }

    public SClockModusImpl(int n, boolean bl, boolean bl2, boolean bl3, boolean bl4, boolean bl5, boolean bl6) {
        super(n, bl, bl2, bl3, bl4, bl5, bl6);
    }

    public SClockModusImpl(SClockModus sClockModus) {
        super(sClockModus.clockSource, sClockModus.quarzAvailable, sClockModus.quarzOk, sClockModus.radioClockAvailable, sClockModus.radioReceiveOk, sClockModus.gPSClockAvailable, sClockModus.gPSClockReceiveOk);
    }

    public short getComponentType() {
        return 51;
    }

    public short getElementType() {
        return 7;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.clockSource = dataInputStream.readInt();
        this.quarzAvailable = dataInputStream.readBoolean();
        this.quarzOk = dataInputStream.readBoolean();
        this.radioClockAvailable = dataInputStream.readBoolean();
        this.radioReceiveOk = dataInputStream.readBoolean();
        this.gPSClockAvailable = dataInputStream.readBoolean();
        this.gPSClockReceiveOk = dataInputStream.readBoolean();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.clockSource);
        dataOutputStream.writeBoolean(this.quarzAvailable);
        dataOutputStream.writeBoolean(this.quarzOk);
        dataOutputStream.writeBoolean(this.radioClockAvailable);
        dataOutputStream.writeBoolean(this.radioReceiveOk);
        dataOutputStream.writeBoolean(this.gPSClockAvailable);
        dataOutputStream.writeBoolean(this.gPSClockReceiveOk);
        return true;
    }
}

