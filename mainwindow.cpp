#include "mainwindow.h"
#include "jsonmanager.h"
#include "addnodecommand.h"
#include "link.h"
#include "node.h"
#include "ui_mainwindow.h"
#include <QToolBar>
MainWindow* MainWindow::m_instance = nullptr;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    JsonManager json;
    json.initializeFiles();

    QStringList interfaces = json.getInterfaces("router");
    qDebug() << interfaces;   // ["f0/0", "f0/1"]


    m_instance = this;
    ui->setupUi(this);
    QGraphicsScene *scene = new QGraphicsScene(this);
    scene->setSceneRect(0, 0, 2000, 2000);
    ui->graphicsView->setRenderHint(QPainter::Antialiasing, true);
    ui->graphicsView->setScene(scene);
    // ui->graphicsView->scale(1.0 / 1.6, 1.0 / 1.6);
    undoStack = new QUndoStack(this);

    // Hook up menu actions
    QAction *undoAction = undoStack->createUndoAction(this, tr("&Undo"));
    QAction *redoAction = undoStack->createRedoAction(this, tr("&Redo"));
    ui->menuEdit->addAction(undoAction);
    ui->menuEdit->addAction(redoAction);

    Node *node1 = new Node(1000, 1000, 100,100);
    Node *node2 = new Node(600, 600, 100,100);

    scene->addItem(node1);
    scene->addItem(node2);
    undoStack->push(new AddNodeCommand(scene, 1200, 1200, 100, 100));

    // Link *link = new Link(node1, node2);
    // link->addToScene(scene);
    // Link *link1 = new Link(node1, node2);
    // link1->addToScene(scene);
    // Link *link2 = new Link(node1, node2);
    // link2->addToScene(scene);
    // Link *link3 = new Link(node1, node2);
    // link3->addToScene(scene);
    // Link *link5 = new Link(node1, node2);
    // link5->addToScene(scene);

    Node *node3 = new Node(300, 300, 200, 200);
    Node *node4 = new Node(400, 400, 200,200);

    scene->addItem(node3);
    scene->addItem(node4);
    // Link *link6 = new Link(node3, node4);
    // link6->addToScene(scene);
    // // Link *link7 = new Link(node1, node4);
    // link7->addToScene(scene);

    QToolBar *toolbar = addToolBar("Main Toolbar");

    // Create action (button)
    addLinkButton = new QAction("Add link", this);
    // Optional: add an icon
    addLinkButton->setIcon(QIcon(":/icons/save.png"));  // if you have an icon
    addLinkButton->setCheckable(true);
    // Connect the button to a function
    connect(addLinkButton, &QAction::toggled, this, &MainWindow::addLinkAction);
    connect(ui->graphicsView, &CustomGraphicsView::linkCancelled,
            this, &MainWindow::onLinkCancelled);
    // Add button to toolbar
    toolbar->addAction(addLinkButton);
}
MainWindow* MainWindow::instance()
{
    return m_instance;
}
void MainWindow::addLinkAction(bool checked)
{
    CustomGraphicsView* view =
        qobject_cast<CustomGraphicsView*>(ui->graphicsView->scene()->views().first());

    if (!view) return;

    if (checked) {
        view->setWaitingForSourceNode(true);
        view->setCursor(Qt::CrossCursor);
    } else {
        view->setWaitingForSourceNode(false);
        view->setWaitingForDestNode(false);
        view->cancelLinkCreation();
        view->unsetCursor(); // back to normal
    }
}
void MainWindow::onLinkCancelled()
{
    addLinkButton->setChecked(false); // <- unchecks toggle button
}


MainWindow::~MainWindow()
{
    delete ui;
}
