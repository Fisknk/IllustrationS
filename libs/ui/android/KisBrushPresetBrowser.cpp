/* This file is part of the KDE project
   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include "KisBrushPresetBrowser.h"

#include "KisViewManager.h"

#include <KoCanvasBase.h>
#include <KoCanvasResource.h>

#include "kis_paintop_box.h"
#include "kis_paintop_presets_chooser_popup.h"

#include <KisTagModel.h>
#include <KisTag.h>
#include <KisTagFilterResourceProxyModel.h>
#include <KisResourceItemChooser.h>

#include <QHBoxLayout>
#include <QToolButton>
#include <QVBoxLayout>
#include <QWidget>

KisBrushPresetBrowser::KisBrushPresetBrowser(KisViewManager *viewManager, QWidget *parent)
    : QWidget(parent)
    , m_viewManager(viewManager)
    , m_tabs(nullptr)
    , m_chooser(new KisPaintOpPresetsChooserPopup(this))
    , m_canvas(nullptr)
{
    m_chooser->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
    m_chooser->setResponsiveness(true);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(4, 4, 4, 4);

    // Category chips mapped to real tags.
    KisTagModel tagModel(ResourceType::PaintOpPresets);
    QHash<QString, KisTagSP> tagByName;
    for (int i = 0; i < tagModel.rowCount(); ++i) {
        KisTagSP tag = tagModel.tagForIndex(tagModel.index(i, 0));
        if (tag) {
            tagByName.insert(tag->name(), tag);
        }
    }

    struct Chip { QString label; QString tagName; };
    const QList<Chip> chips = {
        {tr("Flat Color & Linework"), QStringLiteral("IllustrationS - Flat Color & Linework")},
        {tr("Soft Shading"), QStringLiteral("IllustrationS - Soft Shading")},
        {tr("Highlights & Details"), QStringLiteral("IllustrationS - Highlights & Details")},
        {tr("Hatching & Screentones"), QStringLiteral("IllustrationS - Hatching & Screentones")},
        {tr("Texture & Accents"), QStringLiteral("IllustrationS - Texture & Accents")},
    };

    QHBoxLayout *chipLayout = new QHBoxLayout();
    chipLayout->setSpacing(4);
    for (const Chip &chip : chips) {
        if (!tagByName.contains(chip.tagName)) {
            continue;
        }
        KisTagSP tag = tagByName.value(chip.tagName);
        QToolButton *btn = new QToolButton(this);
        btn->setText(chip.label);
        btn->setCheckable(true);
        chipLayout->addWidget(btn);
        connect(btn, &QToolButton::toggled, this, [this, tag](bool checked) {
            if (checked) {
                m_chooser->itemChooser()->tagFilterModel()->setTagFilter(tag);
            } else {
                m_chooser->itemChooser()->tagFilterModel()->setTagFilter(KisTagSP());
            }
        });
    }
    chipLayout->addStretch();
    layout->addLayout(chipLayout);

    layout->addWidget(m_chooser, 1);

    m_choosers.append(m_chooser);

    if (m_viewManager && m_viewManager->paintOpBox()) {
        connect(m_chooser, SIGNAL(resourceSelected(KoResourceSP)),
                m_viewManager->paintOpBox(), SLOT(resourceSelected(KoResourceSP)));
        connect(m_chooser, SIGNAL(resourceClicked(KoResourceSP)),
                m_viewManager->paintOpBox(), SLOT(resourceSelected(KoResourceSP)));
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

void KisBrushPresetBrowser::showEvent(QShowEvent *event)
{
    QWidget::showEvent(event);
    if (m_viewManager) {
        setCanvas(m_viewManager->canvasBase());
    }
}