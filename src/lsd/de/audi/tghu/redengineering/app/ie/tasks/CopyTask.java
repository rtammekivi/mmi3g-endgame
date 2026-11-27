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

public class CopyTask
implements Runnable {
    private final IEApp ieApp;
    private final LogChannel lc;
    private final File srcFile;
    private final File targetDir;

    public CopyTask(IEApp iEApp, File file, File file2) {
        this.ieApp = iEApp;
        this.lc = iEApp.getLogChannel();
        this.srcFile = file;
        this.targetDir = file2;
        this.lc.log(10000000, 1114267, (Object)file, (Object)file2);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void run() {
        File file = null;
        boolean bl = true;
        Thread.currentThread().setName(Thread.currentThread().getName() + "CopyTask");
        try {
            this.lc.log(10000000, 1114268);
            this.remountWritable(this.targetDir);
            file = new File(this.targetDir, this.srcFile.getName());
            if (file.exists()) {
                this.lc.log(10000000, 1114269, (Object)file);
                boolean bl2 = file.delete();
                if (!bl2) {
                    this.lc.log(10000, 1114270, (Object)file);
                    this.ieApp.copyFinished(false);
                    return;
                }
            } else {
                this.lc.log(10000000, 1114271, (Object)file);
            }
            BufferedInputStream bufferedInputStream = new BufferedInputStream(new FileInputStream(this.srcFile));
            BufferedOutputStream bufferedOutputStream = new BufferedOutputStream(new FileOutputStream(file));
            byte[] byArray = new byte[4096];
            int n = 0;
            while ((n = bufferedInputStream.read(byArray, 0, 4096)) != -1) {
                bufferedOutputStream.write(byArray, 0, n);
            }
            bufferedOutputStream.close();
            bufferedInputStream.close();
            bl = true;
        }
        catch (Exception exception) {
            this.lc.log(10000, 0x1100A0, (Object)this.srcFile, file, (Throwable)exception);
            bl = false;
        }
        finally {
            remountReadOnly(targetDir);
            ieApp.copyFinished(bl);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    private void remountWritable(File file) {
        if (file.equals(IEClient.EXCHANGE_DIR)) {
            return;
        }
        this.ieApp.getModelBank().adrExportLockedChoice.setValue(1);
        String string = "mount -uw " + file;
        try {
            this.lc.log(10000000, 0x1100A1, (Object)string);
            Runtime.getRuntime().exec(string);
            Thread.sleep(3000L);
        }
        catch (Exception exception) {
            this.lc.log(10000000, 1114274, (Object)string, (Throwable)exception);
        }
        finally {
            this.ieApp.getModelBank().adrExportLockedChoice.setValue(0);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    private void remountReadOnly(File file) {
        if (file.equals(IEClient.EXCHANGE_DIR)) {
            return;
        }
        String string = "mount -ur " + file;
        try {
            this.lc.log(10000000, 1114275, (Object)string);
            Runtime.getRuntime().exec(string);
        }
        catch (Exception exception) {
            this.lc.log(10000, 1114276, (Object)string, (Throwable)exception);
        }
        finally {
            this.ieApp.getModelBank().adrExportLockedChoice.setValue(0);
        }
    }
}

