// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

// Graphics items of the schematic editor. Items hold a copy of the model data they draw;
// SchematicScene keeps them in sync. Items never modify the model.

#include "model/Harness.h"
#include "ui/Twist.h"

#include <QGraphicsItem>
#include <QPainterPath>
#include <QSet>

#include <optional>

namespace tbh::app {

enum ItemType {
    ConnectorItemType = QGraphicsItem::UserType + 1,
    SpliceItemType,
    FreeEndItemType,
    WireItemType,
    CableItemType,
};

// Anchor where a wire meets an item: scene point plus the direction the wire leaves in
// (+1 right, -1 left, 0 any).
struct Anchor
{
    QPointF point;
    int direction = 0;
};

// Base for items with a schematic placement (movable, snap to grid, notify the scene).
class PlacedItem : public QGraphicsItem
{
public:
    explicit PlacedItem(QString key);

    const QString &placementKey() const { return m_key; }

    // A caption naming the other sheets an item shared across sheets is on ("Shared with:
    // Dash, Engine"), above a connector or below a splice or free end. Empty removes it.
    void setSharedWith(const QString &text);
    QString sharedWith() const;

protected:
    QVariant itemChange(GraphicsItemChange change, const QVariant &value) override;

private:
    QString m_key;
    QGraphicsSimpleTextItem *m_sharedCaption = nullptr; // child item, owned by this item
};

// A connector box. Pin rows are painted directly (no child item per pin) and only the
// rows inside the exposed rect are drawn, so 999-pin connectors stay cheap.
class ConnectorItem : public PlacedItem
{
public:
    static constexpr qreal kWidth = 300;
    static constexpr qreal kHeaderHeight = 46;
    static constexpr qreal kRowHeight = 20;
    static constexpr qreal kLabelColumn = 64;
    // Length of the lead drawn on both sides of each pin row. Dragging it draws a wire;
    // wires attach at its outer tip.
    static constexpr qreal kStubLength = 14;

    enum class Part { None, Title, Collapse, Minus, Count, Plus, PinLabel, PinCircuit, PinStub };
    struct Hit
    {
        Part part = Part::None;
        int row = -1;
    };

    explicit ConnectorItem(const Connector &connector);

    int type() const override { return ConnectorItemType; }
    const Connector &connector() const { return m_connector; }
    QString id() const { return m_connector.id; }

    void setConnector(const Connector &connector);
    void setDisplay(bool collapsed, int maxVisibleRows);
    bool isCollapsed() const { return m_collapsed; }
    int maxVisibleRows() const { return m_maxVisibleRows; }

    int rowCount() const { return int(m_connector.pins.size()); }
    bool isScrollMode() const;
    int visibleRowCount() const;
    int firstVisibleRow() const { return m_firstRow; }
    // Scrolls by `rows` (scroll mode only). Returns true if the view changed.
    bool scrollRows(int rows);
    // Scrolls so the row is visible (scroll mode only).
    void ensureRowVisible(int row);
    int rowOfPin(const QString &pinId) const;

    // Item coordinates.
    QRectF bodyRect() const; // the box, without pin leads
    QRectF rowRect(int row) const; // null if hidden
    QRectF labelCellRect(int row) const;
    QRectF circuitCellRect(int row) const;
    QRectF titleRect() const;
    QRectF countRect() const;
    Hit hitTest(const QPointF &itemPos) const;

    // Where a wire on `row` attaches, on the side facing `towards` (scene coords).
    Anchor pinAnchor(int row, const QPointF &towards) const;

    void setHoverRow(int row);
    // Highlight mode: rows of these pin ids are emphasized, other rows faded.
    // `active` false clears it.
    void setRelatedPins(bool active, const QSet<QString> &pinIds);
    void setSearchText(const QString &text);
    std::vector<int> searchMatches() const;

    QRectF boundingRect() const override;
    QPainterPath shape() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

private:
    QRectF minusRect() const;
    QRectF plusRect() const;
    QRectF collapseRect() const;
    bool rowMatches(int row) const;

    Connector m_connector;
    bool m_collapsed = false;
    int m_maxVisibleRows = 0;
    int m_firstRow = 0;
    int m_hoverRow = -1;
    bool m_relatedActive = false;
    QSet<QString> m_relatedPins;
    QString m_search;
};

class SpliceItem : public PlacedItem
{
public:
    static constexpr qreal kRadius = 6;
    static constexpr qreal kStubLength = 14; // drag handle on each side, see isStubAt()

    explicit SpliceItem(const Splice &splice);

    int type() const override { return SpliceItemType; }
    QString id() const { return m_splice.id; }
    void setSplice(const Splice &splice);
    void setHighlighted(bool on);
    // The dot (Auto), or the tip of the left or right lead.
    Anchor anchor(WireLead lead = WireLead::Auto) const;
    // True if `itemPos` is on one of the short leads left and right of the dot, which
    // start a wire when dragged (the dot itself moves the splice).
    bool isStubAt(const QPointF &itemPos) const;
    // The lead at `itemPos`, Auto if none.
    WireLead leadAt(const QPointF &itemPos) const;

