/* This file is part of the KDE project
   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#ifndef KIS_REFERENCE_BOARD_WINDOW_H
#define KIS_REFERENCE_BOARD_WINDOW_H

#include <QWidget>

#include <QVector>

class KisViewManager;
class KisReferenceImage;
class QLabel;
class QSlider;

class KisReferenceBoardWindow : public QWidget
{
    Q_OBJECT

public:
    explicit KisReferenceBoardWindow(KisViewManager *viewManager, QWidget *parent = nullptr);

    void showBoard();
    void hideBoard();

private slots:
    void addReference();
    void removeReference();
    void previousReference();
    void nextReference();
    void updateImage();
    void setOpacity(int value);
    void setSaturation(int value);

private:
    KisViewManager *m_viewManager;
    QVector<KisReferenceImage *> m_references;
    int m_currentIndex;
    bool m_collapsed;
    QLabel *m_imageLabel;
    QSlider *m_opacitySlider;
    QSlider *m_saturationSlider;
};

#endif // KIS_REFERENCE_BOARD_WINDOW_H