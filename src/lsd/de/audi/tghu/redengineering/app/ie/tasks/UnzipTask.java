/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.redengineering.app.ie.tasks;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.redengineering.app.ie.IEApp;
import de.audi.tghu.redengineering.app.ie.IEClient;
import java.io.BufferedInputStream;
import java.io.BufferedOutputStream;
import java.io.File;
import java.io.FileOutputStream;
import java.io.IOException;
import java.util.Enumeration;
import java.util.zip.ZipEntry;
import java.util.zip.ZipFile;

public class UnzipTask
implements Runnable {
    private final IEApp ieApp;
    private final LogChannel lc;

    public UnzipTask(IEApp iEApp) {
        this.ieApp = iEApp;
        this.lc = iEApp.getLogChannel();
    }

    public void run() {
        Thread.currentThread().setName(Thread.currentThread().getName() + "UnzipTask");
        this.lc.log(10000000, 1114262);
        try {
            this.unzip(IEClient.IE_ZIPFILE, IEClient.EXCHANGE_DIR);
            this.ieApp.unzipFinished(true);
        }
        catch (Exception exception) {
            this.lc.log(10000, 1114263, (Throwable)exception);
            this.ieApp.unzipFinished(false);
        }
    }

    void unzip(File file, File file2) throws IOException {
        ZipFile zipFile = new ZipFile(file);
        Enumeration enumeration = zipFile.entries();
        while (enumeration.hasMoreElements()) {
            this.unzip(zipFile, (ZipEntry)enumeration.nextElement(), file2);
        }
        zipFile.close();
    }

    private void unzip(ZipFile zipFile, ZipEntry zipEntry, File file) throws IOException {
        String string = zipEntry.getName();
        File file2 = new File(file, string);
        this.lc.log(10000000, "UnzipTask.unzip() Extract '%1' --> '%2'", (Object)string, (Object)file2);
        BufferedInputStream bufferedInputStream = new BufferedInputStream(zipFile.getInputStream(zipEntry));
        BufferedOutputStream bufferedOutputStream = new BufferedOutputStream(new FileOutputStream(file2));
        byte[] byArray = new byte[4096];
        int n = 0;
        long l = 0L;
        while ((n = bufferedInputStream.read(byArray, 0, 4096)) != -1) {
            bufferedOutputStream.write(byArray, 0, n);
            l += (long)n;
        }
        bufferedInputStream.close();
        bufferedOutputStream.close();
        this.lc.log(10000000, "UnzipTask.unzip() '%1' (%2 bytes)", (Object)file2, l);
    }
}

