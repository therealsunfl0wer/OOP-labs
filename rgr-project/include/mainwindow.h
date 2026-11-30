#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "manager.h"
#include <QMainWindow>

class QListWidget;
class QMenu;
class QAction;
class MyDialog;

class MainWindow : public QMainWindow {
  Q_OBJECT

  static const inline QString WINDOW_TITLE = "РГР В10: Нотатки";
  static const inline QString HELP_TITLE =
      "Розрахунково-графічна робота з ООП, варіант 10.\n\n"
      "Завдання 10. Створити власну бібліотеку класів та\n"
      "запрограмувати програму, яка використовує\nнемодальні вікна діалогу.";

  Manager manager;

public:
  MainWindow(QWidget *parent = nullptr);

private:
  void rebuildDialogList(QListWidget *dialogList);
  void rebuildWindowMenu(QMenu *windowMenu, QAction *newNoteAction);
  void createNote(QListWidget *dialogList);
};

#endif // MAINWINDOW_H
