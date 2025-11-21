#include "mywidget.h"
#include "ui_mywidget.h"

#include <QFile>
#include <QDebug>
#include <QFileDialog>

QString mFilename = "C:/Users/se893/Documents/ContactBook/data.csv"; //存檔路徑
void Write (QString Filename, QString str){
    QFile mFile (Filename);
    if(!mFile.open(QFile::WriteOnly | QFile::Text)) {
        qDebug() <<"檔案開啟失敗!";
        return;
    }
    QTextStream out (&mFile);
    out<<str;
    out.flush();
    mFile.flush();
    mFile.close();
}

MyWidget::MyWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MyWidget)
{
    ui->setupUi(this);

    QStringList ColTotle;
    ui->tableWidget->setColumnCount (4);
    ColTotle<<QStringLiteral("學號")<<QStringLiteral("班級")<<QStringLiteral ("姓名")<<QStringLiteral ("電話");
    ui->tableWidget->setHorizontalHeaderLabels (ColTotle);
}

MyWidget::~MyWidget()
{
    delete ui;
}

void MyWidget::on_pushButton_clicked()
{
    QTableWidgetItem *inputRow1, *inputRow2, *inputRow3, *inputRow4;

    inputRow1 =new QTableWidgetItem(QString(ui->lineEdit->text()));
    inputRow2 =new QTableWidgetItem(QString(ui->lineEdit_2->text()));
    inputRow3 =new QTableWidgetItem(QString (ui->lineEdit_3->text()));
    inputRow4 =new QTableWidgetItem(QString (ui->lineEdit_4->text()));

    ui->tableWidget->insertRow (ui->tableWidget->rowCount());

    ui->tableWidget->setItem(ui->tableWidget->rowCount()-1,0,inputRow1);
    ui->tableWidget->setItem(ui->tableWidget->rowCount()-1,1, inputRow2);
    ui->tableWidget->setItem(ui->tableWidget->rowCount()-1,2,inputRow3);
    ui->tableWidget->setItem(ui->tableWidget->rowCount()-1,3,inputRow4);
}


void MyWidget::on_pushButton_2_clicked()
{
    QString saveFile="";
    for (int i = 0 ;i<ui->tableWidget->rowCount();i++) {
        for (int j = 0 ;j<ui->tableWidget->columnCount();j++){
            saveFile+=ui->tableWidget->item(i,j)->text()+",";
        }
        saveFile+="\n";
    }
    Write (mFilename, saveFile);
    //呼叫Write
}

void MyWidget::on_pushButton_3_clicked()
{
    QString filename = QFileDialog::getOpenFileName(
        this,
        "載入資料",
        "data.csv",
        "CSV files (*.csv);;Text files (*.txt)"
        );

    if (filename.isEmpty()) {
        return;
    }

    QFile file(filename);
    if (!file.open(QFile::ReadOnly | QFile::Text)) {
        qDebug() << "無法開啟檔案!";
        return;
    }
    QTextStream in(&file);
    ui->tableWidget->setRowCount(0);
    int row = 0;
    while (!in.atEnd()) {
        QString line = in.readLine();
        if (line.trimmed().isEmpty()) continue;

        QStringList cols = line.split(",");

        ui->tableWidget->insertRow(row);

        for (int col = 0; col < cols.size() && col < ui->tableWidget->columnCount(); col++) {
            ui->tableWidget->setItem(row, col, new QTableWidgetItem(cols[col]));
        }

        row++;
    }
    file.close();
    qDebug() << "載入成功：" << filename;
}

void MyWidget::on_pushButton_4_clicked()
{
    close();
}
