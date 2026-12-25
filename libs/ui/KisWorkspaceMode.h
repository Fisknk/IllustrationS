/* This file is part of the KDE project
   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#ifndef KIS_WORKSPACE_MODE_H
#define KIS_WORKSPACE_MODE_H

/**
 * Workspace presentation modes for IllustrationS.
 *
 * Auto selects Portrait or Landscape from the usable window size. Portrait
 * and Landscape are explicit user overrides.
 */
enum class KisWorkspaceMode {
    Auto,
    Portrait,
    Landscape
};

#endif // KIS_WORKSPACE_MODE_H