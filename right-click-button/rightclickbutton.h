#pragma once
#include <QPushButton>
#include <QMouseEvent>

class RightClickButton : public QPushButton {
    Q_OBJECT

public:
    explicit RightClickButton(QWidget *parent = nullptr);

signals:
    void rightClicked();

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
};
