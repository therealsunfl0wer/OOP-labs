#include "manager.h"
#include "notedialog.h"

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

qsizetype Manager::dialogCount() const { return dialogs.size(); }

MyDialog *Manager::dialogAt(int row) const {
  if (row < 0 || row >= dialogs.size()) {
    return nullptr;
  }
  return dialogs.at(row);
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
  if (dialogs.removeOne(dialog)) {
    dialog->deleteLater();
    emit dialogsChanged();
  }
}
