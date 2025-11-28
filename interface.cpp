#include "interface.h"

void Interface::setOwner(Node *newOwner)
{
    m_owner = newOwner;
}

void Interface::setConnectedLink(Link *newConnectedLink)
{
    m_connectedLink = newConnectedLink;
}

QString Interface::name() const
{
    return m_name;
}

Link *Interface::connectedLink() const
{
    return m_connectedLink;
}

Interface::Interface(QString name, Node* owner)
    : m_name(name), m_owner(owner)
{

}
