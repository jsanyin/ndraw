#include "CustomGraphicsView.h"
#include "addlinkcommand.h"
#include "node.h"
#include <QPainter>
#include "mainwindow.h"
#include "qmenu.h"
#include "interface.h"
CustomGraphicsView::CustomGraphicsView(QWidget *parent)
    : QGraphicsView(parent)
{
    setDragMode(QGraphicsView::RubberBandDrag);

    // Enable smooth rendering
    setRenderHints(QPainter::Antialiasing |

                   QPainter::SmoothPixmapTransform);

    // Optional: keep aspect ratio when zooming
    setResizeAnchor(QGraphicsView::AnchorUnderMouse);
    setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
}

void CustomGraphicsView::wheelEvent(QWheelEvent *event)
{
    const double scaleFactor = 1.15;

    if (event->angleDelta().y() > 0)      // Zoom in
        scale(scaleFactor, scaleFactor);
    else                                  // Zoom out
        scale(1.0 / scaleFactor, 1.0 / scaleFactor);
}
void CustomGraphicsView::mousePressEvent(QMouseEvent *event)
{
    QPointF scenePos = mapToScene(event->pos());
    QGraphicsItem* clicked = scene()->itemAt(scenePos, QTransform());

    Node* node = dynamic_cast<Node*>(clicked);

    if (waitingForSourceNode && node && event->button() == Qt::LeftButton) {
        QMenu menu;
        for (Interface* iface : node->interfaces) {
            qDebug() << iface->name();
            if (iface->connectedLink() == nullptr){
            QAction* ifaceAction = menu.addAction(iface->name());
                ifaceAction->setData(QVariant::fromValue<void*>(iface));
            }
        }

        QAction* chosen = menu.exec(event->globalPos());
        if (!chosen) return;
        Interface* selectedIface = static_cast<Interface*>(
            chosen->data().value<void*>());

        startLinkCreation(node, selectedIface);        // Start from this node!
        waitingForSourceNode = false;
        waitingForDestNode = true;
        return;
    }
    else
    if (event->button() == Qt::MiddleButton) {
        m_panning = true;
        m_lastPos = event->pos();
        setCursor(Qt::ClosedHandCursor);
    } else if (creatingLink && tempLink)
    {
        QPointF scenePos = mapToScene(event->pos());
        QGraphicsItem* item = scene()->itemAt(scenePos, QTransform());
        Node* destNode = qgraphicsitem_cast<Node*>(item);
        // 🔥 ADD THIS CHECK:
        if (!destNode) {
            // Cancel the link safely
            scene()->removeItem(tempLink);
            delete tempLink;
            tempLink = nullptr;
            creatingLink = false;
            waitingForDestNode = false;
            waitingForSourceNode = true;    // Ready to start again
            return;  // 🚨 Prevent crash
        }
        QMenu menu;

        for (Interface* iface : destNode->interfaces) {
            if (iface->connectedLink() == nullptr) {   // Only free ones
                QAction* ifaceAction = menu.addAction(iface->name());
                ifaceAction->setData(QVariant::fromValue<void*>(iface));
            }
        }

        QAction* chosen = menu.exec(event->globalPos());

        if (!chosen) return;           // User canceled
        Interface* selectedDestIface = static_cast<Interface*>(
            chosen->data().value<void*>()
            );

        if (destNode && destNode != linkStartNode) {
            Node* sourceNode = tempLink->getSource();
            Interface* sourceInterface = tempLink->source_interface();
            //Link* link = new Link(sourceNode,destNode);
            //link->addToScene(scene());


            AddLinkCommand* cmd = new AddLinkCommand(scene(), sourceNode,
                                          destNode,sourceInterface,selectedDestIface);
            MainWindow::instance()->undoStack->push(cmd);
            scene()->removeItem(tempLink);
            delete tempLink;
            waitingForSourceNode = true;     // 🔥 Keep adding links
            waitingForDestNode = false;

        } else { // cancel
            scene()->removeItem(tempLink);
             delete tempLink;
        }

        creatingLink = false;
        tempLink = nullptr;
        linkStartNode = nullptr;
    }
    else
        QGraphicsView::mousePressEvent(event);

}

void CustomGraphicsView::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::MiddleButton) {
        m_panning = false;
        setCursor(Qt::ArrowCursor);
    } else {
        QGraphicsView::mouseReleaseEvent(event);
    }

}

void CustomGraphicsView::mouseMoveEvent(QMouseEvent *event)
{
    if (m_panning) {
        // movement in widget space → shift view rectangle
        QPointF delta = mapToScene(m_lastPos) - mapToScene(event->pos());
        translate(delta.x(), delta.y());
        m_lastPos = event->pos();
    } else
        if (creatingLink && tempLink) {
            QPointF scenePos = mapToScene(event->pos());
            tempLink->setDest(scenePos);  // update the line
        }
    else{
        QGraphicsView::mouseMoveEvent(event);
    }
}
void CustomGraphicsView::keyPressEvent(QKeyEvent* event) {
    if (event->key() == Qt::Key_Escape) {
        waitingForSourceNode = false;
        cancelLinkCreation();
        unsetCursor();
        emit linkCancelled();
        return;
    }
    QGraphicsView::keyPressEvent(event);
}


bool CustomGraphicsView::getWaitingForDestNode() const
{
    return waitingForDestNode;
}

void CustomGraphicsView::setWaitingForDestNode(bool newWaitingForDestNode)
{
    waitingForDestNode = newWaitingForDestNode;
}

bool CustomGraphicsView::getWaitingForSourceNode() const
{
    return waitingForSourceNode;
}

void CustomGraphicsView::setWaitingForSourceNode(bool newWaitingForSourceNode)
{
    waitingForSourceNode = newWaitingForSourceNode;
}
void CustomGraphicsView::startLinkCreation(Node* node,  Interface* selectedIface) {
    linkStartNode = node;
    tempLink = new Link(node, selectedIface);//selectedIface is the source interface
    //selectedIface->setConnectedLink(tempLink);

    scene()->addItem(tempLink);
    creatingLink = true;
}
void CustomGraphicsView::cancelLinkCreation()
{
    waitingForSourceNode = false;
    creatingLink = false;

    if (tempLink) {
        scene()->removeItem(tempLink);
        delete tempLink;
        tempLink = nullptr;
    }

    linkStartNode = nullptr;
    unsetCursor();
}
