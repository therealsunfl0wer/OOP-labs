#ifndef NOTEDIALOG_H
#define NOTEDIALOG_H

#include "mydialog.h"
#include <QTextEdit>

class NoteDialog : public MyDialog {
  Q_OBJECT

private:
  QTextEdit *textField;

public:
  explicit NoteDialog(const QString &name, QWidget *parent = nullptr);
  QString displayName() const override;
};

#endif // NOTEDIALOG_H
