/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carclimate;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carclimate.ACSetupInfo;

public final class ACSetupInfoImpl
extends ACSetupInfo
implements DSIStreamElement {
    public ACSetupInfoImpl() {
    }

    public ACSetupInfoImpl(int n, int n2, int n3, boolean bl) {
        super(n, n2, n3, bl);
    }

    public ACSetupInfoImpl(ACSetupInfo aCSetupInfo) {
        super(aCSetupInfo.row, aCSetupInfo.column, aCSetupInfo.dropDownBoxRow, aCSetupInfo.gUIDataValid);
    }

    public short getComponentType() {
        return 30;
    }

    public short getElementType() {
        return 9;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.row = dataInputStream.readInt();
        this.column = dataInputStream.readInt();
        this.dropDownBoxRow = dataInputStream.readInt();
        this.gUIDataValid = dataInputStream.readBoolean();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.row);
        dataOutputStream.writeInt(this.column);
        dataOutputStream.writeInt(this.dropDownBoxRow);
        dataOutputStream.writeBoolean(this.gUIDataValid);
        return true;
    }
}

