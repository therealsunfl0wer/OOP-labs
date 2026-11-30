#ifndef MANAGER_H
#define MANAGER_H

#include "mydialog.h"
#include <QList>
#include <QObject>

class Manager : public QObject {
  Q_OBJECT

private:
  static constexpr qsizetype MAX_DIALOGS = 10;
  QList<MyDialog *> dialogs;
  int nextDialogNumber = 1;

public:
  Manager() = default;
  ~Manager() override;

  Manager(const Manager &) = delete;
  Manager &operator=(const Manager &) = delete;

  MyDialog *newDialog();
  qsizetype dialogCount() const;
  MyDialog *dialogAt(int row) const;
  void showDialog(int row);
  void removeDialog(MyDialog *dialog);

signals:
  void dialogsChanged();
};

#endif // MANAGER_H
