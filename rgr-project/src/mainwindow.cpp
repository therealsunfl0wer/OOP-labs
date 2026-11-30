#include "mainwindow.h"
#include "mydialog.h"
#include <QAbstractItemView>
#include <QAction>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QPushButton>
#include <QTimer>

void MainWindow::addDialogRow(QListWidget *dialogList, QMenu *windowMenu,
                              MyDialog *dialog) {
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
  connect(dialog, &QWidget::windowTitleChanged, this,
          [this, dialogList, windowMenu, label](const QString &title) {
            label->setText(title);
            rebuildWindowMenu(dialogList, windowMenu);
          });
  connect(dialog, &QDialog::finished, this,
          [this, dialog, dialogList, windowMenu, item]() {
            manager.removeDialog(dialog);
            delete dialogList->takeItem(dialogList->row(item));
            rebuildWindowMenu(dialogList, windowMenu);
          });
}

void MainWindow::rebuildWindowMenu(QListWidget *dialogList,
                                   QMenu *windowMenu) {
  windowMenu->clear();

  QAction *newNoteAction =
      windowMenu->addAction("Створити нотатку", QKeySequence::New);
  connect(newNoteAction, &QAction::triggered, this,
          [this, dialogList, windowMenu]() {
            createNote(dialogList, windowMenu);
          });

  if (manager.dialogCount() > 0) {
    windowMenu->addSeparator();
  }
  for (int row = 0; row < manager.dialogCount(); ++row) {
    QAction *dialogAction = windowMenu->addAction(manager.dialogName(row));
    connect(dialogAction, &QAction::triggered, this,
            [this, dialogList, windowMenu, row]() {
              manager.showDialog(row);
              QTimer::singleShot(0, this, [this, dialogList, windowMenu]() {
                rebuildWindowMenu(dialogList, windowMenu);
              });
            });
  }
}

void MainWindow::createNote(QListWidget *dialogList, QMenu *windowMenu) {
  MyDialog *dialog = manager.newDialog();
  if (!dialog) {
    QMessageBox::information(this, "Нотатки",
                             "Досягнуто максимальної кількості нотаток.");
    return;
  }

  addDialogRow(dialogList, windowMenu, dialog);
  dialogList->setCurrentItem(dialogList->item(dialogList->count() - 1));
  dialogList->setFocus();
  rebuildWindowMenu(dialogList, windowMenu);
}

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
  setWindowTitle(WINDOW_TITLE);

  QListWidget *dialogList = new QListWidget(this);
  dialogList->setSelectionMode(QAbstractItemView::SingleSelection);
  setCentralWidget(dialogList);

  QMenu *fileMenu = menuBar()->addMenu("Файл");
  fileMenu->addAction("Вихід", QKeySequence::Quit, this, &QWidget::close);

  QMenu *windowMenu = menuBar()->addMenu("Вікно");
  connect(windowMenu, &QMenu::aboutToShow, this,
          [this, dialogList, windowMenu]() {
            rebuildWindowMenu(dialogList, windowMenu);
          });
  connect(dialogList, &QListWidget::itemActivated, this,
          [this, dialogList, windowMenu](QListWidgetItem *item) {
            manager.showDialog(dialogList->row(item));
            rebuildWindowMenu(dialogList, windowMenu);
          });
  rebuildWindowMenu(dialogList, windowMenu);

  QMenu *helpMenu = menuBar()->addMenu("Довідка");
  helpMenu->addAction("Про програму", QKeySequence::WhatsThis, this, [this]() {
    QMessageBox::about(this, "Про програму", HELP_TITLE);
  });

  adjustSize();
}