    QRectF boundingRect() const override;
    QPainterPath shape() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

private:
    static QRectF stubRect(bool right);

    Splice m_splice;
    bool m_highlighted = false;
};

// A free end (flying lead, eyelet, ring terminal, bare end): a small symbol of its kind
// with a lead on each side. Wires attach at the tip of the lead facing them; dragging a
// lead draws a wire, dragging the symbol moves it.
class FreeEndItem : public PlacedItem
{
public:
    static constexpr qreal kHalfWidth = 12;  // symbol
    static constexpr qreal kStubLength = 14; // lead on each side, see isStubAt()

    explicit FreeEndItem(const FreeEnd &end);

    int type() const override { return FreeEndItemType; }
    QString id() const { return m_end.id; }
    const FreeEnd &freeEnd() const { return m_end; }
    void setFreeEnd(const FreeEnd &end);
    void setHighlighted(bool on);
    // Tip of `lead`, or for Auto of the lead on the side facing `towards` (scene coords).
    Anchor anchor(const QPointF &towards, WireLead lead = WireLead::Auto) const;
    bool isStubAt(const QPointF &itemPos) const;
    // The lead at `itemPos`, Auto if none.
    WireLead leadAt(const QPointF &itemPos) const;

    QRectF boundingRect() const override;
    QPainterPath shape() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

private:
    static QRectF stubRect(bool right);

    FreeEnd m_end;
    bool m_highlighted = false;
};

// A wire drawn as an orthogonal route between two anchors: out of each end, then along one
// vertical run. The run sits halfway between the ends unless the user dragged it
// (the wire's schematic placement). Striped wires get a dashed stripe-color pen over the
// base-color pen.
class WireItem : public QGraphicsItem
{
public:
    static constexpr qreal kPenWidth = 3;
    static constexpr qreal kCornerRadius = 12; // wire bends are rounded, not sharp

    explicit WireItem(const Wire &wire);

    int type() const override { return WireItemType; }
    const Wire &wire() const { return m_wire; }
    QString id() const { return m_wire.id; }
    void setWire(const Wire &wire);
    // `runX`: scene x of the vertical run; empty = halfway between the ends.
    void setRoute(const Anchor &a, const Anchor &b, std::optional<qreal> runX = {});
    // Moves the vertical run, keeping the anchors (live preview while dragging).
    void setRunX(qreal x);
    // Scene x of the vertical run as drawn.
    qreal runX() const;
    // Horizontal distance from `scenePos` to the vertical run, if `scenePos` is level with it
    // (none for a straight or off-sheet wire). Picks which of several wires under the
    // mouse a drag moves.
    std::optional<qreal> runDistance(const QPointF &scenePos) const;
    // Selected wires are drawn above the others.
    static constexpr qreal kSelectedZ = 0.5;
    // Radius of the grab handles drawn on a selected wire's ends (scene units).
    static constexpr qreal kEndHandleRadius = 4.5;

    // Off-sheet: the wire goes on on another sheet. It is drawn as a short lead out of each
    // end shown here, ending in the off-sheet mark (a grey dot ringed in blue under a blue
    // arc) and a label reading `tag` (e.g. "J3 : 2 (Dash)"); setRoute() turns it back to
    // normal. One end: the other end is on another sheet. Two ends: both end items are
    // shared onto this sheet, the wire itself is drawn on another one.
    struct OffSheetEnd
    {
        Anchor anchor;
        QString tag;
    };
    void setOffSheet(const Anchor &a, const QString &tag) { setOffSheet(std::vector<OffSheetEnd>{{a, tag}}); }
    void setOffSheet(const std::vector<OffSheetEnd> &ends);
    bool isOffSheet() const { return !m_tags.empty(); }
    // Scene rect of the first off-sheet mark and label (null when not off-sheet).
    QRectF tagRect() const { return m_tags.empty() ? QRectF() : m_tags.front().rect; }
    // True if `scenePos` is on one of the off-sheet marks or labels.
    bool tagContains(const QPointF &scenePos) const;
    // Off-sheet mark geometry (scene units).
    static constexpr qreal kOffSheetLead = 48;  // lead from the anchor to the mark
    static constexpr qreal kMarkRadius = 5;     // the grey dot
    static constexpr qreal kMarkArcRadius = 9;  // the blue arc above it
    // Where the wire meets its end items as drawn (end B is empty when off-sheet).
    const Anchor &anchorA() const { return m_a; }
    const Anchor &anchorB() const { return m_b; }
    // A cable's shield: drawn dotted.
    void setShield(bool shield);
    bool isShield() const { return m_shield; }
    // Draws (and hit-tests) only `length` of the wire straight out of each end; 0 = all of
    // it. A cable draws the rest of its conductors as a bundle.
    void setLeadsOnly(qreal length);
    qreal leadsOnly() const { return m_leadsOnly; }

