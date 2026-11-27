/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.event.ATIPEvent;
import de.audi.atip.hmi.event.ATIPEventListener;
import de.audi.atip.hmi.event.ATIPNotifyEvent;
import de.audi.atip.hmi.view.IPreloadManager;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.fwhmi.EventQueue;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.ImageLoader;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Graphics;
import fi.hybrid.hwg.LoadQueue;
import fi.hybrid.hwg.Platform;
import java.io.IOException;
import java.util.ArrayList;
import java.util.HashMap;
import fi.hybrid.hwg.Drawable;

public class PreloadManager
extends Thread
implements ATIPEventListener,
IPreloadManager {
    private static final int POLL_INTERVALL_PRELOADING = 30;
    private static final int POLL_INTERVALL_IDLE = 1000000000;
    protected HashMap staticBitmaps = new HashMap();
    private ImageLoader imageLoader;
    private HWGManager hwgManager;
    private Graphics graphicsHWG;
    private int terminalID;
    private ArrayList bitmapsForPreloading = new ArrayList();
    private int[] currentLoadingBatchIDs;
    private LoadQueue.Batch currentLoadingBatch;
    private boolean stopped = false;
    private LogChannel logPreloading = Framework.getLogChannel("Fw.Preloading");

    public PreloadManager() {
        this.setPriority(1);
    }

    public void initialize(HWGManager hWGManager, ImageLoader imageLoader, Graphics graphics, int n) {
        this.hwgManager = hWGManager;
        this.imageLoader = imageLoader;
        this.graphicsHWG = graphics;
        this.terminalID = n;
        this.stopped = false;
    }

    public synchronized Bitmap getPreloadImage(int n, String string, int n2) {
        if (!this.stopped) {
            Integer n3 = new Integer(n);
            Bitmap bitmap = (Bitmap)this.staticBitmaps.get(n3);
            if (bitmap == null) {
                if (this.isBitmapInCurrentBatch(n)) {
                    this.aquireBitmaps();
                    this.destroyCurrentBatch();
                    bitmap = (Bitmap)this.staticBitmaps.get(n3);
                }
                if (bitmap == null) {
                    bitmap = (Bitmap)this.imageLoader.doLoadHybridBitmap(n, string, false, n2);
                    this.insertAndUploadBitmap(bitmap, new Integer(n));
                    this.logPreloading.log(10000000, "PreloadManager#getPreloadImage image %1 was not preloaded yet", (long)n);
                } else {
                    this.logPreloading.log(10000000, "PreloadManager#getPreloadImage retrieved already preloaded image %1", (long)n);
                }
            } else {
                this.logPreloading.log(10000000, "PreloadManager#getPreloadImage retrieved already preloaded image %1", (long)n);
            }
            return bitmap;
        }
        this.logPreloading.log(10000, "PreloadManager#getPreloadImage preloading already stopped and images destroyed");
        return (Bitmap)this.imageLoader.getHybridErrorImage();
    }

    private boolean isBitmapInCurrentBatch(int n) {
        if (this.currentLoadingBatchIDs != null) {
            for (int i = 0; i < this.currentLoadingBatchIDs.length; ++i) {
                if (this.currentLoadingBatchIDs[i] == n) {
                    return true;
                }
            }
        }
        return false;
    }

    private synchronized void aquireBitmaps() {
        if (this.currentLoadingBatch != null) {
            Bitmap bitmap;
            Integer n;
            for (int i = 0; i < this.currentLoadingBatchIDs.length && this.currentLoadingBatch.isCompleted(i); ++i) {
                try {
                    bitmap = this.currentLoadingBatch.acquireBitmap(i);
                    n = new Integer(this.currentLoadingBatchIDs[i]);
                    this.insertAndUploadBitmap(bitmap, n);
                }
                catch (IOException iOException) {
                    this.logPreloading.log(10000, "PreloadManager#aquireBitmaps ioexception loading batch");
                }
            }
        }
    }

    public synchronized void addPreloadingBatch(int[] nArray) {
        if (nArray != null) {
            if (this.bitmapsForPreloading.size() == 0) {
                this.interrupt();
            }
            this.bitmapsForPreloading.add(nArray);
        }
    }

    public synchronized void addPreloadingBatches(int[][] nArray) {
        if (nArray != null) {
            for (int i = 0; i < nArray.length; ++i) {
                if (nArray[i] != null) {
                    this.addPreloadingBatch(nArray[i]);
                }
            }
            this.logPreloading.log(10000000, "PreloadManager#addPreloadingBatch added next batch for preloading");
        }
    }

    private synchronized void enqueueNextBatch() {
        while (this.currentLoadingBatchIDs == null && this.bitmapsForPreloading.size() > 0) {
            this.currentLoadingBatchIDs = (int[])(Object)this.bitmapsForPreloading.remove(0);
            this.currentLoadingBatchIDs = this.adjustBatch(this.currentLoadingBatchIDs);
        }
        if (this.currentLoadingBatchIDs != null) {
            LoadQueue loadQueue = Platform.getInstance().getLoadQueue();
            int[] nArray;
            String[] stringArray;
            boolean[] blArray;
            int n = this.currentLoadingBatchIDs.length;
            nArray = new int[n];
            stringArray = new String[n];
            blArray = new boolean[n];
            for (int i = 0; i < n; ++i) {
                nArray[i] = 1;
                blArray[i] = false;
                stringArray[i] = null;
            }
            this.currentLoadingBatch = loadQueue.createAndEnqueueBatch(this.graphicsHWG, nArray, stringArray, blArray);
        } else {
            this.logPreloading.log(10000000, "PreloadManager#enqueueNextBatch no more bitmaps left for preloading");
        }
    }

    private int[] adjustBatch(int[] nArray) {
        int n = 0;
        for (int i = 0; i < nArray.length; ++i) {
            if (this.staticBitmaps.get(new Integer(nArray[i])) != null) {
                ++n;
                nArray[i] = -1;
            }
        }
        if (n > 0) {
            if (n == nArray.length) {
                return null;
            }
            int[] nArray2 = new int[nArray.length - n];
            int n2 = 0;
            for (int i = 0; i < nArray.length; ++i) {
                if (!(nArray[i] == -1)) {
                    nArray2[n2] = nArray[i];
                    ++n2;
                }
            }
            return nArray2;
        }
        return nArray;
    }

    public void run() {
        this.logPreloading.log(10000000, "PreloadManager#run startPreloading now");
        if (!this.stopped) {
            this.enqueueNextBatch();
            this.doPolling();
        }
    }

    public synchronized void stopAndDestroyRessources() {
        this.stopped = true;
    }

    private void doPolling() {
        while (!this.stopped) {
            if (this.pollForBatch()) {
                EventQueue.getEventSink().postEvent(new ATIPNotifyEvent(this, 10603));
            }
            try {
                if (this.isPreloadingNeeded()) {
                    Thread.sleep(30L);
                }
                else {
                    this.logPreloading.log(10000000, "PreloadManager#doPolling currently no more bitmaps to preload, sleep for very long");
                    Thread.sleep(1000000000L);
                }
            }
            catch (InterruptedException interruptedException) {
                this.logPreloading.log(10000000, "PreloadManager#doPolling interruptedException restarting polling");
                if (this.isPreloadingNeeded()) {
                    this.enqueueNextBatch();
                }
            }
        }
        if (this.stopped) {
            this.destroyCurrentBatch();
        }
    }

    private synchronized boolean isPreloadingNeeded() {
        return this.bitmapsForPreloading.size() > 0;
    }

    private synchronized boolean pollForBatch() {
        if (this.currentLoadingBatch != null) {
            if (this.currentLoadingBatch.isAllCompleted()) {
                return true;
            }
            return false;
        }
        return false;
    }

    private void insertAndUploadBitmap(Bitmap bitmap, Integer n) {
        if ((Bitmap)this.staticBitmaps.get(n) == null) {
            this.staticBitmaps.put(n, bitmap);
            this.logPreloading.log(10000000, "PreloadManager#insertNextBitmap inserted bitmap with ID: %1 into cache", (long)n.intValue());
        } else {
            this.graphicsHWG.destroyDrawable(bitmap);
            this.logPreloading.log(10000000, "PreloadManager#insertNextBitmap bitmap with ID: %1 was already in cache", (long)n.intValue());
        }
    }

    protected synchronized void destroyCurrentBatch() {
        LoadQueue loadQueue = Platform.getInstance().getLoadQueue();
        if (this.currentLoadingBatch != null) {
            loadQueue.destroy(this.currentLoadingBatch);
            this.currentLoadingBatch = null;
            this.currentLoadingBatchIDs = null;
        } else {
            this.logPreloading.log(10000, "PreloadManager#destroyBatch batch already destroyed");
        }
    }

    public synchronized void processEvent(ATIPEvent aTIPEvent) {
        if (aTIPEvent.getID() == 10603) {
            this.aquireBitmaps();
            this.destroyCurrentBatch();
            if (this.isPreloadingNeeded()) {
                this.enqueueNextBatch();
            }
        }
    }
}

