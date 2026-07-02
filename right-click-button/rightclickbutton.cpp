#include "rightclickbutton.h"

RightClickButton::RightClickButton(QWidget *parent) : QPushButton(parent) {
}

void RightClickButton::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::RightButton && hitButton(event->position().toPoint())) {
        setDown(true);
        event->accept();
    } else QPushButton::mousePressEvent(event);
}

void RightClickButton::mouseReleaseEvent(QMouseEvent *event) {
    if (event->button() == Qt::RightButton) {
        setDown(false);
        if (hitButton(event->position().toPoint())) {
            emit rightClicked();
            event->accept();
            return;
        }
        event->ignore();
    } else QPushButton::mouseReleaseEvent(event);
}

void RightClickButton::mouseMoveEvent(QMouseEvent *event) {
    if (isDown() != hitButton(event->position().toPoint())) {
        setDown(!isDown());
        event->accept();
    } else QPushButton::mouseMoveEvent(event);
}
