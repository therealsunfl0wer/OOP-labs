#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "manager.h"
#include <QMainWindow>

class QListWidget;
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
  void addDialogRow(QListWidget *dialogList, MyDialog *dialog);
};

#endif // MAINWINDOW_H
