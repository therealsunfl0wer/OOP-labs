#ifndef MYDIALOG_H
#define MYDIALOG_H

#include <QDialog>
#include <QString>

class MyDialog : public QDialog {
  Q_OBJECT

public:
  explicit MyDialog(QWidget *parent = nullptr);
  ~MyDialog() override = default;

  virtual QString displayName() const = 0;
  void setPinned(bool pinned);
};

#endif // MYDIALOG_H
