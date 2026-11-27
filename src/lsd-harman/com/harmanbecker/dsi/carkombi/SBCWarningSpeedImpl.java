/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carkombi;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carkombi.SBCWarningSpeed;

public final class SBCWarningSpeedImpl
extends SBCWarningSpeed
implements DSIStreamElement {
    public SBCWarningSpeedImpl() {
    }

    public SBCWarningSpeedImpl(boolean bl, int n, short s) {
        super(bl, n, s);
    }

    public SBCWarningSpeedImpl(SBCWarningSpeed sBCWarningSpeed) {
        super(sBCWarningSpeed.speedWarningState, sBCWarningSpeed.speedWarningUnit, sBCWarningSpeed.speedWarning);
    }

    public short getComponentType() {
        return 51;
    }

    public short getElementType() {
        return 10;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.speedWarningState = dataInputStream.readBoolean();
        this.speedWarningUnit = dataInputStream.readInt();
        this.speedWarning = dataInputStream.readShort();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeBoolean(this.speedWarningState);
        dataOutputStream.writeInt(this.speedWarningUnit);
        dataOutputStream.writeShort(this.speedWarning);
        return true;
    }
}

