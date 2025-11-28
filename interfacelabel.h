#ifndef INTERFACELABEL_H
#define INTERFACELABEL_H

#include "qgraphicsitem.h"
#include <QObject>

class InterfaceLabel :  public QGraphicsTextItem
{
    Q_OBJECT
public:
    explicit InterfaceLabel(const QString &text, QGraphicsItem *parent = nullptr);
protected:
    void paint(QPainter *painter,
                           const QStyleOptionGraphicsItem *option,
               QWidget *widget) override;
private:
    QPainterPath m_backgroundPath;
    void adjustBackground();

signals:
};

#endif // INTERFACELABEL_H
