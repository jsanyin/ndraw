#ifndef INTERFACE_H
#define INTERFACE_H

#include "link.h"
#include "node.h"
#include <QObject>

class Interface : public QObject
{
    Q_OBJECT
public:
    QString m_name;          // "Gi0/0", "f0/0", "Ethernet1", etc.
    Node*   m_owner;         // back-pointer to the router/switch
    Link*   m_connectedLink = nullptr;  // null = not connected
    explicit Interface(QString name, Node* owner);


    void setOwner(Node *newOwner);

    void setConnectedLink(Link *newConnectedLink);

    QString name() const;

    Link *connectedLink() const;

signals:
};

#endif // INTERFACE_H
