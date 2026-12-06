#
# stca-plugin-ariston-remotethermo - Makefile.am
#
# Copyright (C) 2026 Christian Brunello <brncrs@gmail.com>

ACLOCAL_AMFLAGS = -I m4

SUBDIRS = . test doc

plugindir = $(libdir)/starter/configurable-adapter/plugins
plugin_LTLIBRARIES = ariston-remotethermo.la
noinst_LTLIBRARIES = libarcore.la

libarcore_la_SOURCES = store.c util.c http.c
libarcore_la_CPPFLAGS = $(AM_CPPFLAGS) $(PLUGIN_CFLAGS) -I$(srcdir)
libarcore_la_LIBADD = $(PLUGIN_LIBS)

ariston_remotethermo_la_SOURCES = \
	plugin.c \
	api.c

noinst_HEADERS = \
	ariston.h \
	api.h \
	http.h \
	store.h

ariston_remotethermo_la_CPPFLAGS = \
	$(AM_CPPFLAGS) $(PLUGIN_CFLAGS) \
	-I$(srcdir)

if HAVE_LIBSOUP_3
ariston_remotethermo_la_CPPFLAGS += -DHAVE_LIBSOUP_3
libarcore_la_CPPFLAGS += -DHAVE_LIBSOUP_3
endif

ariston_remotethermo_la_LIBADD = libarcore.la $(PLUGIN_LIBS)
ariston_remotethermo_la_LDFLAGS = -module -avoid-version -no-undefined

exampledir = $(datadir)/starter/configurable-adapter/examples/ariston-remotethermo
dist_example_DATA = examples/ariston-remotethermo.stca.xml

EXTRA_DIST = README NEWS TODO ChangeLog COPYING COPYING.LESSER AUTHORS

.PHONY: doc
doc:
	$(MAKE) $(AM_MAKEFLAGS) -C doc pdf
