/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.sdarstuner;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.sdarstuner.RadioText;

public final class RadioTextImpl
extends RadioText
implements DSIStreamElement {
    public RadioTextImpl() {
    }

    public RadioTextImpl(short s, String string, String string2, String string3, String string4, String string5, String string6, String string7) {
        super(s, string, string2, string3, string4, string5, string6, string7);
    }

    public RadioTextImpl(RadioText radioText) {
        super(radioText.StationNumber, radioText.ShortArtistName, radioText.LongArtistName, radioText.ArtistID, radioText.ShortProgramTitle, radioText.LongProgramTitle, radioText.ProgramID, radioText.Composer);
    }

    public short getComponentType() {
        return 44;
    }

    public short getElementType() {
        return 5;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.StationNumber = dataInputStream.readShort();
        try {
            this.ShortArtistName = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.ShortArtistName = "Invalid String";
        }
        try {
            this.LongArtistName = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.LongArtistName = "Invalid String";
        }
        try {
            this.ArtistID = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.ArtistID = "Invalid String";
        }
        try {
            this.ShortProgramTitle = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.ShortProgramTitle = "Invalid String";
        }
        try {
            this.LongProgramTitle = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.LongProgramTitle = "Invalid String";
        }
        try {
            this.ProgramID = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.ProgramID = "Invalid String";
        }
        try {
            this.Composer = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.Composer = "Invalid String";
        }
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeShort(this.StationNumber);
        if (null != this.ShortArtistName) {
            dataOutputStream.writeUTF(this.ShortArtistName);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.LongArtistName) {
            dataOutputStream.writeUTF(this.LongArtistName);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.ArtistID) {
            dataOutputStream.writeUTF(this.ArtistID);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.ShortProgramTitle) {
            dataOutputStream.writeUTF(this.ShortProgramTitle);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.LongProgramTitle) {
            dataOutputStream.writeUTF(this.LongProgramTitle);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.ProgramID) {
            dataOutputStream.writeUTF(this.ProgramID);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.Composer) {
            dataOutputStream.writeUTF(this.Composer);
        } else {
            dataOutputStream.writeUTF("");
        }
        return true;
    }
}

