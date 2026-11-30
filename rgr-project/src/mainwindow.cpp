#include "mainwindow.h"
#include "mydialog.h"
#include <QAbstractItemView>
#include <QAction>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QMenuBar>
#include <QMessageBox>
#include <QPushButton>

void MainWindow::addDialogRow(QListWidget *dialogList, MyDialog *dialog) {
  QListWidgetItem *item = new QListWidgetItem;
  QWidget *rowWidget = new QWidget(dialogList);
  QHBoxLayout *layout = new QHBoxLayout(rowWidget);
  layout->setContentsMargins(6, 2, 6, 2);

  QLabel *label = new QLabel(dialog->displayName(), rowWidget);
  label->setAttribute(Qt::WA_TransparentForMouseEvents);
  QPushButton *removeButton = new QPushButton("Видалити", rowWidget);
  layout->addWidget(label, 1);
  layout->addWidget(removeButton);

  dialogList->addItem(item);
  item->setSizeHint(rowWidget->sizeHint());
  dialogList->setItemWidget(item, rowWidget);
  connect(removeButton, &QPushButton::clicked, dialog,
          [dialog]() { dialog->close(); });
  connect(dialog, &QDialog::finished, this, [this, dialog, dialogList, item]() {
    manager.removeDialog(dialog);
    delete dialogList->takeItem(dialogList->row(item));
  });
}

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
  setWindowTitle(WINDOW_TITLE);

  QListWidget *dialogList = new QListWidget(this);
  dialogList->setSelectionMode(QAbstractItemView::SingleSelection);
  setCentralWidget(dialogList);
  connect(dialogList, &QListWidget::itemActivated, this,
          [this, dialogList](QListWidgetItem *item) {
            manager.showDialog(dialogList->row(item));
          });

  QMenu *fileMenu = menuBar()->addMenu("Файл");
  fileMenu->addAction("Вихід", QKeySequence::Quit, this, &QWidget::close);

  QMenu *windowMenu = menuBar()->addMenu("Вікно");
  QAction *newNoteAction =
      windowMenu->addAction("Створити нотатку", QKeySequence::New);
  connect(newNoteAction, &QAction::triggered, this, [this, dialogList]() {
    MyDialog *dialog = manager.newDialog();
    if (!dialog) {
      QMessageBox::information(this, "Нотатки",
                               "Досягнуто максимальної кількості нотаток.");
      return;
    }

    addDialogRow(dialogList, dialog);
    dialogList->setCurrentItem(dialogList->item(dialogList->count() - 1));
    dialogList->setFocus();
  });

  QMenu *helpMenu = menuBar()->addMenu("Довідка");
  helpMenu->addAction("Про програму", QKeySequence::WhatsThis, this, [this]() {
    QMessageBox::about(this, "Про програму", HELP_TITLE);
  });

  adjustSize();
}
