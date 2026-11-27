// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.navi.app.command;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.tghu.navi.app.Navigation;
import java.util.NoSuchElementException;
import de.audi.tghu.navi.app.dsi.NavigationDSIListener;
import java.util.Iterator;
import java.util.Collection;
import de.audi.tghu.navi.app.command.ext.Monitor;
import java.util.ArrayList;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.navi.app.command.Command;

public class CommandList
{
    public static final int MODE_SYNC = 0;
    public static final int MODE_ASYNC = 1;
    private static final int DEBUG_POPUP_UNDEFINED = -1;
    private static final int DEBUG_POPUP_DEACTIVATED = 0;
    private static final int DEBUG_POPUP_ACTIVATED = 1;
    public static final int STATUS_OK = 0;
    public static final int STATUS_STOPPED = 1;
    public static final int STATUS_ABORTED = 2;
    private static LogChannel logChannel;
    private ArrayList commands;
    private int debugPopupActivated;
    private int pos;
    private int mode;
    private String invocationSource;
    private int status;
    private Command activeCommand;
    private long queuingTime;
    private Monitor monitor;
    
    public CommandList() {
        this(0);
    }
    
    public CommandList(final int mode) {
        this.debugPopupActivated = -1;
        this.pos = -1;
        this.mode = 0;
        this.status = 0;
        this.activeCommand = null;
        this.queuingTime = 0L;
        this.monitor = null;
        this.mode = mode;
        this.commands = new ArrayList();
    }
    
    public Collection getCommands() {
        return this.commands;
    }
    
    public int getMode() {
        return this.mode;
    }
    
    public void setMode(final int mode) {
        this.mode = mode;
    }
    
    public String getName() {
        return (this.invocationSource == null) ? "UNKNOWN" : this.invocationSource;
    }
    
    public long getQueuingTime() {
        return this.queuingTime;
    }
    
    public void setQueuingTime(final long queuingTime) {
        this.queuingTime = queuingTime;
    }
    
    public void add(final Command command) {
        if (command == null) {
            return;
        }
        command.setCommandSequence(this);
        this.commands.add(command);
    }
    
    public void add(CommandList commandList) {
        if (commandList == null) {
            return;
        }
        Iterator iterator = commandList.commands.iterator();
        while (iterator.hasNext()) {
            Command command = (Command)iterator.next();
            this.add(command);
        }
    }
    
    public void execute(final String invocationSource) {
        this.invocationSource = invocationSource;
        NavigationDSIListener.getInstance().getQueue().add(this);
    }
    
    public void commandFinishedWithPostSequence(final CommandList list) {
        if (list != null && list.size() > 0) {
            final Iterator iterator = list.commands.iterator();
            while (iterator.hasNext()) {
                Command command1;
                (command1 = (Command)iterator.next()).setCommandSequence(this);
            }
            this.commands.addAll(this.pos + 1, list.commands);
            CommandList.logChannel.log(10000000, 262451, this);
        }
        this.commandFinished();
    }
    
    public boolean hasNext() {
        return this.status == 0 && this.pos + 1 < this.commands.size();
    }
    
    public int getPos() {
        return this.pos;
    }
    
    public int size() {
        return this.commands.size();
    }
    
    public Command next() {
        try {
            this.activeCommand = (Command)this.commands.get(this.pos + 1);
            ++this.pos;
            return this.activeCommand;
        }
        catch (final IndexOutOfBoundsException ex) {
            throw new NoSuchElementException();
        }
    }
    
    public boolean hasActiveCommand() {
        return this.activeCommand != null;
    }
    
    public Command getActiveCommand() {
        return this.activeCommand;
    }
    
    public int getStatus() {
        return this.status;
    }
    
    public void commandFinished() {
        synchronized (this) {
            this.activeCommand = null;
            this.notifyAll();
        }
    }
    
    public void stop(final String s) {
        CommandList.logChannel.log(10000000, "CommandList#stop( %1 ) - active command: %2, commandlist: %3", s, this.activeCommand, this);
        synchronized (this) {
            if (this.activeCommand != null) {
                this.activeCommand.stopped();
            }
            this.status = 1;
            this.commandFinished();
        }
    }
    
    public void commandAborted(long l) {
        String string = "ResultCode: " + l;
        this.commandAborted(string);
    }
    
    public void commandAborted(final Exception ex) {
        Navigation.handleDSIException(ex);
        this.commandAborted(ex.getMessage());
    }
    
    public void commandAborted(String string) {
        logChannel.log(10000, "CommandList#commandAborted( %1 ) - active command: %2, commandlist: %3", (Object)string, (Object)this.activeCommand, (Object)this);
        this.status = 2;
        this.commandFinished();
        String string2 = "Command " + (this.pos + 1) + '/' + this.size() + " aborted: ";
        String string3 = string != null ? string : "";
        this.showDebugPopup(string2, string3);
    }
    
    public Monitor getMonitor() {
        return this.monitor;
    }
    
    public void setMonitor(final Monitor monitor) {
        this.monitor = monitor;
    }
    
    public String toString() {
        final StringBuffer sb = new StringBuffer();
        if (this.invocationSource != null) {
            sb.append(this.invocationSource).append(" ");
        }
        if (this.status == 1) {
            sb.append("STOPPED ");
        }
        else if (this.status == 2) {
            sb.append("ABORTED ");
        }
        if (this.mode == 1) {
            sb.append("MODE_ASYNC ");
        }
        else {
            sb.append("MODE_SYNC ");
        }
        sb.append("@ ").append(this.pos).append('\n');
        for (int size = this.commands.size(), i = 0; i < size; ++i) {
            if (i == this.pos) {
                sb.append('*');
            }
            sb.append('\t').append(i).append(": ").append(((Command)this.commands.get(i)).getName()).append('\n');
        }
        return sb.toString();
    }
    
    private void showDebugPopup(final String s, final String s2) {
        if (!this.isDebugPopupActivated()) {
            return;
        }
        final ListModelApp navDebugPopupList = Navigation.getModelBank().navDebugPopupList;
        navDebugPopupList.clear();
        navDebugPopupList.addRow(new TextListCell(s));
        navDebugPopupList.addRow(new TextListCell(s2));
        if (this.invocationSource != null) {
            navDebugPopupList.addRow(new TextListCell(this.invocationSource));
        }
        int n = 1;
        final Iterator iterator = this.commands.iterator();
        while (iterator.hasNext()) {
            String name = ((Command)iterator.next()).getName();
            name = name.substring(name.lastIndexOf(".") + 1);
            navDebugPopupList.addRow(new TextListCell(n++ + "/" + this.commands.size() + ": " + name));
        }
        Navigation.getInstance().showPopup(40003);
    }
    
    private boolean isDebugPopupActivated() {
        if (this.debugPopupActivated == -1) {
            if (Boolean.getBoolean("ActivateNaviDebugPopup")) {
                this.debugPopupActivated = 1;
            }
            else {
                this.debugPopupActivated = 0;
            }
        }
        return this.debugPopupActivated == 1;
    }
    
    static {
        CommandList.logChannel = Framework.getLogChannel("App.Navi.Commandlist");
    }
}
