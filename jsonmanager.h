#ifndef JSONMANAGER_H
#define JSONMANAGER_H

#include "qobject.h"
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>
class JsonManager : public QObject
{
public:

    explicit JsonManager(QObject *parent = nullptr);
    void initializeFiles();
    QJsonObject loadJson(const QString &fileName);
    void saveJson(const QString &fileName, const QJsonObject &data);
    QStringList getInterfaces(const QString &nodeName);
    void addUserNode(const QString &nodeName, const QStringList &interfaces);
private:
    QString appDir;         // e.g. AppData/Roaming/MyApp
    QString defaultFile;    // default_nodes.json
    QString userFile;
};


#endif // JSONMANAGER_H
