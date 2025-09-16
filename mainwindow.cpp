#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QFile>
#include <QFileDialog>
#include <QTextStream>
#include <QMessageBox>
#include <QFontDialog>
#include <QColorDialog>
#include <QFileInfo>
#include <QPalette>
#include<QPrinter>
#include<QPrintDialog>



MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->setCentralWidget(ui->textEdit);
    filepath = "";
}

MainWindow::~MainWindow()
{
    delete ui;
}

// Helper: Ask to save if modified
bool MainWindow::maybeSave()
{
    if (!ui->textEdit->document()->isModified())
        return true;

    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Unsaved Changes",
                                  "You have unsaved changes. Do you want to save them?",
                                  QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel);
    if (reply == QMessageBox::Yes) {
        on_actionSave_triggered();
        return true;
    } else if (reply == QMessageBox::Cancel) {
        return false;
    }
    return true;
}

// New File
void MainWindow::on_actionFIle_triggered()
{
    if (!maybeSave()) return;

    filepath = "";
    ui->textEdit->clear();
    this->setWindowTitle("Untitled - Text Editor");
}

// Open File
void MainWindow::on_actionOpen_triggered()
{
    if (!maybeSave()) return;

    QString filename = QFileDialog::getOpenFileName(this, "Open File", "", "Text Files (*.txt);;All Files (*)");
    if (filename.isEmpty())
        return;

    QFile file(filename);
    if (!file.open(QFile::ReadOnly | QFile::Text)) {
        QMessageBox::warning(this, "Warning", "Could not open file");
        return;
    }

    QTextStream in(&file);
    QString text = in.readAll();
    ui->textEdit->setText(text);
    file.close();

    filepath = filename;
    this->setWindowTitle(QFileInfo(filename).fileName() + " - Text Editor");
    statusBar()->showMessage("File opened", 2000);
}

// Save File
void MainWindow::on_actionSave_triggered()
{
    QString filename = filepath;

    if (filename.isEmpty()) {
        filename = QFileDialog::getSaveFileName(this, "Save File", "", "Text Files (*.txt);;All Files (*)");
        if (filename.isEmpty())
            return;

        if (!filename.endsWith(".txt", Qt::CaseInsensitive))
            filename += ".txt";

        filepath = filename;
    }

    QFile file(filename);
    if (!file.open(QFile::WriteOnly | QFile::Text)) {
        QMessageBox::warning(this, "Warning", "Could not save file");
        return;
    }

    QTextStream out(&file);
    QString text = ui->textEdit->toPlainText();
    out << text;
    file.flush();
    file.close();

    this->setWindowTitle(QFileInfo(filename).fileName() + " - Text Editor");
    statusBar()->showMessage("File saved", 2000);
}

// Save As
void MainWindow::on_actionSave_As_triggered()
{
    QString filename = QFileDialog::getSaveFileName(this, "Save File As", "", "Text Files (*.txt);;All Files (*)");
    if (filename.isEmpty())
        return;

    if (!filename.endsWith(".txt", Qt::CaseInsensitive))
        filename += ".txt";

    filepath = filename;

    QFile file(filename);
    if (!file.open(QFile::WriteOnly | QFile::Text)) {
        QMessageBox::warning(this, "Warning", "Could not save file");
        return;
    }

    QTextStream out(&file);
    QString text = ui->textEdit->toPlainText();
    out << text;
    file.flush();
    file.close();

    this->setWindowTitle(QFileInfo(filename).fileName() + " - Text Editor");
    statusBar()->showMessage("File saved as new file", 2000);
}

// Edit Actions
void MainWindow::on_actionCut_triggered()
{
    ui->textEdit->cut();
}

void MainWindow::on_actionCopy_triggered()
{
    ui->textEdit->copy();
}

void MainWindow::on_actionPaste_triggered()
{
    ui->textEdit->paste();
}

void MainWindow::on_actionUndo_triggered()
{
    ui->textEdit->undo();
}

void MainWindow::on_actionRedo_triggered()
{
    ui->textEdit->redo();
}

// Font
void MainWindow::on_actionFonr_triggered()
{
    bool ok;
    QFont font = QFontDialog::getFont(&ok, this);
    if(ok)
    {
        ui->textEdit->setFont(font);
    }
}

// Text Color
void MainWindow::on_actionColor_triggered()
{
    QColor color = QColorDialog::getColor(Qt::black, this, "Choose Text Color");
    if(color.isValid())
    {
        ui->textEdit->setTextColor(color);
    }
}

// Highlight/Selected Text Background
void MainWindow::on_actionBackgroud_Color_triggered()
{
    QColor color = QColorDialog::getColor(Qt::white, this, "Choose Highlight Color");
    if(color.isValid())
    {
        ui->textEdit->setTextBackgroundColor(color);
    }
}

// Editor Background
void MainWindow::on_actionBC_Edit_Text_triggered()
{
    QColor color = QColorDialog::getColor(Qt::white, this, "Choose Editor Background");
    if(color.isValid())
    {
        QPalette p = ui->textEdit->palette();
        p.setColor(QPalette::Base, color);  // Base sets QTextEdit background
        ui->textEdit->setPalette(p);
    }
}

void MainWindow::on_actionPrint_triggered()
{
    QPrinter printer;
    printer.setPrinterName("desiered Printer Name");
    QPrintDialog dialog(&printer,this);
    if (dialog.exec() == QDialog::Rejected)
        return;

    ui->textEdit->print(&printer);

}

