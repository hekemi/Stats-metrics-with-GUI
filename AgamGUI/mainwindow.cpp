#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QProcess>
#include <QFile>
#include <QTextStream>
#include <QApplication>
#include <QDebug>

static QString readFileUtf8(const QString &path)
{
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly | QIODevice::Text))
        return QString("Не удалось открыть %1").arg(path);
    QTextStream in(&f);
    in.setCodec("UTF-8");
    return in.readAll();
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    inpStatusTimer.setSingleShot(true);
    connect(&inpStatusTimer, &QTimer::timeout, this, [this]() {
        ui->lblINPStatus->clear();
    });
    proc = new QProcess(this);
    connect(proc, &QProcess::readyReadStandardOutput,
            this, [this]() {
                ui->plainTextEditResults->appendPlainText(
                    QString::fromLocal8Bit(proc->readAllStandardOutput()));
            });
    connect(proc, &QProcess::readyReadStandardError,
            this, [this]() {
                ui->plainTextEditResults->appendPlainText(
                    QString::fromLocal8Bit(proc->readAllStandardError()));
            });
    QList<int> sizes;
    sizes << 200 << 600;              // 200 пикселей для дерева, остальное правой части
    ui->splitter->setSizes(sizes);    // objectName у сплиттера именно "splitter"
    ui->treeMethods->setMinimumWidth(350);

    bindMethod("Статистический анализ/Статистическое оценивание/Параметрические методы/Метод наименьших квадратов/Нормальное распределение",
               "MLS_Normal", "MLS_Normal");

    bindMethod("Статистический анализ/Статистическое оценивание/Параметрические методы/Метод наименьших квадратов/Распределение Вейбулла",
               "MLS_Weibull", "MLS_Weibull");

    bindMethod("Статистический анализ/Статистическое оценивание/Параметрические методы/Метод максимального правдоподобия/Нормальное распределение",
               "MLE_Normal", "MLE_Normal");

    bindMethod("Статистический анализ/Статистическое оценивание/Параметрические методы/Метод максимального правдоподобия/Распределение Вейбулла",
               "MLE_Weibull", "MLE_Weibull");
    bindMethod("Статистический анализ/Проверка статистических гипотез/Параметрические методы/Критерии аномальности/Критерий Граббса", "grubbs", "grubbs");
    bindMethod("Статистический анализ/Проверка статистических гипотез/Параметрические методы/Критерии однородности/Критерий Стьюдента-Фишера", "studentfisher", "studentfisher");
    bindMethod("Статистический анализ/Проверка статистических гипотез/Параметрические методы/Критерии однородности/Однофакторный дисперсионный анализ", "annova", "annova");
    bindMethod("Статистический анализ/Проверка статистических гипотез/Параметрические методы/Критерии согласия/Критерий Шапиро-Уилка", "shapirowilktest", "shapirowilktest");
    bindMethod("Статистический анализ/Проверка статистических гипотез/Непараметрические методы/Ранговые суммы Уилкоксона", "wilcoxon", "wilcoxon");
}


QString MainWindow::baseDirForTag(const QString &tag) const
{
    if (tag.startsWith("MLS_"))
        return "../MLS";
    if (tag.startsWith("MLE_"))
        return "../MLE";
    if (tag == "grubbs")
        return "../Grubbs";
    if (tag == "studentfisher")
        return "../StudentFisher";
    if (tag == "annova")
        return "../ANOVA";
    if (tag == "shapirowilktest")
        return "../ShapiroWilk";
    if (tag == "wilcoxon")
        return "../Wilcoxon";
    return "."; // по умолчанию
}


void MainWindow::bindMethod(const QString &pathText, const QString &tag,const QString &exe)
{
    QStringList parts = pathText.split('/');
    QTreeWidgetItem *parentItem = nullptr;
    QTreeWidget *tree = ui->treeMethods;

    for (int level = 0; level < parts.size(); ++level) {
        const QString &txt = parts[level];
        QTreeWidgetItem *found = nullptr;

        int count = parentItem ? parentItem->childCount()
                               : tree->topLevelItemCount();
        for (int i = 0; i < count; ++i) {
            QTreeWidgetItem *it = parentItem ? parentItem->child(i)
                                             : tree->topLevelItem(i);
            if (it->text(0) == txt) {
                found = it;
                break;
            }
        }
        if (!found)
            return; // нужный узел не найден
        parentItem = found;
    }

    if (parentItem) {
        parentItem->setData(0, Qt::UserRole, tag);
        parentItem->setData(0, Qt::UserRole + 1, exe);
        qDebug() << "BIND OK:" << pathText << "tag" << tag << "exe" << exe;
    } else {
        qDebug() << "BIND FAIL:" << pathText;
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}

// выбор метода в дереве
void MainWindow::on_treeMethods_itemClicked(QTreeWidgetItem *item, int)
{
    currentTag = item->data(0, Qt::UserRole).toString();
    currentExe = item->data(0, Qt::UserRole + 1).toString();

    qDebug() << "CLICK:" << item->text(0)
             << "tag =" << currentTag
             << "exe =" << currentExe;
}

// Запуск внешней программы (Linux)
void MainWindow::on_actionRun_triggered()
{
    qDebug() << "RUN triggered, tag =" << currentTag << "exe =" << currentExe;
    if (currentExe.isEmpty())
        return;

    ui->plainTextEditResults->clear();

    QString base = baseDirForTag(currentTag);
    QString program = base + "/" + currentExe;

    proc->setWorkingDirectory(base);
    proc->start(program);
}


// Показать INP
static QString readFile(const QString &path)
{
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly | QIODevice::Text))
        return QString("Не удалось открыть %1").arg(path);
    return QString::fromUtf8(f.readAll());
}


void MainWindow::on_actionShowINP_triggered()
{
    qDebug() << "Show INP triggered, tag =" << currentTag;
    if (currentTag.isEmpty())
        return;

    QString base = baseDirForTag(currentTag);
    QString path = base + "/Inp/" + currentTag + ".inp";

    ui->plainTextEditINP->setPlainText(readFileUtf8(path));
    ui->plainTextEditINP->document()->setModified(false);
}

void MainWindow::on_btnSaveINP_clicked()
{
    if (currentTag.isEmpty())
        return;

    QString base = baseDirForTag(currentTag);
    QString path = base + "/Inp/" + currentTag + ".inp";

    QFile f(path);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Text)) {
        ui->lblINPStatus->setText("Ошибка: не удалось открыть INP");
    }

    QByteArray data = ui->plainTextEditINP->toPlainText().toUtf8();
    f.write(data);
    f.close();

    ui->plainTextEditINP->document()->setModified(false);
    ui->lblINPStatus->setText("Сохранено");
    inpStatusTimer.start(2000);   // очистить через 2 секунды
}


void MainWindow::on_actionShowOUT_triggered()
{
    if (currentTag.isEmpty())
        return;

    QString base = baseDirForTag(currentTag);
    QString path = base + "/Out/" + currentTag + ".out";
    ui->plainTextEditOUT->setPlainText(readFileUtf8(path));
}

void MainWindow::on_actionClear_triggered()
{
    ui->plainTextEditINP->clear();
    ui->plainTextEditOUT->clear();
    ui->plainTextEditResults->clear();
}

