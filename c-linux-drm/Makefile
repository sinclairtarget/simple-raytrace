execname = simple-raytrace
builddir = build
dirs = $(builddir)/platform $(builddir)/platform/drm $(builddir)/surfaces
objects = $(builddir)/main.o $(builddir)/coord_shuffle.o $(builddir)/color.o \
		  $(builddir)/camera.o $(builddir)/vec3.o $(builddir)/scene.o \
		  $(builddir)/shading.o $(builddir)/ray.o \
		  $(builddir)/surfaces/sphere.o $(builddir)/surfaces/triangle.o \
		  $(builddir)/platform/platform.o \
		  $(builddir)/platform/drm/drm_utils.o \
		  $(builddir)/platform/drm/drm.o
CFLAGS = -Wall -Wextra -pedantic $(shell pkg-config --cflags libdrm)
LDLIBS = $(shell pkg-config --libs libdrm) -lm

vpath %.c src/
vpath %.h src/

.SECONDEXPANSION:

$(execname): $(objects) | $(builddir)
	gcc -o $(execname) $(objects) $(LDLIBS)

$(objects): $(builddir)/%.o : %.c | $(builddir) $$(@D)
	gcc -g -c $(CFLAGS) $< -o $@

$(builddir) $(dirs):
	mkdir -p $@

.PHONY: clean
clean:
	rm -rf $(builddir)

.PHONY: clobber
clobber: clean
	rm -f $(execname)
