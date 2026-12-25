/* This file is part of the KDE project
   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include "KisBrushPresetBrowser.h"

#include "KisViewManager.h"

#include <KoCanvasBase.h>
#include <KoCanvasResource.h>
#include <KoCanvasResourceProvider.h>

#include <QSizePolicy>

#include "kis_paintop_box.h"
#include "kis_paintop_presets_chooser_popup.h"

#include <QVBoxLayout>

KisBrushPresetBrowser::KisBrushPresetBrowser(KisViewManager *viewManager, QWidget *parent)
    : QWidget(parent)
    , m_viewManager(viewManager)
    , m_chooser(new KisPaintOpPresetsChooserPopup(this))
    , m_canvas(nullptr)
{
    m_chooser->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
    m_chooser->setResponsiveness(true);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(m_chooser);

    if (m_viewManager && m_viewManager->paintOpBox()) {
        connect(m_chooser, SIGNAL(resourceSelected(KoResourceSP)),
                m_viewManager->paintOpBox(), SLOT(resourceSelected(KoResourceSP)));
        connect(m_chooser, SIGNAL(resourceClicked(KoResourceSP)),
                m_viewManager->paintOpBox(), SLOT(resourceSelected(KoResourceSP)));
    }
}

void KisBrushPresetBrowser::showEvent(QShowEvent *event)
{
    QWidget::showEvent(event);
    if (m_viewManager) {
        setCanvas(m_viewManager->canvasBase());
    }
}

void KisBrushPresetBrowser::setCanvas(KoCanvasBase *canvas)
{
    if (m_canvas == canvas) {
        return;
    }

    if (m_canvas && m_canvas->viewManager() && m_canvas->viewManager()->paintOpBox()) {
        m_chooser->disconnect(m_canvas->viewManager()->paintOpBox());
    }

    m_canvas = dynamic_cast<KoCanvasBase *>(canvas);

    if (!m_canvas || !m_canvas->viewManager() || !m_canvas->resourceManager()) {
        return;
    }

    connect(m_chooser, SIGNAL(resourceSelected(KoResourceSP)),
            m_canvas->viewManager()->paintOpBox(), SLOT(resourceSelected(KoResourceSP)));
    connect(m_chooser, SIGNAL(resourceClicked(KoResourceSP)),
            m_canvas->viewManager()->paintOpBox(), SLOT(resourceSelected(KoResourceSP)));

    if (m_canvas->resourceManager()) {
        KisPaintOpPresetSP preset = m_canvas->resourceManager()->resource(KoCanvasResource::CurrentPaintOpPreset).value<KisPaintOpPresetSP>();
        if (preset) {
            m_chooser->canvasResourceChanged(preset);
        }
    }
}