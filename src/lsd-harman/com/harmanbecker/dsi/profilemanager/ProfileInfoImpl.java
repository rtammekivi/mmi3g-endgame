/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.profilemanager;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.profilemanager.ProfileInfo;

public final class ProfileInfoImpl
extends ProfileInfo
implements DSIStreamElement {
    public ProfileInfoImpl() {
    }

    public ProfileInfoImpl(long l, String string, String string2, long[] lArray) {
        super(l, string, string2, lArray);
    }

    public ProfileInfoImpl(ProfileInfo profileInfo) {
        super(profileInfo.num, profileInfo.name, profileInfo.pin, profileInfo.accessRightsToProfile);
    }

    public short getComponentType() {
        return 42;
    }

    public short getElementType() {
        return 2;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.num = dataInputStream.readLong();
        try {
            this.name = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.name = "Invalid String";
        }
        try {
            this.pin = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.pin = "Invalid String";
        }
        int n = dataInputStream.readInt();
        this.accessRightsToProfile = new long[n];
        if (0 < n) {
            for (int i = 0; i < n; ++i) {
                this.accessRightsToProfile[i] = dataInputStream.readLong();
            }
        }
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeLong(this.num);
        if (null != this.name) {
            dataOutputStream.writeUTF(this.name);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.pin) {
            dataOutputStream.writeUTF(this.pin);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.accessRightsToProfile) {
            dataOutputStream.writeInt(this.accessRightsToProfile.length);
            for (int i = 0; i < this.accessRightsToProfile.length; ++i) {
                dataOutputStream.writeLong(this.accessRightsToProfile[i]);
            }
        } else {
            dataOutputStream.writeInt(0);
        }
        return true;
    }
}

