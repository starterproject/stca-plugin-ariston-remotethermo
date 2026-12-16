#
# stca-plugin-ariston-remotethermo - test/Makefile.am
#
# Copyright (C) 2026 Christian Brunello <brncrs@gmail.com>

AM_CPPFLAGS = -I$(top_srcdir) $(PLUGIN_CFLAGS)
AM_LDFLAGS = $(PLUGIN_LIBS)

TESTS = test-store test-util test-http
check_PROGRAMS = $(TESTS)

test_store_SOURCES = test-store.c
test_store_LDADD = $(top_builddir)/libarcore.la $(AM_LDFLAGS)

test_util_SOURCES = test-util.c
test_util_LDADD = $(top_builddir)/libarcore.la $(AM_LDFLAGS)

test_http_SOURCES = test-http.c
test_http_CPPFLAGS = $(AM_CPPFLAGS) -I$(top_builddir)
if HAVE_LIBSOUP_3
test_http_CPPFLAGS += -DHAVE_LIBSOUP_3
endif
test_http_LDADD = $(top_builddir)/libarcore.la $(AM_LDFLAGS)
