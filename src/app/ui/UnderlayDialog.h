// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include "model/Harness.h"

#include <QDialog>
#include <QRectF>

#include <optional>

class QDoubleSpinBox;
class QLabel;
class QSpinBox;

namespace tbh::app {

// Picks the picture drawn faded under the layout (e.g. a top view of the vehicle body) and
// where it sits: top left, width (the height follows the picture) and opacity, in layout
// canvas units. A new picture starts fitted to `layoutBounds`, the layout as drawn.
class UnderlayDialog : public QDialog
{
    Q_OBJECT

public:
    UnderlayDialog(const std::optional<LayoutUnderlay> &current, const QRectF &layoutBounds,
                   QWidget *parent = nullptr);

    // The underlay to set; empty = none (Remove pressed, or no picture chosen).
    std::optional<LayoutUnderlay> underlay() const;
    // Loads a picture as Browse would (used by tests). False if it is not a PNG or JPEG.
    bool loadPicture(const QString &path);

private:
    void browse();
    void updateSummary();

    QRectF m_layoutBounds;
    QByteArray m_image;
    QSize m_imageSize;
    bool m_removed = false;
    QLabel *m_summary;
    QDoubleSpinBox *m_x;
    QDoubleSpinBox *m_y;
    QDoubleSpinBox *m_width;
    QSpinBox *m_opacity;
};

} // namespace tbh::app
