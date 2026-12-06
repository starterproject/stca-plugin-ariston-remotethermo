/*
 * stca-plugin-ariston-remotethermo - test-util.c
 *
 * Unit tests for duration parsing helpers.
 *
 * Copyright (C) 2026 Christian Brunello <brncrs@gmail.com>
 *
 * This library is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as
 * published by the Free Software Foundation, either version 3 of the
 * License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful, but
 * WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library.  If not, see
 * <https://www.gnu.org/licenses/>.
*/

#include <glib.h>
#include <gio/gio.h>

#include "ariston.h"

static void
test_parse_duration (void)
{
  guint64 ms = 0;
  GError *error = NULL;

  g_assert_true (ar_parse_duration_ms ("120", &ms, FALSE, &error));
  g_assert_cmpuint (ms, ==, 120);

  g_assert_true (ar_parse_duration_ms ("2s", &ms, FALSE, &error));
  g_assert_cmpuint (ms, ==, 2000);

  g_assert_true (ar_parse_duration_ms ("1m", &ms, FALSE, &error));
  g_assert_cmpuint (ms, ==, 60000);

  g_assert_true (ar_parse_duration_ms ("1h", &ms, FALSE, &error));
  g_assert_cmpuint (ms, ==, 3600000);

  g_assert_false (ar_parse_duration_ms ("0", &ms, FALSE, &error));
  g_assert_error (error, G_IO_ERROR, G_IO_ERROR_INVALID_DATA);
  g_clear_error (&error);

  g_assert_true (ar_parse_duration_ms ("0", &ms, TRUE, &error));
  g_assert_cmpuint (ms, ==, 0);

  g_assert_false (ar_parse_duration_ms ("10x", &ms, FALSE, &error));
  g_assert_error (error, G_IO_ERROR, G_IO_ERROR_INVALID_DATA);
  g_clear_error (&error);
}

static void
test_options_defaults (void)
{
  ArOptions opt;

  ar_options_init_defaults (&opt);
  g_assert_cmpuint (opt.poll_interval_ms, ==, AR_DEFAULT_POLL_INTERVAL_MS);
  g_assert_cmpuint (opt.live_ttl_ms, ==, opt.poll_interval_ms);
  ar_options_clear (&opt);
}

int
main (int argc, char **argv)
{
  g_test_init (&argc, &argv, NULL);
  g_test_add_func ("/ariston/util/parse-duration", test_parse_duration);
  g_test_add_func ("/ariston/util/options-defaults", test_options_defaults);
  return g_test_run ();
}
