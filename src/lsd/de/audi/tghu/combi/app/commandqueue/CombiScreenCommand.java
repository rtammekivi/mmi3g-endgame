/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.combi.app.commandqueue;

import de.audi.tghu.combi.app.CombiStatusFrame;

public interface CombiScreenCommand {
    public static final int COMMAND_STEP_NOTHING = 1;
    public static final int COMMAND_STEP_UPDATING_FIRST_FRAME = 2;
    public static final int COMMAND_STEP_UPDATING_SECOND_FRAME = 3;
    public static final int COMMAND_STEP_FINISHED = 4;

    public int getFrameID();

    public void execute();

    public void reset();

    public void abort();

    public void dsiResponse(int var1);

    public void updateFirstFrame(boolean var1);

    public void updateSecondFrame(boolean var1);

    public void setCommandStep(int var1);

    public CombiStatusFrame getStatusFrameData();

    public void deinitialize();

    public int getStyle();

    public boolean isHidden();

    public void setHidden(boolean var1);

    public int getID();

    public void setID(int var1);

    public void rollback();
}

