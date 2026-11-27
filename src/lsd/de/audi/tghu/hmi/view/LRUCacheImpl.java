/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.hmi.view.Bin;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.LRUCache;
import fi.hybrid.hwg.Bitmap;
import java.util.HashMap;
import java.util.Map;

public class LRUCacheImpl
implements LRUCache {
    Map myHashMap = new HashMap();
    Item listStart = new Item();
    Item listEnd = new Item();
    int maxSize;
    long storageSize;
    HMITerminalImpl terminal;
    static LogChannel logHybridCalls;
    static LogChannel logBinSizes;
    private static final boolean collectBinStats;
    static Object[] elements;

    public LRUCacheImpl(int n, HMITerminalImpl hMITerminalImpl) {
        this.maxSize = n;
        this.listStart.next = this.listEnd;
        this.listEnd.previous = this.listStart;
        this.terminal = hMITerminalImpl;
        logHybridCalls = Framework.getLogChannel("Ext.HybridHWGCalls");
    }

    void removeItem(Item item) {
        item.previous.next = item.next;
        item.next.previous = item.previous;
        if (collectBinStats && !Bin.releaseBitmap((Bitmap)item.value)) {
            logBinSizes.log(10000000, "LRUCacheImpl#removeItem bitmap doesn't fit in any bin, size: %1 : %2 ", (long)((Bitmap)item.value).getWidth(), (long)((Bitmap)item.value).getHeight());
        }
        try {
            logHybridCalls.log(10000000, "LRUCacheImpl#removeItem before destroyDrawable call");
            this.terminal.getHWGManager().getGraphicsHWG().destroyDrawable((Bitmap)item.value);
            logHybridCalls.log(10000000, "LRUCacheImpl#removeItem after destroyDrawable call");
        }
        catch (RuntimeException runtimeException) {
            logHybridCalls.log(1000, "LRUCacheImpl#removeItem couldn't destroy bitmap with id: %1, reason was: %2", (Object)item.key, (Object)runtimeException.getMessage());
        }
    }

    void insertHead(Item item) {
        item.previous = this.listStart;
        item.next = this.listStart.next;
        this.listStart.next.previous = item;
        this.listStart.next = item;
    }

    void moveToHead(Item item) {
        item.previous.next = item.next;
        item.next.previous = item.previous;
        item.previous = this.listStart;
        item.next = this.listStart.next;
        this.listStart.next.previous = item;
        this.listStart.next = item;
    }

    public Object get(Comparable comparable) {
        Item item = (Item)this.myHashMap.get(comparable);
        if (item == null) {
            return null;
        }
        if (item != this.listStart.next) {
            this.moveToHead(item);
        }
        return item.value;
    }

    public void put(Comparable comparable, Object object) {
        this.put(comparable, object, 0, 1);
    }

    public Object[] elements() {
        int n = 0;
        Item item = this.listStart.next;
        while (item != this.listEnd) {
            ++n;
            item = item.next;
        }
        if (elements == null || n > elements.length) {
            elements = new Object[n];
        }
        n = 0;
        item = this.listStart.next;
        while (item != this.listEnd) {
            LRUCacheImpl.elements[n] = item.value;
            ++n;
            item = item.next;
        }
        Object[] objectArray = new Object[n];
        System.arraycopy((Object)elements, 0, (Object)objectArray, 0, n);
        return objectArray;
    }

    public void clear() {
        while (this.myHashMap.size() > 0) {
            Item item = this.listEnd.previous;
            this.myHashMap.remove(item.key);
            this.storageSize -= item.size;
            this.removeItem(item);
        }
    }

    public void put(Comparable comparable, Object object, int n, int n2) {
        int n3;
        if (collectBinStats && !Bin.insertBitmap((Bitmap)object)) {
            logBinSizes.log(10000000, "LRUCacheImpl#put bitmap doesn't fit in any bin, size: %1 : %2 ", (long)((Bitmap)object).getWidth(), (long)((Bitmap)object).getHeight());
        }
        switch (n2) {
            case 3: {
                n3 = n;
                break;
            }
            case 2: {
                n3 = n * 3;
                break;
            }
            case 1: {
                n3 = n << 2;
                break;
            }
            default: {
                logBinSizes.log(10000, "LRUCacheImpl#unknown bitmap format: %1 ", (long)n2);
                return;
            }
        }
        Item item = (Item)this.myHashMap.get(comparable);
        if (item != null) {
            item.value = object;
            item.size = n3;
            this.moveToHead(item);
            return;
        }
        while (this.storageSize + (long)n3 > (long)this.maxSize && (item = this.listEnd.previous) != this.listStart) {
            this.storageSize -= item.size;
            this.myHashMap.remove(item.key);
            this.removeItem(item);
        }
        Item item2 = new Item(comparable, object, n3);
        this.insertHead(item2);
        this.myHashMap.put(comparable, item2);
        this.storageSize += (long)n3;
    }

    public void remove(Comparable comparable) {
        Item item = (Item)this.myHashMap.get(comparable);
        if (item == null) {
            return;
        }
        this.myHashMap.remove(comparable);
        this.removeItem(item);
    }

    public int size() {
        return this.myHashMap.size();
    }

    static {
        logBinSizes = Framework.getLogChannel("Ext.BinSizes");
        collectBinStats = System.getProperty("collectBinStats") != null;
    }

    static class Item {
        public Comparable key;
        public Object value;
        public long size;
        public Item previous;
        public Item next;

        public Item(Comparable comparable, Object object, long l) {
            this.key = comparable;
            this.value = object;
            this.size = l;
        }

        public Item() {
        }
    }
}

