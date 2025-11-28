#ifndef DELETENODECOMMAND_H
#define DELETENODECOMMAND_H

#include "node.h"
#include "qundostack.h"
class DeleteNodeCommand : public QUndoCommand
{
public:
    DeleteNodeCommand(QGraphicsScene* scene, Node* node);
protected:
    void redo() override;
    void undo() override;
private:
    QGraphicsScene* scene;
    Node* node;
    QList<Link*> links;
};

#endif // DELETENODECOMMAND_H
