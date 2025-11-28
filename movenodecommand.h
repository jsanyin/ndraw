#ifndef MOVENODECOMMAND_H
#define MOVENODECOMMAND_H

#include "node.h"
#include "qundostack.h"
class MoveNodeCommand : public QUndoCommand
{
public:
    MoveNodeCommand(Node* node, const QPointF& oldPos, const QPointF& newPos);
protected:
    void redo() override;
    void undo() override;

private:
    Node* node;
    QPointF oldPos;
    QPointF newPos;
};

#endif // MOVENODECOMMAND_H
