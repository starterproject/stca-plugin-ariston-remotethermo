/*
 * stca-plugin-ariston-remotethermo - test-store.c
 *
 * Unit tests for in-memory ArStore.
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

#include "store.h"

typedef struct
{
  guint count;
  gdouble last_value;
} ForeachCtx;

static void
foreach_cb (const gchar * group, const gchar * key, gdouble value,
	    gint64 updated_at, gpointer user_data)
{
  ForeachCtx *ctx = user_data;

  (void) group;
  (void) key;
  (void) updated_at;
  ctx->count++;
  ctx->last_value = value;
}

static void
test_meta_snapshot_rate (void)
{
  ArStore *store;
  GError *error = NULL;
  gchar *meta = NULL;
  gint64 updated = 0;
  gint64 age = 0;
  ForeachCtx ctx = { 0, 0 };

  store = ar_store_new ();
  g_assert_nonnull (store);

  g_assert_true (ar_store_meta_set (store, "token", "abc", &error));
  g_assert_no_error (error);
  g_assert_true (ar_store_meta_get (store, "token", &meta, &updated, &error));
  g_assert_cmpstr (meta, ==, "abc");
  g_assert_cmpint (updated, >, 0);
  g_free (meta);

  g_assert_true (ar_store_snapshot_set
		 (store, "live", "OutsideTemp", 12.5, &error));
  g_assert_true (ar_store_snapshot_foreach
		 (store, foreach_cb, &ctx, &error));
  g_assert_cmpuint (ctx.count, ==, 1);
  g_assert_cmpfloat (ctx.last_value, ==, 12.5);

  g_assert_true (ar_store_group_touch (store, "live", &error));
  g_assert_true (ar_store_group_fresh (store, "live", 60000, &age));
  g_assert_cmpint (age, >=, 0);

  g_assert_true (ar_store_group_invalidate (store, "live", &error));
  g_assert_false (ar_store_group_fresh (store, "live", 60000, &age));

  g_assert_true (ar_store_snapshot_clear_group (store, "live", &error));
  ctx.count = 0;
  g_assert_true (ar_store_snapshot_foreach
		 (store, foreach_cb, &ctx, &error));
  g_assert_cmpuint (ctx.count, ==, 0);

  /* Unlimited rate. */
  g_assert_true (ar_store_rate_acquire (store, "live", 0, &error));
  g_assert_true (ar_store_rate_acquire (store, "live", 1, &error));
  g_assert_false (ar_store_rate_acquire (store, "live", 1, &error));
  g_assert_error (error, G_IO_ERROR, G_IO_ERROR_BUSY);
  g_clear_error (&error);

  ar_store_close (store);
}

int
main (int argc, char **argv)
{
  g_test_init (&argc, &argv, NULL);
  g_test_add_func ("/ariston/store/meta-snapshot-rate",
		   test_meta_snapshot_rate);
  return g_test_run ();
}
