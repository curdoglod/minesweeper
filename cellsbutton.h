#ifndef CELLSBUTTON_H
#define CELLSBUTTON_H

#include <QPushButton>

class CellsButton : public QPushButton {
    Q_OBJECT

public:
    CellsButton(QWidget *parent = nullptr);

signals:
    void leftClicked();
    void rightClicked();

protected:
    void mousePressEvent(QMouseEvent *event) override;
};

#endif // CELLSBUTTON_H
