COMPONENTS += dsitracer
dsitracer.out := DSITracer.jar
dsitracer.deps := src/dsitracer-stubs patches/dsitracer
dsitracer.orig := efs-system_41/lsd/DSITracer.jar

$O/dsitracer/DSITracer.jar: $O/lsd/lsd.jxe
dsitracer.fw := hnav
