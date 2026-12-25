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

#include <QHash>
#include <QHBoxLayout>
#include <QSizePolicy>
#include <QTabWidget>
#include <QToolButton>
#include <QVBoxLayout>
#include <QWidget>

static int s_lastBrushTab = 0;
static int s_lastBrushCategory = -1;

KisBrushPresetBrowser::KisBrushPresetBrowser(KisViewManager *viewManager, QWidget *parent)
    : QWidget(parent)
    , m_viewManager(viewManager)
    , m_tabs(new QTabWidget(this))
    , m_canvas(nullptr)
{
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(m_tabs);

    const QStringList tabNames = {tr("Installed"), tr("My Presets"), tr("Imported")};

    // Collect real tags for the category chips.
    KisTagModel tagModel(ResourceType::PaintOpPresets);
    struct Chip { QString label; QString tagName; };
    const QList<Chip> chips = {
        {tr("Flat Color & Linework"), QStringLiteral("IllustrationS - Flat Color & Linework")},
        {tr("Soft Shading"), QStringLiteral("IllustrationS - Soft Shading")},
        {tr("Highlights & Details"), QStringLiteral("IllustrationS - Highlights & Details")},
        {tr("Hatching & Screentones"), QStringLiteral("IllustrationS - Hatching & Screentones")},
        {tr("Texture & Accents"), QStringLiteral("IllustrationS - Texture & Accents")},
    };

    // Map chip labels to real tags.
    QHash<QString, KisTagSP> tagByName;
    for (int i = 0; i < tagModel.rowCount(); ++i) {
        KisTagSP tag = tagModel.tagForIndex(tagModel.index(i, 0));
        if (tag) {
            tagByName.insert(tag->name(), tag);
        }
    }

    for (const QString &tabName : tabNames) {
        QWidget *page = new QWidget(m_tabs);
        QVBoxLayout *pageLayout = new QVBoxLayout(page);
        pageLayout->setContentsMargins(4, 4, 4, 4);

        QHBoxLayout *chipLayout = new QHBoxLayout();
        chipLayout->setSpacing(4);
        QList<QToolButton *> pageChips;
        for (const Chip &chip : chips) {
            if (!tagByName.contains(chip.tagName)) {
                continue;
            }
            QToolButton *btn = new QToolButton(page);
            btn->setText(chip.label);
            btn->setCheckable(true);
            chipLayout->addWidget(btn);
            pageChips.append(btn);
        }
        chipLayout->addStretch();
        pageLayout->addLayout(chipLayout);

        KisPaintOpPresetsChooserPopup *chooser = new KisPaintOpPresetsChooserPopup(page);
        chooser->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
        chooser->setResponsiveness(true);
        pageLayout->addWidget(chooser, 1);
        m_choosers.append(chooser);

        // wire chips to tag filter
        for (int i = 0; i < pageChips.size(); ++i) {
            QToolButton *btn = pageChips[i];
            // find corresponding tag
            KisTagSP tag;
            for (const Chip &chip : chips) {
                if (chip.label == btn->text()) {
                    tag = tagByName.value(chip.tagName);
                    break;
                }
            }
            connect(btn, &QToolButton::toggled, this, [this, chooser, tag](bool checked) {
                if (checked) {
                    chooser->itemChooser()->tagFilterModel()->setTagFilter(tag);
                } else {
                    chooser->itemChooser()->tagFilterModel()->setTagFilter(KisTagSP());
                }
            });
        }

        m_tabs->addTab(page, tabName);
    }

    if (m_viewManager && m_viewManager->paintOpBox()) {
        for (KisPaintOpPresetsChooserPopup *chooser : m_choosers) {
            connect(chooser, SIGNAL(resourceSelected(KoResourceSP)),
                    m_viewManager->paintOpBox(), SLOT(resourceSelected(KoResourceSP)));
            connect(chooser, SIGNAL(resourceClicked(KoResourceSP)),
                    m_viewManager->paintOpBox(), SLOT(resourceSelected(KoResourceSP)));
        }
    }

    m_tabs->setCurrentIndex(qBound(0, s_lastBrushTab, m_tabs->count() - 1));
    connect(m_tabs, &QTabWidget::currentChanged, this, [](int index) {
        s_lastBrushTab = index;
    });
}

void KisBrushPresetBrowser::setCanvas(KoCanvasBase *canvas)
{
    if (m_canvas == canvas) {
        return;
    }

    if (m_canvas && m_canvas->viewManager() && m_canvas->viewManager()->paintOpBox()) {
        for (KisPaintOpPresetsChooserPopup *chooser : m_choosers) {
            chooser->disconnect(m_canvas->viewManager()->paintOpBox());
        }
    }

    m_canvas = dynamic_cast<KoCanvasBase *>(canvas);

    if (!m_canvas || !m_canvas->viewManager() || !m_canvas->resourceManager()) {
        return;
    }

    for (KisPaintOpPresetsChooserPopup *chooser : m_choosers) {
        connect(chooser, SIGNAL(resourceSelected(KoResourceSP)),
                m_canvas->viewManager()->paintOpBox(), SLOT(resourceSelected(KoResourceSP)));
        connect(chooser, SIGNAL(resourceClicked(KoResourceSP)),
                m_canvas->viewManager()->paintOpBox(), SLOT(resourceSelected(KoResourceSP)));
    }

    if (m_canvas->resourceManager()) {
        KisPaintOpPresetSP preset = m_canvas->resourceManager()->resource(KoCanvasResource::CurrentPaintOpPreset).value<KisPaintOpPresetSP>();
        if (preset) {
            for (KisPaintOpPresetsChooserPopup *chooser : m_choosers) {
                chooser->canvasResourceChanged(preset);
            }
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