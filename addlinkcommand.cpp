#include "addlinkcommand.h"
#include "link.h"
#include "node.h"
#include "interface.h"
#include <QGraphicsScene>

AddLinkCommand::AddLinkCommand(QGraphicsScene* sc, Node* src, Node* dst, Interface *sourceInterface, Interface *destInterface)
    : scene(sc), source(src), dest(dst), link(nullptr), m_sourceInterface(sourceInterface), m_destInterface(destInterface)
{
    setText("Add Link");
}

AddLinkCommand::~AddLinkCommand() {
    // If link was created and not in the scene anymore (after undo), delete it.
    if (link && !link->scene())
        delete link;
}

void AddLinkCommand::redo()
{
    if (!link) {
        link = new Link(source, dest, m_sourceInterface, m_destInterface);
        savedIndex = link->getLinkIndex();
        link->addToScene(scene);
    } else {
        Link::allLinks.append(link);      // re‑register globally
        link->setLinkIndex(savedIndex);   // restore original offset
        link->addToScene(scene);
        link->updatePosition();
    }
}
void AddLinkCommand::undo()
{
    if (link) {
        link->source_interface()->setConnectedLink(nullptr);
        link->destination_interface()->setConnectedLink(nullptr);
        scene->removeItem(link);
        scene->removeItem(link->sourceLabel());
        scene->removeItem(link->destLabel());
        Link::allLinks.removeOne(link);
    }
}



