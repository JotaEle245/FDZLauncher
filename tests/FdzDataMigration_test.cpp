// SPDX-License-Identifier: GPL-3.0-only
// Epoch Launcher: migración de la carpeta de datos de FDZ Launcher (fdz/FdzDataMigration.h)

#include <QDir>
#include <QFile>
#include <QTemporaryDir>
#include <QTest>

#ifdef Q_OS_WIN
#include <windows.h>
#endif

#include "fdz/FdzDataMigration.h"

using namespace FdzDataMigration;

namespace {

void writeFile(const QString& path, const QByteArray& content)
{
    QDir().mkpath(QFileInfo(path).absolutePath());
    QFile file(path);
    QVERIFY(file.open(QIODevice::WriteOnly));
    file.write(content);
}

QByteArray readFile(const QString& path)
{
    QFile file(path);
    return file.open(QIODevice::ReadOnly) ? file.readAll() : QByteArray();
}

const QString CONFIG = QStringLiteral("epochlauncher.cfg");

}  // namespace

class FdzDataMigrationTest : public QObject {
    Q_OBJECT

   private slots:
    void legacyPath_isSibling()
    {
        QTemporaryDir tmp;
        QCOMPARE(legacyDataPath(tmp.filePath("EpochLauncher")), QDir::cleanPath(tmp.filePath("FDZLauncher")));
    }

    void nothingWithoutLegacy()
    {
        QTemporaryDir tmp;
        QString error;
        QCOMPARE(migrate(tmp.filePath("FDZLauncher"), tmp.filePath("EpochLauncher"), CONFIG, &error), Result::NothingToDo);
    }

    void nothingWhenSamePath()
    {
        QTemporaryDir tmp;
        QDir().mkpath(tmp.filePath("FDZLauncher"));
        QString error;
        QCOMPARE(migrate(tmp.filePath("FDZLauncher"), tmp.filePath("FDZLauncher"), CONFIG, &error), Result::NothingToDo);
        QVERIFY(QDir(tmp.filePath("FDZLauncher")).exists());
    }

    void nothingWhenDataHasFiles()
    {
        QTemporaryDir tmp;
        QDir().mkpath(tmp.filePath("FDZLauncher"));
        writeFile(tmp.filePath("EpochLauncher/x.txt"), "x");
        QString error;
        QCOMPARE(migrate(tmp.filePath("FDZLauncher"), tmp.filePath("EpochLauncher"), CONFIG, &error), Result::Skipped);
        QVERIFY(QDir(tmp.filePath("FDZLauncher")).exists());
    }

    void migratesFolder()
    {
        QTemporaryDir tmp;
        writeFile(tmp.filePath("FDZLauncher/fdzlauncher.cfg"), "a=1");
        writeFile(tmp.filePath("FDZLauncher/fdzlauncher_update.cfg"), "b=1");
        writeFile(tmp.filePath("FDZLauncher/accounts.json"), "{}");
        writeFile(tmp.filePath("FDZLauncher/instances/a/instance.cfg"), "c=1");
        QString error;
        QCOMPARE(migrate(tmp.filePath("FDZLauncher"), tmp.filePath("EpochLauncher"), CONFIG, &error), Result::Migrated);
        QVERIFY(!QDir(tmp.filePath("FDZLauncher")).exists());
        QVERIFY(QFile::exists(tmp.filePath("EpochLauncher/epochlauncher.cfg")));
        QVERIFY(QFile::exists(tmp.filePath("EpochLauncher/epochlauncher_update.cfg")));
        QVERIFY(QFile::exists(tmp.filePath("EpochLauncher/accounts.json")));
        QVERIFY(QFile::exists(tmp.filePath("EpochLauncher/instances/a/instance.cfg")));
    }

    void migratesIntoEmptyFolder()
    {
        QTemporaryDir tmp;
        writeFile(tmp.filePath("FDZLauncher/accounts.json"), "{}");
        QDir().mkpath(tmp.filePath("EpochLauncher"));
        QString error;
        QCOMPARE(migrate(tmp.filePath("FDZLauncher"), tmp.filePath("EpochLauncher"), CONFIG, &error), Result::Migrated);
        QVERIFY(QFile::exists(tmp.filePath("EpochLauncher/accounts.json")));
    }

    void rewritesAbsolutePaths()
    {
        QTemporaryDir tmp;
        const QString legacyFwd = QDir::cleanPath(tmp.filePath("FDZLauncher"));
        const QString dataFwd = QDir::cleanPath(tmp.filePath("EpochLauncher"));
        QString legacyEsc = legacyFwd;
        legacyEsc.replace('/', "\\\\");
        QString dataEsc = dataFwd;
        dataEsc.replace('/', "\\\\");
        QString legacyOdd = legacyFwd;
        legacyOdd.replace("FDZLauncher", "FdzLauncher");

        writeFile(tmp.filePath("FDZLauncher/fdzlauncher.cfg"), ("JavaPath=" + legacyOdd + "/java/bin/javaw.exe\n").toUtf8());
        writeFile(tmp.filePath("FDZLauncher/instances/a/instance.cfg"), ("JavaPath=" + legacyEsc + "\\\\java\\\\javaw.exe\n").toUtf8());

        QString error;
        QCOMPARE(migrate(tmp.filePath("FDZLauncher"), tmp.filePath("EpochLauncher"), CONFIG, &error), Result::Migrated);

        QCOMPARE(readFile(tmp.filePath("EpochLauncher/epochlauncher.cfg")), ("JavaPath=" + dataFwd + "/java/bin/javaw.exe\n").toUtf8());
        QCOMPARE(readFile(tmp.filePath("EpochLauncher/instances/a/instance.cfg")),
                 ("JavaPath=" + dataEsc + "\\\\java\\\\javaw.exe\n").toUtf8());
    }

    void nothingWhenDataHasHiddenFile()
    {
        QTemporaryDir tmp;
        QDir().mkpath(tmp.filePath("FDZLauncher"));
        writeFile(tmp.filePath("EpochLauncher/.oculto"), "x");
#ifdef Q_OS_WIN
        SetFileAttributesW(reinterpret_cast<const wchar_t*>(tmp.filePath("EpochLauncher/.oculto").utf16()), FILE_ATTRIBUTE_HIDDEN);
#endif
        QString error;
        QCOMPARE(migrate(tmp.filePath("FDZLauncher"), tmp.filePath("EpochLauncher"), CONFIG, &error), Result::Skipped);
        QVERIFY(QDir(tmp.filePath("FDZLauncher")).exists());
    }

    void rewriteKeepsSiblingPaths()
    {
        QTemporaryDir tmp;
        const QString legacy = QDir::cleanPath(tmp.filePath("FDZLauncher"));
        const QString data = QDir::cleanPath(tmp.filePath("EpochLauncher"));
        const QString file = tmp.filePath("x.cfg");
        writeFile(file, ("A=" + legacy + "-backup/java\nB=" + legacy + "/java\nC=" + legacy + "\n").toUtf8());
        QVERIFY(rewritePaths(file, legacy, data));
        QCOMPARE(readFile(file), ("A=" + legacy + "-backup/java\nB=" + data + "/java\nC=" + data + "\n").toUtf8());
    }
};

QTEST_GUILESS_MAIN(FdzDataMigrationTest)

#include "FdzDataMigration_test.moc"
