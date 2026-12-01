#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QMessageBox>
#include <QDate>
#include <QtSql>

// ---------- Конструктор ----------
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , model(nullptr)
{
    ui->setupUi(this);

    // ----- Кнопки -----
    connect(ui->pushButton_save, &QPushButton::clicked,
            this, &MainWindow::onSaveClicked);

    connect(ui->pushButton_refresh, &QPushButton::clicked,
            this, &MainWindow::onRefreshClicked);

    connect(ui->pushButton_delete, &QPushButton::clicked,
            this, &MainWindow::onDeleteClicked);

    connect(ui->pushButton_search, &QPushButton::clicked,
            this, &MainWindow::onSearchClicked);

    connect(ui->pushButton_reset, &QPushButton::clicked,
            this, &MainWindow::onResetClicked);

    // ----- Модель таблицы -----
    model = new QSqlTableModel(this, QSqlDatabase::database());
    model->setTable("ppr");
    model->setEditStrategy(QSqlTableModel::OnManualSubmit);

    // Русские заголовки столбцов
    model->setHeaderData(0, Qt::Horizontal, "Номер");
    model->setHeaderData(1, Qt::Horizontal, "Наименование");
    model->setHeaderData(2, Qt::Horizontal, "Дата");

    ui->tableView_ppr->setModel(model);
    ui->tableView_ppr->setSortingEnabled(true);
    ui->tableView_ppr->resizeColumnsToContents();

    // Выбор строки целиком — нужно для удаления
    ui->tableView_ppr->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView_ppr->setSelectionMode(QAbstractItemView::SingleSelection);

    // Первичная загрузка данных
    model->select();
}

// ---------- Деструктор ----------
MainWindow::~MainWindow()
{
    delete ui;
}

// ---------- Кнопка «Сохранить» ----------
void MainWindow::onSaveClicked()
{
    // 1. Проверка заполнения полей
    if (ui->lineEdit_number->text().isEmpty()
        || ui->lineEdit_name->text().isEmpty()
        || ui->lineEdit_date->text().isEmpty())
    {
        QMessageBox::warning(this, "Внимание", "Заполните все поля!");
        return;
    }

    // 2. Номер должен быть числом
    bool ok = false;
    int number = ui->lineEdit_number->text().toInt(&ok);
    if (!ok)
    {
        QMessageBox::warning(this, "Внимание", "Номер должен быть числом!");
        return;
    }

    // 3. Дата в формате ДД.ММ.ГГГГ
    QDate date = QDate::fromString(ui->lineEdit_date->text(), "dd.MM.yyyy");
    if (!date.isValid())
    {
        QMessageBox::warning(this, "Внимание",
                             "Дата в формате ДД.ММ.ГГГГ, например 01.12.2026");
        return;
    }

    // 4. Запись в базу
    QSqlQuery query(QSqlDatabase::database());
    query.prepare("INSERT INTO ppr (`number`, `name`, `date`) "
                  "VALUES (:number, :name, :date)");
    query.bindValue(":number", number);
    query.bindValue(":name", ui->lineEdit_name->text());
    query.bindValue(":date", date.toString("yyyy-MM-dd"));

    if (query.exec())
    {
        QMessageBox::information(this, "Готово", "Запись сохранена!");

        ui->lineEdit_number->clear();
        ui->lineEdit_name->clear();
        ui->lineEdit_date->clear();

        model->select();
    }
    else
    {
        QMessageBox::critical(this, "Ошибка запроса", query.lastError().text());
    }
}

// ---------- Кнопка «Обновить» ----------
void MainWindow::onRefreshClicked()
{
    model->select();
}

// ---------- Кнопка «Удалить» ----------
void MainWindow::onDeleteClicked()
{
    QModelIndex index = ui->tableView_ppr->currentIndex();
    if (!index.isValid())
    {
        QMessageBox::warning(this, "Внимание",
                             "Выберите запись в таблице для удаления!");
        return;
    }

    int row = index.row();

    QMessageBox::StandardButton answer =
        QMessageBox::question(this, "Удаление",
                              "Удалить выбранную запись?",
                              QMessageBox::Yes | QMessageBox::No);

    if (answer != QMessageBox::Yes)
        return;

    if (model->removeRow(row))
    {
        if (model->submitAll())
        {
            QMessageBox::information(this, "Готово", "Запись удалена!");
            model->select();
        }
        else
        {
            model->revertAll();
            QMessageBox::critical(this, "Ошибка запроса",
                                  model->lastError().text());
        }
    }
    else
    {
        QMessageBox::critical(this, "Ошибка",
                              "Не удалось удалить строку из модели.");
    }
}

// ---------- Кнопка «Найти» ----------
void MainWindow::onSearchClicked()
{
    QString searchText = ui->lineEdit_search->text().trimmed();

    // Пустой запрос = показать всё (как «Сбросить»)
    if (searchText.isEmpty())
    {
        onResetClicked();
        return;
    }

    bool isNumber = false;
    searchText.toInt(&isNumber);

    if (isNumber)
    {
        // Если ввели число — ищем точное совпадение по номеру
        model->setFilter(QString("`number` = %1").arg(searchText));
    }
    else
    {
        // Иначе — вхождение строки в наименование
        model->setFilter(QString("`name` LIKE '%%1%'").arg(searchText));
    }

    model->select();

    if (model->rowCount() == 0)
    {
        QMessageBox::information(this, "Поиск",
                                 QString("Записей по запросу «%1» не найдено.").arg(searchText));
    }
}

// ---------- Кнопка «Сбросить» ----------
void MainWindow::onResetClicked()
{
    model->setFilter(QString());   // убрать условие WHERE
    ui->lineEdit_search->clear();  // очистить поле поиска
    model->select();               // заново загрузить все строки
}
