#ifndef MANAGER_H
#define MANAGER_H

#include "mydialog.h"
#include <QObject>
#include <vector>

class Manager : public QObject {
  Q_OBJECT

private:
  static constexpr std::size_t MAX_DIALOGS = 10;
  std::vector<MyDialog *> dialogs;
  int nextDialogNumber = 1;

public:
  Manager() = default;
  ~Manager() override;

  Manager(const Manager &) = delete;
  Manager &operator=(const Manager &) = delete;

  MyDialog *newDialog();
  int dialogCount() const;
  MyDialog *dialogAt(int row) const;
  void showDialog(int row);
  void removeDialog(MyDialog *dialog);

signals:
  void dialogsChanged();
};

#endif // MANAGER_H
