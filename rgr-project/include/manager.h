#ifndef MANAGER_H
#define MANAGER_H

#include "mydialog.h"
#include <vector>

class Manager {
private:
  static constexpr std::size_t MAX_DIALOGS = 10;
  std::vector<MyDialog *> dialogs;
  int nextDialogNumber = 1;

public:
  Manager() = default;
  ~Manager();

  Manager(const Manager &) = delete;
  Manager &operator=(const Manager &) = delete;

  MyDialog *newDialog();
  int dialogCount() const;
  QString dialogName(int row) const;
  void showDialog(int row);
  void removeDialog(MyDialog *dialog);
};

#endif // MANAGER_H
