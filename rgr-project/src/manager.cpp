#include "manager.h"
#include "notedialog.h"
#include <algorithm>

Manager::~Manager() {
  for (MyDialog *dialog : dialogs) {
    delete dialog;
  }
}

MyDialog *Manager::newDialog() {
  if (dialogs.size() >= MAX_DIALOGS) {
    return nullptr;
  }

  const QString name = QString("Нотатка %1").arg(nextDialogNumber++);
  NoteDialog *dialog = new NoteDialog(name);
  dialogs.push_back(dialog);

  dialog->show();
  return dialog;
}

int Manager::dialogCount() const {
  return static_cast<int>(dialogs.size());
}

QString Manager::dialogName(int row) const { return dialogs[row]->displayName(); }

void Manager::showDialog(int row) {
  if (row < 0 || static_cast<std::size_t>(row) >= dialogs.size()) {
    return;
  }

  MyDialog *dialog = dialogs[row];
  dialog->show();
  dialog->raise();
  dialog->activateWindow();
}

void Manager::removeDialog(MyDialog *dialog) {
  const std::vector<MyDialog *>::iterator position =
      std::find(dialogs.begin(), dialogs.end(), dialog);
  if (position != dialogs.end()) {
    dialogs.erase(position);
    dialog->deleteLater();
  }
}
