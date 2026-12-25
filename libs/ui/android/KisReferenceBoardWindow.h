/* This file is part of the KDE project
   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#ifndef KIS_REFERENCE_BOARD_WINDOW_H
#define KIS_REFERENCE_BOARD_WINDOW_H

#include <QWidget>

#include <QVector>

class KisViewManager;
class KisReferenceImage;
class KoColor;
class QCheckBox;
class QEvent;
class QHideEvent;
class QHBoxLayout;
class QMouseEvent;
class QObject;
class QPushButton;
class QShowEvent;
class QLabel;
class QSlider;
class QComboBox;
class QTimer;
class QFrame;

class KisReferenceBoardWindow : public QWidget
{
    Q_OBJECT

public:
    explicit KisReferenceBoardWindow(KisViewManager *viewManager, QWidget *parent = nullptr);

    void showBoard();
    void hideBoard();

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    bool event(QEvent *event) override;
    void showEvent(QShowEvent *event) override;
    void hideEvent(QHideEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private slots:
    void addReference();
    void removeReference();
    void previousReference();
    void nextReference();
    void updateImage();
    void setOpacity(int value);
    void setSaturation(int value);
    void toggleCollapse();
    void longPressTimeout();
    void handleTouchMove(QMouseEvent *event);
    void handleTouchRelease();

private:
    void saveState();
    void restoreState();
    void clampToParent();
    void rebuildThumbnails();
    void sampleAt(const QPoint &pos);
    void showLoupe(const QPoint &pos, const KoColor &color);
    void hideLoupe();

    KisViewManager *m_viewManager;
    QVector<KisReferenceImage *> m_references;
    int m_currentIndex;
    bool m_collapsed;
    int m_mode; // 0 reference, 1 canvas overview

    QFrame *m_titleBar;
    QLabel *m_imageLabel;
    QWidget *m_thumbnailStrip;
    QHBoxLayout *m_thumbnailLayout;
    QSlider *m_opacitySlider;
    QSlider *m_saturationSlider;
    QComboBox *m_modeCombo;
    QCheckBox *m_lockCheckBox;
    QPushButton *m_placeOnCanvasButton;
    QLabel *m_loupe;

    QPoint m_dragOffset;
    bool m_dragging;
    bool m_resizing;
    QPoint m_resizeStart;
    QSize m_resizeStartSize;
    QTimer *m_longPressTimer;
    QPoint m_longPressPos;
    bool m_longPressActive;
};

#endif // KIS_REFERENCE_BOARD_WINDOW_H