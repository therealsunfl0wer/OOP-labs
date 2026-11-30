#include "notedialog.h"
#include <QVBoxLayout>

NoteDialog::NoteDialog(const QString &name, QWidget *parent)
    : MyDialog(parent), textField(new QTextEdit(this)) {
  setWindowTitle(name);
  setMinimumSize(240, 180);
  textField->setPlaceholderText("Введіть текст нотатки...");

  QVBoxLayout *layout = new QVBoxLayout(this);
  layout->addWidget(textField);
}

QString NoteDialog::displayName() const { return windowTitle(); }