#ifndef NODE_H
#define NODE_H


#include "link.h"
#include <QGraphicsEllipseItem>
#include <QObject>

class Interface;

class Node : public QObject, public QGraphicsEllipseItem
{
    Q_OBJECT  // REQUIRED for signals/slots

public:
    enum class DeviceType {
        Router,
        Switch,
        Firewall,
        PC,
        Server,
        Unknown
    };
    QList<Interface*> interfaces;
    Node(qreal x = 0,
         qreal y = 0,
         qreal w = 60,
         qreal h = 60);

    Interface* addInterface(const QString& name);
    void addLink(Link* link);
    void removeLink(Link* link);

    QList<Link*> links;
    ~Node();
    QList<Link *> getLinks();
    void setDeviceType(const QString& deviceType) { this->deviceType = deviceType; }
    QString getType() const { return deviceType; }

    void loadDefaultInterfaces();
protected:
    QVariant itemChange(GraphicsItemChange change, const QVariant &value) override;

    void contextMenuEvent(QGraphicsSceneContextMenuEvent *event) override;
    void mouseReleaseEvent(QGraphicsSceneMouseEvent *event) override;
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
private:
    QPointF oldPos;
    QString deviceType;
    void setNodeDeviceInterfaces();
signals:
    void positionChanged();
};

#endif // NODE_H
