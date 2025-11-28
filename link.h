#ifndef LINK_H
#define LINK_H


#include "interfacelabel.h"

#include "qgraphicsitem.h"
#include <QObject>
class Node;
class Interface;

class Link : public QObject, public QGraphicsLineItem

{
    Q_OBJECT

public:
    static QList<Link*> allLinks;
    explicit Link(Node *sourceNode, Node *destNode, Interface* sourceInterface,
        Interface* destInterface);
    Link(Node* src, Interface *sourceInterface);

    void addToScene(QGraphicsScene *sc);
    void updateAllBetween(Node *a, Node *b);
    ~Link();
    InterfaceLabel *sourceLabel() const;

    InterfaceLabel *destLabel() const;

    void setDest(const QPointF &p);
    Node *getSource() const;

    void setLinkIndex(int index);
    int getLinkIndex() const;
    Interface *source_interface() const;

    Interface *destination_interface() const;

protected:
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
public slots:
    void updatePosition();



private:
    Node *source;
    Node *dest;
    Interface *m_source_interface;
    Interface *m_destination_interface;
    InterfaceLabel *m_sourceLabel = nullptr;
    InterfaceLabel *m_destLabel   = nullptr;
    int linkIndex;     // this link's number
    int totalLinks;    // total links between same nodes

};

#endif // LINK_H
