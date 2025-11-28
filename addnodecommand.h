#ifndef ADDNODECOMMAND_H
#define ADDNODECOMMAND_H

#include "node.h"
#include "qgraphicsscene.h"
#include "qundostack.h"
class AddNodeCommand : public QUndoCommand
{
public:
     AddNodeCommand(QGraphicsScene* scene, int x, int y, int w, int h);
    void redo() override;
    void undo() override;
    ~AddNodeCommand();
private:
    QGraphicsScene* scene;
    Node* node = nullptr;
    QPointF pos;
    QSizeF size;
};

#endif // ADDNODECOMMAND_H
