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
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.IOException;
import java.util.ArrayList;
import java.util.List;
import java.util.zip.ZipEntry;
import java.util.zip.ZipOutputStream;

public class ZipTask
implements Runnable {
    public static final int BUFFER_SIZE = 4096;
    private final IEApp ieApp;
    private final LogChannel lc;

    public ZipTask(IEApp iEApp) {
        this.ieApp = iEApp;
        this.lc = iEApp.getLogChannel();
    }

    public void run() {
        Thread.currentThread().setName(Thread.currentThread().getName() + "ZipTask");
        this.lc.log(10000000, 0x110090);
        try {
            List list = this.getFiles();
            int n = list.size();
            if (n == 0) {
                this.lc.log(1000000, 0x110091);
                this.ieApp.zipFinished(false);
                return;
            }
            this.lc.log(10000000, 1114258, (long)n);
            ZipOutputStream zipOutputStream = new ZipOutputStream(new BufferedOutputStream(new FileOutputStream(IEClient.IE_ZIPFILE)));
            zipOutputStream.setMethod(8);
            for (int i = 0; i < n; ++i) {
                File file = (File)list.get(i);
                String string = file.getAbsolutePath().substring(IEClient.EXCHANGE_DIR_LENGTH);
                this.addToZip(zipOutputStream, file, string);
            }
            zipOutputStream.close();
            this.ieApp.zipFinished(true);
        }
        catch (Exception exception) {
            this.lc.log(10000, 1114259, (Throwable)exception);
            this.ieApp.zipFinished(false);
        }
    }

    private List getFiles() {
        ArrayList arrayList = new ArrayList();
        this.addFile(arrayList, IEClient.IE_FILE_ADDRESSBOOK);
        this.addFile(arrayList, IEClient.IE_FILE_AUDIO);
        this.addFile(arrayList, IEClient.IE_FILE_NAVI_HB);
        this.addFile(arrayList, IEClient.IE_FILE_NAVI_ASIA);
        this.addFile(arrayList, IEClient.IE_FILE_NAVI_HMI);
        return arrayList;
    }

    private void addFile(List list, File file) {
        if (file.exists()) {
            this.lc.log(10000000, "ZipTask --> %1 found", (Object)file);
            list.add(file);
        } else {
            this.lc.log(1000000, "ZipTask --> %1 doesn't exist", (Object)file);
        }
    }

    void addToZip(ZipOutputStream zipOutputStream, File file, String string) throws IOException {
        this.lc.log(10000000, 1114260, (Object)file, (Object)string);
        ZipEntry zipEntry = new ZipEntry(string);
        zipOutputStream.putNextEntry(zipEntry);
        BufferedInputStream bufferedInputStream = new BufferedInputStream(new FileInputStream(file));
        byte[] byArray = new byte[4096];
        int n = 0;
        long l = 0L;
        while ((n = bufferedInputStream.read(byArray, 0, 4096)) != -1) {
            zipOutputStream.write(byArray, 0, n);
            l += (long)n;
        }
        bufferedInputStream.close();
        this.lc.log(10000000, "ZipTask.addToZip(%1, %2) --> %3 bytes", (Object)file, (Object)string, l);
        zipOutputStream.closeEntry();
    }
}

