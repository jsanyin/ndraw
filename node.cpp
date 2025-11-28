#include "node.h"
#include "CustomGraphicsView.h"
#include "deletenodecommand.h"
#include "interface.h"
#include "movenodecommand.h"
#include "qbrush.h"
#include "qgraphicsscene.h"
#include "qmenu.h"
#include "mainwindow.h"
#include <QGraphicsSceneContextMenuEvent>

Node::Node(qreal x, qreal y, qreal w, qreal h)
    :  QGraphicsEllipseItem(x, y, w, h)
{
    setFlag(QGraphicsItem::ItemIsMovable, true);
    setFlag(QGraphicsItem::ItemSendsGeometryChanges, true);
    setZValue(10);
    setBrush(QBrush(Qt::white));
    setFlag(QGraphicsItem::ItemIsSelectable, true);
    setNodeDeviceInterfaces();
    loadDefaultInterfaces();
}

void Node::loadDefaultInterfaces() {
    Interface* if1 = new Interface("f0/0", this);
    Interface* if2 = new Interface("f0/1", this);
    Interface* if3 = new Interface("f0/2", this);
    Interface* if4 = new Interface("f0/3", this);
    Interface* if5 = new Interface("f0/4", this);
    interfaces.append(if1);
    interfaces.append(if2);
    interfaces.append(if3);
    interfaces.append(if4);
    interfaces.append(if5);
}

void Node::setNodeDeviceInterfaces() {
    if (deviceType == "router") {
        setToolTip("Default Router Node");

    }
}
Interface* Node::addInterface(const QString& name)
{
    auto* ifc = new Interface{name, this};
    interfaces.append(ifc);
    return ifc;
}

void Node::addLink(Link* link) {
    links.append(link);
}

void Node::removeLink(Link* link) {
    links.removeOne(link);
}
QList<Link*> Node::getLinks() {
    return links;
}
QVariant Node::itemChange(GraphicsItemChange change, const QVariant &value)
{
    if (change == ItemPositionChange && scene()) {
        emit positionChanged(); // Notify edges
    }
    return QGraphicsEllipseItem::itemChange(change, value);
}
void Node::contextMenuEvent(QGraphicsSceneContextMenuEvent *event)
{
    QMenu menu;
    QAction *deleteAction = menu.addAction("Delete");
    QAction *addLinkAction = menu.addAction("Add Link");

    QAction *chosen = menu.exec(event->screenPos());
    if (chosen == deleteAction) {
        auto* cmd = new DeleteNodeCommand(scene(), this);
        MainWindow::instance()->undoStack->push(cmd);
        // Delete all links FIRST
        /*while (!links.isEmpty()) {
            Link *l = links.takeLast();  // remove from list
            scene()->removeItem(l);      // remove visuals
            delete l;                    // destructor removes from other node
        }

        scene()->removeItem(this);
        deleteLater(); */   // or: delete this;
    }
    // if (chosen == addLinkAction) {
    //     CustomGraphicsView* view = qobject_cast<CustomGraphicsView*>(this->scene()->views().first());
    //     if (view) view->startLinkCreation(this); // call method in your scene
    // }
}
void Node::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    oldPos = pos();
    QGraphicsItem::mousePressEvent(event);
}
void Node::mouseReleaseEvent(QGraphicsSceneMouseEvent *event)
{
    QGraphicsItem::mouseReleaseEvent(event);

    if (pos() != oldPos) {
        auto *cmd = new MoveNodeCommand(this, oldPos, pos());
        MainWindow::instance()->undoStack->push(cmd);
    }
}
Node::~Node()
{
    for (Link* l : links) {
        delete l;  // Link destructor removes it from BOTH nodes
    }
}

