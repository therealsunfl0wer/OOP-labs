#include "mainwindow.h"
#include <QAbstractItemView>
#include <QAction>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QPushButton>

void MainWindow::rebuildDialogList(QListWidget *dialogList) {
  dialogList->clear();

  for (int row = 0; row < manager.dialogCount(); ++row) {
    MyDialog *dialog = manager.dialogAt(row);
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
  }
}

void MainWindow::rebuildWindowMenu(QMenu *windowMenu,
                                   QAction *newNoteAction) {
  const QList<QAction *> actions = windowMenu->actions();
  for (QAction *action : actions) {
    if (action != newNoteAction) {
      windowMenu->removeAction(action);
      delete action;
    }
  }

  if (manager.dialogCount() > 0) {
    windowMenu->addSeparator();
  }
  for (int row = 0; row < manager.dialogCount(); ++row) {
    QAction *dialogAction =
        windowMenu->addAction(manager.dialogAt(row)->displayName());
    connect(dialogAction, &QAction::triggered, this,
            [this, row]() { manager.showDialog(row); });
  }
}

void MainWindow::createNote(QListWidget *dialogList) {
  MyDialog *dialog = manager.newDialog();
  if (!dialog) {
    QMessageBox::information(this, "Нотатки",
                             "Досягнуто максимальної кількості нотаток.");
    return;
  }

  connect(dialog, &QDialog::finished, this,
          [this, dialog]() { manager.removeDialog(dialog); });
  dialogList->setCurrentRow(manager.dialogCount() - 1);
  dialogList->setFocus();
}

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
  setWindowTitle(WINDOW_TITLE);

  QListWidget *dialogList = new QListWidget(this);
  dialogList->setSelectionMode(QAbstractItemView::SingleSelection);
  setCentralWidget(dialogList);

  QMenu *fileMenu = menuBar()->addMenu("Файл");
  fileMenu->addAction("Вихід", QKeySequence::Quit, this, &QWidget::close);

  QMenu *windowMenu = menuBar()->addMenu("Вікно");
  QAction *newNoteAction =
      windowMenu->addAction("Створити нотатку", QKeySequence::New);
  connect(newNoteAction, &QAction::triggered, this,
          [this, dialogList]() { createNote(dialogList); });
  connect(windowMenu, &QMenu::aboutToShow, this,
          [this, windowMenu, newNoteAction]() {
            rebuildWindowMenu(windowMenu, newNoteAction);
          });
  connect(&manager, &Manager::dialogsChanged, this,
          [this, dialogList, windowMenu, newNoteAction]() {
            rebuildDialogList(dialogList);
            rebuildWindowMenu(windowMenu, newNoteAction);
          });
  connect(dialogList, &QListWidget::itemActivated, this,
          [this, dialogList](QListWidgetItem *item) {
            manager.showDialog(dialogList->row(item));
          });

  QMenu *helpMenu = menuBar()->addMenu("Довідка");
  helpMenu->addAction("Про програму", QKeySequence::WhatsThis, this, [this]() {
    QMessageBox::about(this, "Про програму", HELP_TITLE);
  });

  adjustSize();
}
