#ifndef ADDLINKCOMMAND_H
#define ADDLINKCOMMAND_H
#include "node.h"
#include "qgraphicsscene.h"
#include <QUndoCommand>
class AddLinkCommand : public QUndoCommand
{
public:
    AddLinkCommand(QGraphicsScene* sc, Node* src, Node* dst,
                   Interface* sourceInterface, Interface* destInterface);
    void redo() override;   // do add link
    void undo() override;   // delete link
     ~AddLinkCommand() override;

private:
    QGraphicsScene* scene;
    Node* source;
    Node* dest;
    Link* link;
    Interface* m_sourceInterface;
    Interface* m_destInterface;

    int savedIndex;
};

#endif // ADDLINKCOMMAND_H
