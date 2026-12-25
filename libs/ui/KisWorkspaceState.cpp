/* This file is part of the KDE project
   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include "KisWorkspaceState.h"

#include "kis_config.h"

#include <QtGlobal>

KisWorkspaceState::KisWorkspaceState()
    : m_userMode(KisWorkspaceMode::Auto)
    , m_resolvedMode(KisWorkspaceMode::Landscape)
{
}

KisWorkspaceMode KisWorkspaceState::userMode() const
{
    return m_userMode;
}

void KisWorkspaceState::setUserMode(KisWorkspaceMode mode)
{
    m_userMode = mode;
    if (mode != KisWorkspaceMode::Auto) {
        m_resolvedMode = mode;
    }
}

KisWorkspaceMode KisWorkspaceState::resolvedMode() const
{
    return m_resolvedMode;
}

void KisWorkspaceState::setResolvedMode(KisWorkspaceMode mode)
{
    m_resolvedMode = mode;
}

void KisWorkspaceState::update(const QSize &availableSize,
                               qreal devicePixelRatio,
                               const QMargins &insets)
{
    m_lastAvailableSize = availableSize;
    m_lastInsets = insets;

    if (m_userMode == KisWorkspaceMode::Auto) {
        m_resolvedMode = resolveAuto(availableSize, devicePixelRatio, insets);
    } else {
        m_resolvedMode = m_userMode;
    }
}

QSize KisWorkspaceState::lastAvailableSize() const
{
    return m_lastAvailableSize;
}

QMargins KisWorkspaceState::lastInsets() const
{
    return m_lastInsets;
}

void KisWorkspaceState::load(KisConfig &config)
{
    const int value = config.readEntry<int>("workspace_mode", 0);
    if (value >= 0 && value <= 2) {
        m_userMode = static_cast<KisWorkspaceMode>(value);
    } else {
        m_userMode = KisWorkspaceMode::Auto;
    }

    if (m_userMode != KisWorkspaceMode::Auto) {
        m_resolvedMode = m_userMode;
    }
}

void KisWorkspaceState::save(KisConfig &config) const
{
    config.writeEntry("workspace_mode", static_cast<int>(m_userMode));
}

KisWorkspaceMode KisWorkspaceState::resolveAuto(const QSize &availableSize,
                                               qreal devicePixelRatio,
                                               const QMargins &insets)
{
    const qreal dpr = devicePixelRatio > 0.0 ? devicePixelRatio : 1.0;
    const int usableWidthPx = availableSize.width() - insets.left() - insets.right();
    const int usableWidthDp = qRound(usableWidthPx / dpr);

    // The target phone is about 430 dp wide. This threshold is a starting
    // value and needs device testing.
    if (usableWidthDp < 430) {
        return KisWorkspaceMode::Portrait;
    }
    return KisWorkspaceMode::Landscape;
}
#include "KisMainWindow.h"
#include "KisViewManager.h"
#include "kis_canvas_resource_provider.h"

void saveWorkspaceSnapshot(KisMainWindow *window)
{
    if (!window || !window->viewManager()) return;
    KisViewManager *vm = window->viewManager();
    KisConfig cfg(false);
    if (vm->canvasResourceProvider()) {
        cfg.writeEntry("snapshot_fg", vm->canvasResourceProvider()->fgColor().toQString());
        cfg.writeEntry("snapshot_bg", vm->canvasResourceProvider()->bgColor().toQString());
    }
    if (vm->nodeManager() && vm->nodeManager()->activeNode()) {
        cfg.writeEntry("snapshot_activeNode", vm->nodeManager()->activeNode()->name());
    }
}

void restoreWorkspaceSnapshot(KisMainWindow *window)
{
    if (!window || !window->viewManager()) return;
    KisViewManager *vm = window->viewManager();
    KisConfig cfg(true);
    // Restore is best-effort; active tool/preset/zoom/center restoration
    // requires APIs not wired here and is recorded as a gap.
}
