/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.development.jobs;

import de.audi.tghu.development.jobs.JobClassLoader;
import de.audi.tghu.development.jobs.JobConfigurationException;
import de.audi.tghu.development.jobs.JobRunner;
import java.lang.reflect.Constructor;
import java.lang.reflect.InvocationTargetException;

public class JobDefinition {
    private String name;
    private Class clazz;
    private ClassLoader classLoader;
    private String className;

    public ClassLoader getClassLoader() {
        return this.classLoader;
    }

    public void setClassLoader(ClassLoader classLoader) {
        this.classLoader = classLoader;
    }

    public String getClassName() {
        return this.className;
    }

    public void setClassName(String string) {
        this.className = string;
    }

    public void setClass(Class clazz) {
        this.clazz = clazz;
        if (clazz == null) {
            return;
        }
        if (this.classLoader == null) {
            this.classLoader = clazz.getClassLoader();
        }
        if (this.className == null) {
            this.className = clazz.getName();
        }
    }

    public String getName() {
        return this.name;
    }

    public void setName(String string) {
        this.name = string;
    }

    public Class getJobClass(JobRunner jobRunner) {
        if (this.clazz != null) {
            return this.clazz;
        }
        try {
            if (this.classLoader == null) {
                this.clazz = Class.forName(this.className);
            } else {
                this.clazz = this.classLoader.loadClass(this.className);
            }
        }
        catch (NoClassDefFoundError noClassDefFoundError) {
            jobRunner.log("Could not load a dependent class (" + noClassDefFoundError.getMessage() + ") for type " + this.name, 4);
        }
        catch (ClassNotFoundException classNotFoundException) {
            jobRunner.log("Could not load class (" + this.className + ") for type " + this.name, 4);
        }
        return this.clazz;
    }

    public Object create(JobRunner jobRunner) {
        return this.create0(jobRunner);
    }

    private Object create0(JobRunner jobRunner) {
        Class clazz = this.getJobClass(jobRunner);
        if (clazz == null) {
            return null;
        }
        Object object = this.createAndSet(jobRunner, clazz);
        return object;
    }

    private Object createAndSet(JobRunner jobRunner, Class clazz) throws JobConfigurationException {
        try {
            Constructor constructor = null;
            boolean bl = false;
            try {
                constructor = clazz.getConstructor(new Class[0]);
                bl = true;
            }
            catch (NoSuchMethodException noSuchMethodException) {
                constructor = clazz.getConstructor(new Class[]{de.audi.tghu.development.jobs.JobRunner.class});
                bl = false;
            }
            Object object = null;
            if (bl) {
                object = constructor.newInstance(new Object[0]);
            } else {
                object = constructor.newInstance(new Object[]{jobRunner});
            }
            jobRunner.setRunnerReference(object);
            return object;
        }
        catch (InvocationTargetException invocationTargetException) {
            Throwable throwable = invocationTargetException.getTargetException();
            throw new JobConfigurationException("Could not create type " + this.name + " due to " + throwable, throwable);
        }
        catch (NoClassDefFoundError noClassDefFoundError) {
            String string = "Type " + this.name + ": A class needed by class " + clazz + " cannot be found: " + noClassDefFoundError.getMessage();
            throw new JobConfigurationException(string, noClassDefFoundError);
        }
        catch (Throwable throwable) {
            throw new JobConfigurationException("Could not create type " + this.name + " due to " + throwable, throwable);
        }
    }

    public boolean sameDefinition(final JobDefinition jobDefinition, final JobRunner jobRunner) {
        if (jobDefinition == null) {
            return false;
        }
        if (jobDefinition.getClass() != this.getClass()) {
            return false;
        }
        if (!jobDefinition.getJobClass(jobRunner).equals(this.getJobClass(jobRunner))) {
            return false;
        }
        return true;
    }

    public boolean similarDefinition(final JobDefinition jobDefinition, final JobRunner jobRunner) {
        if (jobDefinition == null) {
            return false;
        }
        if (this.getClass() != jobDefinition.getClass()) {
            return false;
        }
        if (!this.getClassName().equals(jobDefinition.getClassName())) {
            return false;
        }
        final ClassLoader classLoader = jobDefinition.getClassLoader();
        final ClassLoader classLoader2 = this.getClassLoader();
        if (classLoader == classLoader2) {
            return true;
        }
        return classLoader2 != null && classLoader != null && classLoader instanceof JobClassLoader && classLoader2 instanceof JobClassLoader && ((JobClassLoader)classLoader).getClasspath().equals(((JobClassLoader)classLoader2).getClasspath());
    }

}

