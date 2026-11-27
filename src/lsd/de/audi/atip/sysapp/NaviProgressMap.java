// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.atip.sysapp;

public class NaviProgressMap implements ProgressMonitor.ProgressMap
{
    public static int TASK_NAV_APP_STARTED;
    public static int TASK_NAV_DSI_REGISTERED;
    public static int TASK_NAV_FULLY_OP;
    public static int TASK_NAV_ATTR_READY;
    public static int TASK_NAV_ROUTEHANDLING_DONE;
    public static int TASK_MAP_READY;
    public static int TASK_MAP_ATTR_READY;
    public static int TASK_NAV_INIT_DONE;
    private static String[] taskNames;
    private static boolean[] taskStatus;
    
    public int getTaskCount() {
        return NaviProgressMap.taskNames.length;
    }
    
    public int taskCompleted(final int n) {
        if (0 <= n && n < NaviProgressMap.taskNames.length) {
            NaviProgressMap.taskStatus[n] = true;
        }
        int n2 = 0;
        for (int i = 0; i < NaviProgressMap.taskStatus.length; ++i) {
            if (NaviProgressMap.taskStatus[i]) {
                ++n2;
            }
        }
        return n2;
    }
    
    public String taskIDToString(final int n) {
        if (0 <= n && n < NaviProgressMap.taskNames.length) {
            return NaviProgressMap.taskNames[n];
        }
        return "UNKNOWN_TASK";
    }
    
    static {
        NaviProgressMap.TASK_NAV_APP_STARTED = 0;
        NaviProgressMap.TASK_NAV_DSI_REGISTERED = 1;
        NaviProgressMap.TASK_NAV_FULLY_OP = 2;
        NaviProgressMap.TASK_NAV_ATTR_READY = 3;
        NaviProgressMap.TASK_NAV_ROUTEHANDLING_DONE = 4;
        NaviProgressMap.TASK_MAP_READY = 5;
        NaviProgressMap.TASK_MAP_ATTR_READY = 6;
        NaviProgressMap.TASK_NAV_INIT_DONE = 7;
        NaviProgressMap.taskNames = new String[] { "TASK_NAV_APP_STARTED", "TASK_NAV_DSI_REGISTERED", "TASK_NAV_FULLY_OP", "TASK_NAV_ATTR_READY", "TASK_NAV_ROUTEHANDLING_DONE", "TASK_MAP_READY", "TASK_MAP_ATTR_READY", "TASK_NAV_INIT_DONE" };
        NaviProgressMap.taskStatus = new boolean[NaviProgressMap.taskNames.length];
    }
}
