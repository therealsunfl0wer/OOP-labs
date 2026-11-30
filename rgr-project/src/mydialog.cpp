#include "mydialog.h"

MyDialog::MyDialog(QWidget *parent) : QDialog(parent) {
  setModal(false);
}

void MyDialog::setPinned(bool pinned) {
  if (windowFlags().testFlag(Qt::WindowStaysOnTopHint) == pinned) {
    return;
  }

  const bool wasVisible = isVisible();
  setWindowFlag(Qt::WindowStaysOnTopHint, pinned);
  if (wasVisible) {
    show();
  }
}
