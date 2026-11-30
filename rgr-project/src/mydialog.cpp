#include "mydialog.h"

MyDialog::MyDialog(QWidget *parent) : QDialog(parent) {
  setModal(false);
  setAttribute(Qt::WA_DeleteOnClose);
  setWindowFlag(Qt::WindowStaysOnTopHint);
}
