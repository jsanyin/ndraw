#ifndef CUSTOMGRAPHICSVIEW_H
#define CUSTOMGRAPHICSVIEW_H

#include "link.h"
#include <QGraphicsView>
#include <QWheelEvent>

class CustomGraphicsView : public QGraphicsView
{
    Q_OBJECT
public:
    explicit CustomGraphicsView(QWidget *parent = nullptr);

    void startLinkCreation(Node *node, Interface *selectedIface);
    void setWaitingForSourceNode(bool newWaitingForSourceNode);

    bool getWaitingForSourceNode() const;

    void cancelLinkCreation();
    bool getCreatingLink() const { return creatingLink; }
    void setWaitingForDestNode(bool newWaitingForDestNode);

    bool getWaitingForDestNode() const;

protected:
    void wheelEvent(QWheelEvent *event) override;   // zoom with mouse wheel
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;

    void keyPressEvent(QKeyEvent *event) override;
private:
    bool m_panning = false;
    QPoint m_lastPos;
    Link* tempLink = nullptr;
    Node* linkStartNode = nullptr;
    bool creatingLink = false;
    bool m_addingLink = false;
    bool waitingForSourceNode = false;
    bool waitingForDestNode = false;
signals:
    void linkCancelled();

};

#endif // CUSTOMGRAPHICSVIEW_H
