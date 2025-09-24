#ifndef MINESWEEPER_H
#define MINESWEEPER_H

#include <QMainWindow>
#include <QPushButton>
#include <QGridLayout>
#include <QLabel>
#include <vector>

class CellsButton;

class MineSweeper : public QMainWindow {
    Q_OBJECT

public:
    MineSweeper(QWidget *parent = nullptr);
    ~MineSweeper();

private slots:
    void leftClick(int row, int col);
    void rightClick(int row, int col);
    void startNewGame();

private:
    void createBoard();
    void placeMines();
    void calculateNumbers();
    void openCell(int row, int col);
    void checkWinCondition();

    QWidget *centralWidget;
    QGridLayout *gridLayout;
    QLabel *minesLabel;
    QPushButton *restartButton;
    std::vector<std::vector<CellsButton*>> buttons;
    std::vector<std::vector<int>> board; // -1 pro miny, 0 prazdne
    std::vector<std::vector<bool>> flags;
    int rows;
    int cols;
    int mineCount;
    int flagsLeft;
};

#endif // MINESWEEPER_H
