/* This file is part of the KDE project
   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#ifndef KIS_WORKSPACE_STATE_H
#define KIS_WORKSPACE_STATE_H

#include "KisWorkspaceMode.h"

#include <QMargins>
#include <QSize>

class KisConfig;
class KisMainWindow;

/**
 * Tracks the user's workspace preference, the last window geometry and the
 * resolved workspace mode.
 *
 * Auto resolution uses device-independent pixels. The 430 dp threshold is a
 * starting value for the target phone and must be validated on hardware.
 */
class KisWorkspaceState
{
public:
    KisWorkspaceState();

    KisWorkspaceMode userMode() const;
    void setUserMode(KisWorkspaceMode mode);

    KisWorkspaceMode resolvedMode() const;
    void setResolvedMode(KisWorkspaceMode mode);

    void update(const QSize &availableSize, qreal devicePixelRatio, const QMargins &insets);

    QSize lastAvailableSize() const;
    QMargins lastInsets() const;

    void load(KisConfig &config);
    void save(KisConfig &config) const;

    static KisWorkspaceMode resolveAuto(const QSize &availableSize,
                                       qreal devicePixelRatio,
                                       const QMargins &insets);

void saveWorkspaceSnapshot(KisMainWindow *window);
void restoreWorkspaceSnapshot(KisMainWindow *window);

private:
    KisWorkspaceMode m_userMode;
    KisWorkspaceMode m_resolvedMode;
    QSize m_lastAvailableSize;
    QMargins m_lastInsets;
};

#endif // KIS_WORKSPACE_STATE_H