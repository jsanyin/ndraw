#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QUndoStack>
QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    static MainWindow* instance();
    QUndoStack *undoStack;


    void onLinkCancelled();
private:
    static MainWindow* m_instance;
    Ui::MainWindow *ui;
    bool linkModeEnabled = false;
    void addLinkAction(bool checked);
    QAction *addLinkButton;
};
#endif // MAINWINDOW_H
