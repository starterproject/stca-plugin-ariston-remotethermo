/*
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

#ifndef ARISTON_API_H
#define ARISTON_API_H

#include "ariston.h"

G_BEGIN_DECLS
  gboolean ar_api_ensure_session (ArContext * ctx, GError ** error);
gboolean ar_api_ensure_features (ArContext * ctx, GError ** error);
gboolean ar_api_ensure_metering (ArContext * ctx, GError ** error);
gboolean ar_api_refresh_live (ArContext * ctx, GError ** error);

/* Set one named value (ST-side numbering for PlantMode). */
gboolean ar_api_set_value (ArContext * ctx, const gchar * name, gdouble value,
			   GError ** error);

/* TRUE for ChFlowSetpointTemp / HybridMode / PlantMode. */
gboolean ar_api_key_is_writable (const gchar * name);

/*
 * Refresh live (+ best-effort metering) subject to TTL/rate limits, then
 * fill @out with gchar* → STCAValue* (caller owns the table).
 */
gboolean ar_api_poll (ArContext * ctx, GHashTable * out, GError ** error);

G_END_DECLS
#endif /* ARISTON_API_H */
