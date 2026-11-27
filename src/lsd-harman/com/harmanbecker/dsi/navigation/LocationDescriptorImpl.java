/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.navigation;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.navigation.LocationDescriptor;

public final class LocationDescriptorImpl
extends LocationDescriptor
implements DSIStreamElement {
    public LocationDescriptorImpl() {
    }

    public LocationDescriptorImpl(int n, int n2, String string, int n3, int n4) {
        super(n, n2, string, n3, n4);
    }

    public LocationDescriptorImpl(LocationDescriptor locationDescriptor) {
        super(locationDescriptor.selectionCriterion, locationDescriptor.dataType, locationDescriptor.data, locationDescriptor.longitude, locationDescriptor.latitude);
    }

    public short getComponentType() {
        return 11;
    }

    public short getElementType() {
        return 25;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.selectionCriterion = dataInputStream.readInt();
        this.dataType = dataInputStream.readInt();
        try {
            this.data = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.data = "Invalid String";
        }
        this.longitude = dataInputStream.readInt();
        this.latitude = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.selectionCriterion);
        dataOutputStream.writeInt(this.dataType);
        if (null != this.data) {
            dataOutputStream.writeUTF(this.data);
        } else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeInt(this.longitude);
        dataOutputStream.writeInt(this.latitude);
        return true;
    }
}

