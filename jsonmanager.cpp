#include "JsonManager.h"
#include <QStandardPaths>
#include <QDir>
#include <QFile>
#include <QDebug>

JsonManager::JsonManager(QObject *parent) : QObject(parent)
{
    // Path to AppData/Roaming/MyApp
    appDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    if (!QDir(appDir).exists())
        QDir().mkpath(appDir);

    defaultFile = appDir + "/default_nodes.json";
    userFile    = appDir + "/user_nodes.json";
}

void JsonManager::initializeFiles()
{
    // Create default file only once
    if (!QFile::exists(defaultFile)) {
        QJsonObject defaultData;
        defaultData["router"] = QJsonArray{"f0/0", "f0/1"};
        defaultData["switch"] = QJsonArray{"f0/1", "f0/24"};

        saveJson(defaultFile, defaultData);
        qDebug() << "Created default JSON.";
    }

    // Create empty user file only once
    if (!QFile::exists(userFile)) {
        QJsonObject empty;
        saveJson(userFile, empty);
        qDebug() << "Created user JSON.";
    }
}

QJsonObject JsonManager::loadJson(const QString &fileName)
{
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly)) {
        qWarning() << "Error opening" << fileName;
        return {};
    }
    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    return doc.object();
}

void JsonManager::saveJson(const QString &fileName, const QJsonObject &data)
{
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly)) {
        qWarning() << "Error saving" << fileName;
        return;
    }
    QJsonDocument doc(data);
    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();
}

QStringList JsonManager::getInterfaces(const QString &nodeName)
{
    QJsonObject all = loadJson(defaultFile);
    QJsonObject user = loadJson(userFile);

    // MERGE HERE – Only ONE place!
    for (auto it = user.begin(); it != user.end(); ++it) {
        all[it.key()] = it.value();   // overwrites or adds
    }

    if (all.contains(nodeName))
        return all[nodeName].toVariant().toStringList();

    return {};
}

void JsonManager::addUserNode(const QString &nodeName, const QStringList &interfaces)
{
    QJsonObject userData = loadJson(userFile);
    userData[nodeName] = QJsonArray::fromStringList(interfaces);
    saveJson(userFile, userData);
}
