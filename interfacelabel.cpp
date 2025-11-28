#include "interfacelabel.h"
#include "qfont.h"
#include "qpainter.h"
#include "qpen.h"

InterfaceLabel::InterfaceLabel(const QString &text, QGraphicsItem *parent)
    : QGraphicsTextItem(text, parent)
{
    setDefaultTextColor(Qt::white);
    QFont font("Arial", 9);
    font.setBold(true);
    setFont(font);
    setZValue(-10);


}
void InterfaceLabel::paint(QPainter *painter,
                           const QStyleOptionGraphicsItem *option,
                           QWidget *widget)
{
    // Draw background rectangle
    QRectF rect = boundingRect();
    painter->setBrush(QColor(0, 0, 0, 180));
    painter->setPen(Qt::NoPen);
    painter->drawRect(rect);

    // Draw the actual text
    QGraphicsTextItem::paint(painter, option, widget);
}
