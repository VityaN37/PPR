#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSqlTableModel>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onSaveClicked();      // кнопка «Сохранить»
    void onRefreshClicked();   // кнопка «Обновить»
    void onDeleteClicked();    // кнопка «Удалить»
    void onSearchClicked();    // кнопка «Найти»
    void onResetClicked();     // кнопка «Сбросить»

private:
    Ui::MainWindow *ui;
    QSqlTableModel *model;
};

#endif // MAINWINDOW_H
