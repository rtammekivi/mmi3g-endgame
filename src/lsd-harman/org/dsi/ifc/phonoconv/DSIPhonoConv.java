/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.phonoconv;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.global.DSIGlobal;

public interface DSIPhonoConv
extends DSIGlobal {
    public static final int VERSION_MAJOR = 1;
    public static final int VERSION_MINOR = 0;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final short RT_KANJITOPINYIN = 1000;
    public static final short RP_KANJITOPINYINRESULT = 2000;

    public void kanjiToPinYin(String var1) throws DSINonFatalException, DSIFatalException;
}

