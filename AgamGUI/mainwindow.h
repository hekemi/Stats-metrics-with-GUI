#pragma once
#include <QMainWindow>
#include <QTreeWidgetItem>
#include <QProcess>
#include <QTimer>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_actionRun_triggered();
    void on_actionShowINP_triggered();
    void on_actionShowOUT_triggered();
    void on_actionClear_triggered();
    void on_treeMethods_itemClicked(QTreeWidgetItem *item, int column);
    void on_btnSaveINP_clicked();

private:
    QTimer inpStatusTimer;
    QProcess *proc = nullptr;
    QString baseDirForTag(const QString &tag) const;
    void bindMethod(const QString &pathText,
                    const QString &tag,
                    const QString &exe);
    Ui::MainWindow *ui;
    QString currentTag;   // например "MLE_Normal"
    QString currentExe;   // например "mle_normal.exe"
};

