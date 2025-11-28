#include "deletenodecommand.h"
#include "qgraphicsscene.h"



DeleteNodeCommand::DeleteNodeCommand(QGraphicsScene *scene, Node *node)
:scene(scene), node(node) {
     links = node->getLinks();
}
void DeleteNodeCommand::undo()  {
    scene->addItem(node);

   for (Link* l : links){
       scene->addItem(l);
       scene->addItem(l->sourceLabel());
       scene->addItem(l->destLabel());
   }
}

void DeleteNodeCommand::redo()  {
    // store all links BEFORE removing
    //links = node->links;

    scene->removeItem(node);
    for (Link* l : links){
        scene->removeItem(l->sourceLabel());
        scene->removeItem(l->destLabel());
         scene->removeItem(l);
    }

}
