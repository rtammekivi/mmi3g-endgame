/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.combi.app.pool;

import de.audi.tghu.combi.app.CombiListFrame;
import de.audi.tghu.combi.app.CombiNaviFrame;
import de.audi.tghu.combi.app.CombiStatusFrame;
import de.audi.tghu.combi.app.commandqueue.CombiHideScreenCommand;
import de.audi.tghu.combi.app.commandqueue.CombiListScreenCommand;
import de.audi.tghu.combi.app.commandqueue.CombiNaviScreenCommand;
import de.audi.tghu.combi.app.commandqueue.CombiStatusScreenCommand;
import java.util.ArrayList;

public class CombiCommandPool {
    private static CombiCommandPool instance = null;
    {
        this.lastID = 0;
    }
    private ArrayList naviCommandsPool = new ArrayList();
    private ArrayList statusCommandsPool = new ArrayList();
    private ArrayList listCommandsPool = new ArrayList();
    private ArrayList hideCommandsPool = new ArrayList();
    private int lastID;

    private CombiCommandPool() {
    }

    public static synchronized CombiCommandPool getInstance() {
        if (instance == null) {
            instance = new CombiCommandPool();
        }
        return instance;
    }

    public synchronized CombiNaviScreenCommand getNewNaviCommand(CombiStatusFrame combiStatusFrame, CombiNaviFrame combiNaviFrame, boolean bl) {
        CombiNaviScreenCommand combiNaviScreenCommand = null;
        if (this.naviCommandsPool.isEmpty()) {
            combiNaviScreenCommand = new CombiNaviScreenCommand(combiStatusFrame, combiNaviFrame, bl);
        } else {
            combiNaviScreenCommand = (CombiNaviScreenCommand)this.naviCommandsPool.get(0);
            this.naviCommandsPool.remove(0);
            combiNaviScreenCommand.setData(combiStatusFrame, combiNaviFrame);
            combiNaviScreenCommand.setHidden(bl);
        }
        combiNaviScreenCommand.setID(this.getNewCommandID());
        return combiNaviScreenCommand;
    }

    public synchronized CombiListScreenCommand getNewListCommand(CombiStatusFrame combiStatusFrame, CombiListFrame combiListFrame) {
        CombiListScreenCommand combiListScreenCommand = null;
        if (this.listCommandsPool.isEmpty()) {
            combiListScreenCommand = new CombiListScreenCommand(combiStatusFrame, combiListFrame, false);
        } else {
            combiListScreenCommand = (CombiListScreenCommand)this.listCommandsPool.get(0);
            this.listCommandsPool.remove(0);
            combiListScreenCommand.setData(combiStatusFrame, combiListFrame);
        }
        combiListScreenCommand.setID(this.getNewCommandID());
        if (combiStatusFrame.getCiElementSubtitle().dirty) {
            combiListFrame.setUpdated(true);
        }
        return combiListScreenCommand;
    }

    public synchronized CombiStatusScreenCommand getNewStatusCommand(CombiStatusFrame combiStatusFrame) {
        CombiStatusScreenCommand combiStatusScreenCommand = null;
        if (this.statusCommandsPool.isEmpty()) {
            combiStatusScreenCommand = new CombiStatusScreenCommand(combiStatusFrame, false);
        } else {
            combiStatusScreenCommand = (CombiStatusScreenCommand)this.statusCommandsPool.get(0);
            this.statusCommandsPool.remove(0);
            combiStatusScreenCommand.setData(combiStatusFrame);
        }
        combiStatusScreenCommand.setID(this.getNewCommandID());
        return combiStatusScreenCommand;
    }

    public synchronized CombiHideScreenCommand getNewHideCommand(CombiStatusFrame combiStatusFrame, int n) {
        CombiHideScreenCommand combiHideScreenCommand = null;
        if (this.hideCommandsPool.isEmpty()) {
            combiHideScreenCommand = new CombiHideScreenCommand(combiStatusFrame, n);
        } else {
            combiHideScreenCommand = (CombiHideScreenCommand)this.hideCommandsPool.get(0);
            this.hideCommandsPool.remove(0);
            combiHideScreenCommand.setData(combiStatusFrame, n);
        }
        combiHideScreenCommand.setID(this.getNewCommandID());
        return combiHideScreenCommand;
    }

    public synchronized void add(CombiNaviScreenCommand combiNaviScreenCommand) {
        this.naviCommandsPool.add(combiNaviScreenCommand);
        combiNaviScreenCommand.setID(-1);
    }

    public synchronized void add(CombiListScreenCommand combiListScreenCommand) {
        this.listCommandsPool.add(combiListScreenCommand);
        combiListScreenCommand.setID(-1);
    }

    public synchronized void add(CombiStatusScreenCommand combiStatusScreenCommand) {
        this.statusCommandsPool.add(combiStatusScreenCommand);
        combiStatusScreenCommand.setID(-1);
    }

    public synchronized void add(CombiHideScreenCommand combiHideScreenCommand) {
        this.hideCommandsPool.add(combiHideScreenCommand);
        combiHideScreenCommand.setID(-1);
    }

    public String getSizes() {
        return "CommandPool | Navi: " + this.naviCommandsPool.size() + " | List: " + this.listCommandsPool.size() + " | Status: " + this.statusCommandsPool.size() + " | Hide: " + this.hideCommandsPool.size();
    }

    private int getNewCommandID() {
        if (this.lastID == 100000) {
            this.lastID = 0;
        }
        return this.lastID++;
    }
}

