#include "link.h"
#include "qgraphicsscene.h"
#include "node.h"
#include "qpainter.h"
#include <QPen>
#include <QVector2D>
#include <QStyleOptionGraphicsItem>
#include "Interface.h"

QList<Link*> Link::allLinks;
Link::Link(Node* src, Interface* sourceInterface) : source(src), dest(nullptr),m_source_interface(sourceInterface) {
    setFlag(QGraphicsItem::ItemIsSelectable);
    setZValue(-1);

    // Start link at source with temporary end
    QPointF start = source->mapToScene(source->boundingRect().center());
    setLine(QLineF(start, start));  // zero-length line initially
}
Link::Link(Node *sourceNode, Node *destNode,Interface* sourceInterface,
           Interface* destInterface)
    : source(sourceNode), dest(destNode), m_source_interface(sourceInterface),m_destination_interface(destInterface)
{
    m_source_interface->setConnectedLink(this);
    m_destination_interface->setConnectedLink(this);
    sourceInterface->setConnectedLink(this);
    destInterface->setConnectedLink(this);
    source->addLink(this);
    dest->addLink(this);
    allLinks.append(this);
    totalLinks = 0;
    for (const Link* l : std::as_const(allLinks)){
        if ((l->source == source && l->dest == dest) ||
            (l->source == dest && l->dest == source)) {
            totalLinks++;
        }
    }

    // Assign index (for current link only)
    linkIndex = totalLinks - 1;




    setPen(QPen(Qt::black, 2));
    setFlag(QGraphicsItem::ItemIsSelectable, true);
    setZValue(-10);        // draw behind nodes
    //setZValue(-1 - linkIndex);
    m_sourceLabel = new InterfaceLabel(m_source_interface->name());
    m_destLabel   = new InterfaceLabel(m_destination_interface->name());

    // connect signals
    connect(source, &Node::positionChanged, this, &Link::updatePosition);
    connect(dest,   &Node::positionChanged, this, &Link::updatePosition);

    updatePosition();     // initial update

}

void Link::addToScene(QGraphicsScene *sc)
{
    sc->addItem(this);            // add the link first
    sc->addItem(m_sourceLabel);     // then the labels
    sc->addItem(m_destLabel);
    updatePosition();
}

void Link::updatePosition()
{
    if (!scene()) return;

    // 1) real node centers (take rotation/transform into account)
    QPointF srcCenter = source->mapToScene(source->boundingRect().center());
    QPointF dstCenter = dest->mapToScene(dest->boundingRect().center());

    QLineF fullLine(srcCenter, dstCenter);
    qreal spacing = 30.0; // pixels between links
    // qreal offsetFactor;

    // if (totalLinks % 2 == 1) {
    //     // odd
    //     int mid = totalLinks / 2;

    //     offsetFactor = linkIndex - mid;   // 0 at center
    // } else {
    //     // even
    //     int mid = totalLinks / 2;
    //     offsetFactor = (linkIndex - mid + 0.5);
    // }
    int offsetFactor = 0;
    if (linkIndex % 2 == 0)
        offsetFactor =  linkIndex / 2;
    else
        offsetFactor = -(linkIndex + 1) / 2;
    if (abs(offsetFactor) > 4) offsetFactor = 0;  // optional limit

    QLineF perp = fullLine.normalVector();
    perp.setLength(spacing * offsetFactor);

    // shift link point A+B perpendicularly
    QLineF adjustedLine(
        fullLine.p1() + (perp.p2() - perp.p1()),
        fullLine.p2() + (perp.p2() - perp.p1())
        );
    setLine(adjustedLine);
    // 2) geometry params
    const qreal marginFromNode = source->rect().width() / 2.0 + 30.0;
    const qreal labelOffset = 12.0;

    // 3) normalized direction (unit vector from src->dst)
    QLineF uv = adjustedLine.unitVector();
    QPointF dir = uv.p2() - uv.p1();    // direction vector (length 1)
    QPointF A = adjustedLine.p1();  // Start of shifted link
    QPointF B = adjustedLine.p2();  // End of shifted link
    // 4) anchor points (center positions for labels)
    QPointF srcAnchor = A + dir * (marginFromNode + labelOffset);
    QPointF dstAnchor = B - dir * (marginFromNode + labelOffset);

    // 5) place & rotate labels so their CENTER is at anchor
    // make sure boundingRect() is up-to-date (font/text set already)
    QRectF brSrc = m_sourceLabel->boundingRect();
    QPointF centerSrc = brSrc.center();

    QRectF brDst = m_destLabel->boundingRect();
    QPointF centerDst = brDst.center();

    // set transform origin to item-local center
    m_sourceLabel->setTransformOriginPoint(centerSrc);
    m_destLabel->setTransformOriginPoint(centerDst);

    // setPos expects the top-left of the item in scene coords,
    // so subtract the local center to align center to anchor.
    m_sourceLabel->setPos(srcAnchor - centerSrc);
    m_destLabel->setPos(dstAnchor - centerDst);

    // 6) rotate around that center to align with the line
    qreal angle = std::atan2(adjustedLine.dy(), adjustedLine.dx()) * 180.0 / M_PI;

    // Optional: keep text readable (flip when upside-down)
    qreal normalized = std::fmod(angle + 360.0, 360.0);
    if (normalized > 90.0 && normalized < 270.0) {
        // flip text to remain upright
        m_sourceLabel->setRotation(angle + 180.0);
        m_destLabel->setRotation(angle + 180.0);
    } else {
        m_sourceLabel->setRotation(angle);
        m_destLabel->setRotation(angle);
    }
}

Interface *Link::destination_interface() const
{
    return m_destination_interface;
}

Interface *Link::source_interface() const
{
    return m_source_interface;
}

Node *Link::getSource() const
{
    return source;
}

InterfaceLabel *Link::destLabel() const
{
    return m_destLabel;
}

InterfaceLabel *Link::sourceLabel() const
{
    return m_sourceLabel;
}

void Link::updateAllBetween(Node* a, Node* b)
{
    for (Link* l : allLinks) {
        if ((l->source == a && l->dest == b) ||
            (l->source == b && l->dest == a)) {
            l->updatePosition();
        }
    }
}
void Link::setDest(const QPointF& p) {
    prepareGeometryChange();
    setLine(QLineF(QPointF(source->mapToScene(source->boundingRect().center())), p));
}
void Link::setLinkIndex(int index) {
    linkIndex = index;
}
int Link::getLinkIndex() const {
    return linkIndex;
}
void Link::paint(QPainter *painter,
                 const QStyleOptionGraphicsItem *option,
                 QWidget *widget)
{
    QPen p = pen();

    if (option->state & QStyle::State_Selected) {
        // If selected, make it red (or any highlight color)
        p.setColor(Qt::red);
        p.setWidth(p.width() + 1); // optional: make it thicker
    }

    painter->setPen(p);
    painter->drawLine(line());
}

Link::~Link()
{
    source->removeLink(this);
    if (dest && dest != source) dest->removeLink(this);
    delete m_sourceLabel;
    delete m_destLabel;
}

