/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.navigation;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import com.harmanbecker.dsi.navigation.LocationImpl;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.TryBestMatchResultData;

public final class TryBestMatchResultDataImpl
extends TryBestMatchResultData
implements DSIStreamElement {
    public TryBestMatchResultDataImpl() {
    }

    public TryBestMatchResultDataImpl(Location location, short[] sArray) {
        super(location, sArray);
    }

    public TryBestMatchResultDataImpl(TryBestMatchResultData tryBestMatchResultData) {
        super(tryBestMatchResultData.location, tryBestMatchResultData.locationDescriptorStates);
    }

    public short getComponentType() {
        return 11;
    }

    public short getElementType() {
        return 39;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        LocationImpl locationImpl = new LocationImpl();
        locationImpl.decodePayload(dataInputStream);
        this.location = locationImpl;
        int n = dataInputStream.readInt();
        this.locationDescriptorStates = new short[n];
        if (0 < n) {
            for (int i = 0; i < n; ++i) {
                this.locationDescriptorStates[i] = dataInputStream.readShort();
            }
        }
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        if (null != this.location) {
            LocationImpl locationImpl;
            (locationImpl = new LocationImpl(this.location)).encodePayload(dataOutputStream);
        } else {
            LocationImpl locationImpl;
            (locationImpl = new LocationImpl(this.location)).encodePayload(dataOutputStream);
        }
        if (null != this.locationDescriptorStates) {
            dataOutputStream.writeInt(this.locationDescriptorStates.length);
            for (int i = 0; i < this.locationDescriptorStates.length; ++i) {
                dataOutputStream.writeShort(this.locationDescriptorStates[i]);
            }
        } else {
            dataOutputStream.writeInt(0);
        }
        return true;
    }
}

