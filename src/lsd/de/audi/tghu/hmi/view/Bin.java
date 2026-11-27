/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;
import fi.hybrid.hwg.Bitmap;
import java.util.ArrayList;

public class Bin {
    static int workingSetSize;
    static Bin[] objectPools;
    static int overallWastage;
    private static LogChannel logBinSizes;
    int format;
    String formatString;
    int gridWidth;
    int gridHeight;
    int initialCapacity;
    int incrementSize;
    int noOfBins;
    int objectCount;
    int maxObjectcount;
    int internalWastage;
    ArrayList bitmaps = new ArrayList();

    public static void setWorkingSet(int n) {
        workingSetSize = n;
    }

    public static void initObjectPools(Bin[] binArray) {
        ArrayList arrayList = new ArrayList();
        if (binArray.length > 0) {
            arrayList.add(binArray[0]);
            Bin bin;
            int n;
            Bin bin2;
            int n2;
            block0: for (int i = 1; i < binArray.length; ++i) {
                bin = binArray[i];
                arrayList.add(bin);
                n = bin.gridWidth * bin.gridHeight;
                n2 = i - 1;
                bin2 = (Bin)arrayList.get(n2);
                while (bin2 != null && bin2.gridWidth * bin2.gridHeight > n) {
                    arrayList.remove(bin);
                    arrayList.add(n2, bin);
                    if (--n2 < 0) continue block0;
                    bin2 = (Bin)arrayList.get(n2);
                }
            }
        }
        objectPools = (Bin[])(Object)arrayList.toArray(binArray);
    }

    public Bin(int n, int n2, int n3, int n4, int n5) {
        this.format = n;
        if (n == 3) {
            this.formatString = "ALPHA";
        } else if (n == 1) {
            this.formatString = "RGBA";
        } else if (n == 2) {
            this.formatString = "RGB";
        }
        this.initialCapacity = n4;
        this.incrementSize = n5;
        this.noOfBins = n4 / n5;
        if (n4 % n5 != 0) {
            ++this.noOfBins;
        }
        this.gridWidth = n2;
        this.gridHeight = n3;
    }

    protected boolean addBitmap(Bitmap bitmap) {
        if (bitmap.getFormat() != this.format || bitmap.getWidth() > this.gridWidth || bitmap.getHeight() > this.gridHeight) {
            return false;
        }
        this.bitmaps.add(bitmap);
        ++this.objectCount;
        if (this.objectCount > this.maxObjectcount) {
            this.maxObjectcount = this.objectCount;
            if (this.maxObjectcount > this.initialCapacity) {
                int n = this.noOfBins;
                this.noOfBins = this.maxObjectcount / this.incrementSize;
                if (this.maxObjectcount % this.incrementSize != 0) {
                    ++this.noOfBins;
                }
                if (this.noOfBins > n) {
                    logBinSizes.log(10000000, "Bin#addBitmap-------------------dynamic growth for bin with format %1 ", (Object)this.formatString);
                    logBinSizes.log(10000000, "Bin#addBitmap-------------------new bitmap has width: %1 and height: %2 ", (long)bitmap.getWidth(), (long)bitmap.getHeight());
                    logBinSizes.log(10000000, "Bin#addBitmap-------------------%1 new bins allocated for bin with gridwith: %2 and gridheight: %3 ", (long)(this.noOfBins - n), (long)this.gridWidth, (long)this.gridHeight);
                    logBinSizes.log(10000000, "Bin#addBitmap-------------------number of bins now: %1", (long)this.noOfBins);
                }
            }
        }
        return true;
    }

    protected boolean removeBitmap(Bitmap bitmap) {
        if (bitmap.getFormat() != this.format || bitmap.getWidth() > this.gridWidth || bitmap.getHeight() > this.gridHeight) {
            return false;
        }
        this.bitmaps.remove(bitmap);
        --this.objectCount;
        return true;
    }

    protected void logStatistics() {
        this.internalWastage = 0;
        Bin.logBinSizes.log(10000000, "Bin#logStatistics  next bin has format: %1", this.formatString);
        Bin.logBinSizes.log(10000000, "Bin#logStatistics  currently %1 bitmaps in bin with  gridwidth: %2 gridheight: %3", this.objectCount, this.gridWidth, this.gridHeight);
        Bin.logBinSizes.log(10000000, "Bin#logStatistics  currently %1 bitmaps in bin with  gridwidth: %2 gridheight: %3", this.objectCount, this.gridWidth, this.gridHeight);
        Bin.logBinSizes.log(10000000, "Bin#logStatistics maximum of %1 bitmaps was in bin with gridwidth: %2 gridheight: %3", this.maxObjectcount, this.gridWidth, this.gridHeight);
        if (this.bitmaps.size() > 0) {
            Bin.logBinSizes.log(10000000, "Bin#logStatistics dump starting for  bin with gridwidth: %1 gridheight: %2", this.gridWidth, this.gridHeight);
            Bitmap bitmap;
            for (int size = this.bitmaps.size(), i = 0; i < size; ++i) {
                bitmap = (Bitmap)this.bitmaps.get(i);
                Bin.logBinSizes.log(10000000, "Bin#logStatistics next bitmap in bin has width: %1 height: %2", bitmap.getWidth(), bitmap.getHeight());
                int n = 4;
                if (this.format == 3) {
                    n = 1;
                }
                this.internalWastage += bitmap.getHeight() * (this.gridWidth - bitmap.getWidth()) * n;
                this.internalWastage += this.gridWidth * (this.gridHeight - bitmap.getHeight()) * n;
            }
            Bin.logBinSizes.log(10000000, "Bin#logStatistics internal wastage for  bin with gridwidth: %1 gridheight: %2 = %3 kb", this.gridWidth, this.gridHeight, this.internalWastage / 1024);
            Bin.logBinSizes.log(10000000, "Bin#logStatistics dump finished for  bin with gridwidth: %1 gridheight: %2", this.gridWidth, this.gridHeight);
        }
    }

    protected static boolean insertBitmap(Bitmap bitmap) {
        if (objectPools != null) {
            for (int i = 0; i < objectPools.length; ++i) {
                if (objectPools[i].addBitmap(bitmap)) {
                    return true;
                }
            }
        }
        logBinSizes.log(10000, "Bin#insertBitmap!!!!!!!!!!!!!!!!!!!!!!!!! no bin for bitmap width: %1 and height: %2 ", (long)bitmap.getWidth(), (long)bitmap.getHeight());
        return false;
    }

    protected static boolean releaseBitmap(Bitmap bitmap) {
        if (objectPools != null) {
            for (int i = 0; i < objectPools.length; ++i) {
                if (objectPools[i].removeBitmap(bitmap)) {
                    return true;
                }
            }
        }
        return false;
    }

    protected static void logBinStatistics() {
        overallWastage = 0;
        if (objectPools != null) {
            for (int i = 0; i < objectPools.length; ++i) {
                objectPools[i].logStatistics();
                overallWastage += objectPools[i].getInternalWastage();
            }
        }
        logBinSizes.log(10000000, "Bin#logStatistics overallWastage: %1 kb", (long)(overallWastage / 1024));
    }

    public int getInternalWastage() {
        return this.internalWastage;
    }

    static {
        logBinSizes = Framework.getLogChannel("Ext.BinSizes");
    }
}

