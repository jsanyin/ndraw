#include "movenodecommand.h"


MoveNodeCommand::MoveNodeCommand(Node *node, const QPointF &oldPos, const QPointF &newPos)
 : node(node), oldPos(oldPos), newPos(newPos)
{

}

void MoveNodeCommand::undo()
{
    node->setPos(oldPos);
    for (Link* l : node->getLinks())
    {
        l->updatePosition();
    }
}

void MoveNodeCommand::redo()
{
    node->setPos(newPos);
    for (Link* l : node->getLinks())
    {
        l->updatePosition();
    }
}
