/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.combi.app.pool;

import de.audi.atip.hmi.combi.CombiElementBank;
import de.audi.tghu.combi.app.CombiListFrame;
import de.audi.tghu.combi.app.CombiNaviFrame;
import de.audi.tghu.combi.app.CombiStatusFrame;
import java.util.ArrayList;

public class CombiFramePool {
    private static CombiFramePool instance = null;
    private ArrayList naviFramePool = new ArrayList();
    private ArrayList statusFramePool = new ArrayList();
    private ArrayList listFramePool = new ArrayList();

    private CombiFramePool() {
    }

    public static synchronized CombiFramePool getInstance() {
        if (instance == null) {
            instance = new CombiFramePool();
        }
        return instance;
    }

    public synchronized CombiNaviFrame getNewNaviFrame(CombiElementBank combiElementBank, boolean bl) {
        CombiNaviFrame combiNaviFrame = null;
        if (this.naviFramePool.isEmpty()) {
            combiNaviFrame = new CombiNaviFrame(combiElementBank, bl);
        } else {
            combiNaviFrame = (CombiNaviFrame)this.naviFramePool.get(0);
            this.naviFramePool.remove(0);
            combiNaviFrame.copyData(combiElementBank, bl);
        }
        return combiNaviFrame;
    }

    public synchronized CombiNaviFrame getEmptyNaviFrame() {
        CombiNaviFrame combiNaviFrame = null;
        if (this.naviFramePool.isEmpty()) {
            combiNaviFrame = new CombiNaviFrame();
        } else {
            combiNaviFrame = (CombiNaviFrame)this.naviFramePool.get(0);
            this.naviFramePool.remove(0);
        }
        return combiNaviFrame;
    }

    public synchronized CombiListFrame getNewListFrame(CombiElementBank combiElementBank, boolean bl) {
        CombiListFrame combiListFrame = null;
        if (this.listFramePool.isEmpty()) {
            combiListFrame = new CombiListFrame(combiElementBank, bl);
        } else {
            combiListFrame = (CombiListFrame)this.listFramePool.get(0);
            this.listFramePool.remove(0);
            combiListFrame.copyData(combiElementBank, bl);
        }
        return combiListFrame;
    }

    public synchronized CombiListFrame getEmptyListFrame() {
        CombiListFrame combiListFrame = null;
        if (this.listFramePool.isEmpty()) {
            combiListFrame = new CombiListFrame();
        } else {
            combiListFrame = (CombiListFrame)this.listFramePool.get(0);
            this.listFramePool.remove(0);
        }
        return combiListFrame;
    }

    public synchronized CombiStatusFrame getNewStatusFrame(CombiElementBank combiElementBank, boolean bl) {
        CombiStatusFrame combiStatusFrame = null;
        if (this.statusFramePool.isEmpty()) {
            combiStatusFrame = new CombiStatusFrame(combiElementBank, bl);
        } else {
            combiStatusFrame = (CombiStatusFrame)this.statusFramePool.get(0);
            this.statusFramePool.remove(0);
            combiStatusFrame.copyData(combiElementBank, bl);
        }
        return combiStatusFrame;
    }

    public synchronized CombiStatusFrame getEmptyStatusFrame() {
        CombiStatusFrame combiStatusFrame = null;
        if (this.statusFramePool.isEmpty()) {
            combiStatusFrame = new CombiStatusFrame();
        } else {
            combiStatusFrame = (CombiStatusFrame)this.statusFramePool.get(0);
            this.statusFramePool.remove(0);
        }
        return combiStatusFrame;
    }

    public synchronized void add(CombiNaviFrame combiNaviFrame) {
        this.naviFramePool.add(combiNaviFrame);
    }

    public synchronized void add(CombiListFrame combiListFrame) {
        this.listFramePool.add(combiListFrame);
    }

    public synchronized void add(CombiStatusFrame combiStatusFrame) {
        this.statusFramePool.add(combiStatusFrame);
    }

    public String getSizes() {
        return "FramePool | Navi: " + this.naviFramePool.size() + " | List: " + this.listFramePool.size() + " | Status: " + this.statusFramePool.size() + "";
    }
}

