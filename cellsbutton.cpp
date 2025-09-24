#include "cellsbutton.h"
#include <QMouseEvent>

CellsButton::CellsButton(QWidget *parent) : QPushButton(parent) {}

void CellsButton::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::RightButton) {
        emit rightClicked();
    } else if (event->button() == Qt::LeftButton) {
        emit leftClicked();
    } else {
        QPushButton::mousePressEvent(event);
    }
}
