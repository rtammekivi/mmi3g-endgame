/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.navigation;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import com.harmanbecker.dsi.navigation.LocationDescriptorImpl;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.LocationDescriptor;

public final class LocationImpl
extends Location
implements DSIStreamElement {
    public LocationImpl() {
    }

    public LocationImpl(int n, boolean bl, LocationDescriptor[] locationDescriptorArray, LocationDescriptor[] locationDescriptorArray2, LocationDescriptor[] locationDescriptorArray3) {
        super(n, bl, locationDescriptorArray, locationDescriptorArray2, locationDescriptorArray3);
    }

    public LocationImpl(Location location) {
        super(location.versionOfLocationStructure, location.versionOfLocationStructureValid, location.location, location.detail, location.guidable);
    }

    public short getComponentType() {
        return 11;
    }

    public short getElementType() {
        return 23;
    }

    public boolean decodePayload(final DataInputStream dataInputStream) throws IOException {
        super.versionOfLocationStructure = dataInputStream.readInt();
        super.versionOfLocationStructureValid = dataInputStream.readBoolean();
        final int int1 = dataInputStream.readInt();
        super.location = new LocationDescriptor[int1];
        if (0 < int1) {
            for (int i = 0; i < int1; ++i) {
                final LocationDescriptorImpl locationDescriptorImpl = new LocationDescriptorImpl();
                locationDescriptorImpl.decodePayload(dataInputStream);
                super.location[i] = locationDescriptorImpl;
            }
        }
        final int int2 = dataInputStream.readInt();
        super.detail = new LocationDescriptor[int2];
        if (0 < int2) {
            for (int j = 0; j < int2; ++j) {
                final LocationDescriptorImpl locationDescriptorImpl2 = new LocationDescriptorImpl();
                locationDescriptorImpl2.decodePayload(dataInputStream);
                super.detail[j] = locationDescriptorImpl2;
            }
        }
        final int int3 = dataInputStream.readInt();
        super.guidable = new LocationDescriptor[int3];
        if (0 < int3) {
            for (int k = 0; k < int3; ++k) {
                final LocationDescriptorImpl locationDescriptorImpl3 = new LocationDescriptorImpl();
                locationDescriptorImpl3.decodePayload(dataInputStream);
                super.guidable[k] = locationDescriptorImpl3;
            }
        }
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.versionOfLocationStructure);
        dataOutputStream.writeBoolean(this.versionOfLocationStructureValid);
        if (null != this.location) {
            dataOutputStream.writeInt(this.location.length);
            for (int n = 0; n < this.location.length; ++n) {
                LocationDescriptorImpl locationDescriptorImpl = new LocationDescriptorImpl(this.location[n]);
                locationDescriptorImpl.encodePayload(dataOutputStream);
            }
        } else {
            dataOutputStream.writeInt(0);
        }
        if (null != this.detail) {
            dataOutputStream.writeInt(this.detail.length);
            for (int n = 0; n < this.detail.length; ++n) {
                LocationDescriptorImpl locationDescriptorImpl = new LocationDescriptorImpl(this.detail[n]);
                locationDescriptorImpl.encodePayload(dataOutputStream);
            }
        } else {
            dataOutputStream.writeInt(0);
        }
        if (null != this.guidable) {
            dataOutputStream.writeInt(this.guidable.length);
            for (int n = 0; n < this.guidable.length; ++n) {
                LocationDescriptorImpl locationDescriptorImpl = new LocationDescriptorImpl(this.guidable[n]);
                locationDescriptorImpl.encodePayload(dataOutputStream);
            }
        } else {
            dataOutputStream.writeInt(0);
        }
        return true;
    }
}