    // Orthogonal route between anchors with rounded bends; also used for the rubber-band
    // wire while drawing.
    static QPainterPath routePath(const Anchor &a, const Anchor &b, std::optional<qreal> runX = {});
    // Polyline through `points` with each bend rounded off by up to `radius` (less where a
    // leg is shorter than twice the radius).
    static QPainterPath roundedPath(const std::vector<QPointF> &points, qreal radius);

    QRectF boundingRect() const override;
    QPainterPath shape() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

protected:
    QVariant itemChange(GraphicsItemChange change, const QVariant &value) override;

private:
    Wire m_wire;
    Anchor m_a;
    Anchor m_b;
    std::optional<qreal> m_runX;
    QPainterPath m_path;
    QPainterPath m_shape;
    struct Tag
    {
        QString text;
        QPointF mark;  // centre of the dot
        int direction; // the lead runs this way out of its anchor (+1 right, -1 left)
        QRectF rect;   // mark and label
    };
    std::vector<Tag> m_tags;
    bool m_shield = false;
    qreal m_leadsOnly = 0;
    QPainterPath leadsClip() const;
    void updateShape();
};

// A twisted and/or shielded cable, drawn over its conductors' wires. Where every conductor
// runs between the same two items (each end leaving one side of one item), each conductor
// keeps a straight lead of kLeadLength out of its pin, drawn by its own wire, and the leads
// then gather into one bundle that follows a wire-like route to the other end: twisted
// strands for a twisted cable, a dashed outline for a shield, and the cable's label near
// each end. The bundle runs level with one of its own conductors' pins, so a wire on a pin
// between them is not hidden under it. A shield wired at one end only is drawn as part of
// the cable: its outline is the shield for the length of the jacket, it leaves the jacket
// at its wired end like a wire, and it ends with the jacket at the other end. Otherwise a small tag with the label on each end of each conductor. Clicking the
// bundle or a tag selects the cable.
class CableItem : public QGraphicsItem
{
public:
    static constexpr qreal kLeadLength = 40;

    explicit CableItem(const Cable &cable);

    int type() const override { return CableItemType; }
    const Cable &cable() const { return m_cable; }
    QString id() const { return m_cable.id; }
    void setCable(const Cable &cable);

    // One conductor in the bundle.
    struct Lane
    {
        QString wireId;
        qreal yA = 0; // lead y at end A and end B
        qreal yB = 0;
        QString baseColor; // the wire's color codes
        QString stripeColor;
        bool factory = false;
    };
    struct Bundle
    {
        std::vector<Lane> lanes; // conductor order
        // Bundle centerline from the end of the leads at end A to those at end B. Its first
        // `gatherA` and last `gatherB` run straight while the leads gather in.
        QPainterPath path;
        qreal gatherA = 0;
        qreal gatherB = 0;
        qreal radius = 0; // half the bundle's width
        std::vector<TwistStrand> strands; // one per lane, from lead end A to lead end B
        // The way the leads leave their pins at each end (+1 right, -1 left): the jacket
        // starts where the leads end and runs on that way.
        int directionA = 1;
        int directionB = -1;
    };
    // Lays the cable out over the conductors' wire items as drawn. Hidden and off-sheet
    // wires are left out; with none left the item has nothing to draw. The bundle keeps off
    // the lines of `others` (wires drawn whole, not in this cable) where it can.
    void follow(const std::vector<const WireItem *> &conductors, const std::vector<const WireItem *> &others = {});
    const std::optional<Bundle> &bundle() const { return m_bundle; }
    const std::vector<QPointF> &tags() const { return m_tags; }
    // Where a shield leaves the jacket at one end of the bundle to run to `towards` (its pin
    // or splice) like a wire, on the jacket's edge facing it: back along the leads out of the
    // jacket's end when `towards` is behind that end, else straight off the edge just past
    // where the leads gather in (direction 0: the wire's vertical run ends there). Empty
    // without a bundle. `apart` moves that point further along, so shields of cables side by
    // side going to one place do not share one line.
    std::optional<Anchor> shieldExit(bool atEndB, const QPointF &towards, qreal apart = 0) const;
    // A shield wired at one end only: it ends with the jacket at the other end (end B when
    // true), noted there. Empty = not drawn as part of the cable.
    void setFloatingShieldEnd(std::optional<bool> atEndB);
    const std::optional<bool> &floatingShieldEnd() const { return m_floatAtB; }
    // Not drawn as a bundle: a shield wired at one end only runs beside a conductor to its
    // far end and stops at `tip`, cut back (a short bar across it). Empty = none.
    void setShieldTip(std::optional<QPointF> tip);
    const std::optional<QPointF> &shieldTip() const { return m_shieldTip; }

    QRectF boundingRect() const override;
    QPainterPath shape() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

private:
    QString text() const;
    QRectF tagRect(const QPointF &at) const;
    std::vector<QRectF> labelRects() const;
    QRectF floatRect() const;
    void updateShape();

    Cable m_cable;
    std::optional<Bundle> m_bundle;
    std::optional<bool> m_floatAtB;
    std::optional<QPointF> m_shieldTip;
    std::vector<QPointF> m_tags; // scene points on conductors' leads
    QPainterPath m_shape;
    QRectF m_bounds;
};

} // namespace tbh::app
