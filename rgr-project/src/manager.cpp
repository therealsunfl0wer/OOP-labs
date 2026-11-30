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

  emit dialogsChanged();
  dialog->show();
  return dialog;
}

int Manager::dialogCount() const {
  return static_cast<int>(dialogs.size());
}

MyDialog *Manager::dialogAt(int row) const {
  if (row < 0 || static_cast<std::size_t>(row) >= dialogs.size()) {
    return nullptr;
  }
  return dialogs[row];
}

void Manager::showDialog(int row) {
  MyDialog *dialog = dialogAt(row);
  if (!dialog) {
    return;
  }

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
    emit dialogsChanged();
  }
}
