#include "addnodecommand.h"



AddNodeCommand::AddNodeCommand(QGraphicsScene *scene, int x, int y, int w, int h)
    :    scene(scene), pos(x, y), size(w, h)
{

}
void AddNodeCommand::redo()  {
    if (!node)  // create only once
        node = new Node(pos.x(), pos.y(), size.width(), size.height());
    scene->addItem(node);
}

void AddNodeCommand::undo()  {
    scene->removeItem(node);
    delete node;
}
AddNodeCommand::~AddNodeCommand() {
    if (node && !node->scene())   // only delete if not inside scene
        delete node;
}
