/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.sound;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.sound.AmplifierInfo;

public final class AmplifierInfoImpl
extends AmplifierInfo
implements DSIStreamElement {
    public AmplifierInfoImpl() {
    }

    public AmplifierInfoImpl(int n, boolean bl, boolean bl2, boolean bl3, boolean bl4, boolean bl5, boolean bl6) {
        super(n, bl, bl2, bl3, bl4, bl5, bl6);
    }

    public AmplifierInfoImpl(AmplifierInfo amplifierInfo) {
        super(amplifierInfo.Amplifier, amplifierInfo.MU_Headphone1, amplifierInfo.MU_Headphone2, amplifierInfo.RU_Headphone1, amplifierInfo.RU_Headphone2, amplifierInfo.RSE_Headphone1, amplifierInfo.RSE_Headphone2);
    }

    public short getComponentType() {
        return 7;
    }

    public short getElementType() {
        return 16;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.Amplifier = dataInputStream.readInt();
        this.MU_Headphone1 = dataInputStream.readBoolean();
        this.MU_Headphone2 = dataInputStream.readBoolean();
        this.RU_Headphone1 = dataInputStream.readBoolean();
        this.RU_Headphone2 = dataInputStream.readBoolean();
        this.RSE_Headphone1 = dataInputStream.readBoolean();
        this.RSE_Headphone2 = dataInputStream.readBoolean();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.Amplifier);
        dataOutputStream.writeBoolean(this.MU_Headphone1);
        dataOutputStream.writeBoolean(this.MU_Headphone2);
        dataOutputStream.writeBoolean(this.RU_Headphone1);
        dataOutputStream.writeBoolean(this.RU_Headphone2);
        dataOutputStream.writeBoolean(this.RSE_Headphone1);
        dataOutputStream.writeBoolean(this.RSE_Headphone2);
        return true;
    }
}

