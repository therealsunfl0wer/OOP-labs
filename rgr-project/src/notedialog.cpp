#include "notedialog.h"
#include <QCheckBox>
#include <QVBoxLayout>

NoteDialog::NoteDialog(const QString &name, QWidget *parent)
    : MyDialog(parent), textField(new QTextEdit(this)) {
  setWindowTitle(name);
  setMinimumSize(240, 180);
  textField->setPlaceholderText("Введіть текст нотатки...");

  QCheckBox *pinCheckBox = new QCheckBox("Закріпити поверх інших вікон", this);
  QVBoxLayout *layout = new QVBoxLayout(this);
  layout->addWidget(pinCheckBox);
  layout->addWidget(textField);
  connect(pinCheckBox, &QCheckBox::toggled, this, &MyDialog::setPinned);
}

QString NoteDialog::displayName() const { return windowTitle(); }