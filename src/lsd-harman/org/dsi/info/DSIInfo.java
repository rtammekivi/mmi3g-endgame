/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.info;

import java.io.DataInputStream;
import java.io.IOException;
import java.io.InputStream;

public class DSIInfo {
    private static final String DSIINFODATAFILENAME = "DSIInfo.bin";
    short coreVersionMajor = 0;
    short coreVersionMinor = 0;
    short generatorVersionMajor = 0;
    short generatorVersionMinor = 0;
    short generatorVersionPatch = 0;
    long buildDateTime = 0L;
    String buildDateTimeString = "- not defined -";
    String buildCompiler = "- not defined -";
    String buildUser = "- not defined -";
    int numberOfServices = 0;

    public DSIInfo() {
        this.load();
    }

    private void load() {
        InputStream inputStream = DSIInfo.class.getResourceAsStream(DSIINFODATAFILENAME);
        if (null != inputStream) {
            DataInputStream dataInputStream = new DataInputStream(inputStream);
            try {
                this.coreVersionMajor = dataInputStream.readShort();
                this.coreVersionMinor = dataInputStream.readShort();
                this.generatorVersionMajor = dataInputStream.readShort();
                this.generatorVersionMinor = dataInputStream.readShort();
                this.generatorVersionPatch = dataInputStream.readShort();
                this.buildDateTime = dataInputStream.readLong();
                this.buildDateTimeString = dataInputStream.readUTF();
                this.buildCompiler = dataInputStream.readUTF();
                this.buildUser = dataInputStream.readUTF();
                this.numberOfServices = dataInputStream.readInt();
                if (0 < this.numberOfServices) {
                    // empty if block
                }
                dataInputStream.close();
                inputStream.close();
            }
            catch (IOException iOException) {
                System.err.println("failed reading generated data : error in reading DSIInfo.bin");
            }
        } else {
            System.err.println("failed reading generated data : DSIInfo.bin not found in JAR packet");
        }
    }

    public short getCoreVersionMajor() {
        return this.coreVersionMajor;
    }

    public short getCoreVersionMinor() {
        return this.coreVersionMinor;
    }

    public short getCoreVersion() {
        return (short)(this.getCoreVersionMajor() * 256 + this.getCoreVersionMinor());
    }

    public String getCoreVersionString() {
        return String.valueOf(this.getCoreVersionMajor() + "." + String.valueOf(this.getCoreVersionMinor()));
    }

    public short getGeneratorVersionMajor() {
        return this.generatorVersionMajor;
    }

    public short getGeneratorVersionMinor() {
        return this.generatorVersionMinor;
    }

    public short getGeneratorVersionPatch() {
        return this.generatorVersionPatch;
    }

    public short getGeneratorVersion() {
        return (short)(this.getGeneratorVersionMajor() * 256 + this.getGeneratorVersionMinor());
    }

    public String getGeneratorVersionString() {
        return String.valueOf(this.getGeneratorVersionMajor()) + "." + String.valueOf(this.getGeneratorVersionMinor()) + "." + String.valueOf(this.getGeneratorVersionPatch());
    }

    public long getBuildDateTime() {
        return this.buildDateTime;
    }

    public String getBuildDateTimeString() {
        return this.buildDateTimeString;
    }

    public String getBuildCompiler() {
        return this.buildCompiler;
    }

    public String getBuildUser() {
        return this.buildUser;
    }

    public static String getFunctionCatalogFilename() {
        return "./data/dsifunctions.xml";
    }

    public static String getFunctionCatalogContent() {
        return "- not available -";
    }

    public String toString() {
        String string = "dsigen v" + this.getGeneratorVersionString() + " - core v" + this.getCoreVersionString();
        return string;
    }
}

