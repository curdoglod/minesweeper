#include "minesweeper.h"
#include <ctime>
#include <cstdlib>
#include "cellsbutton.h"

MineSweeper::MineSweeper(QWidget *parent) : QMainWindow(parent), rows(10), cols(10), mineCount(10) {
    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);


    gridLayout = new QGridLayout(centralWidget);
    minesLabel = new QLabel(QString("Miny: %1").arg(mineCount), this);

    restartButton = new QPushButton("Restart", this);

    gridLayout->addWidget(minesLabel, 0, cols/2-1, 1, 5);
    gridLayout->addWidget(restartButton, 0, cols-2, 1, 2);

    connect(restartButton, &QPushButton::clicked, this, &MineSweeper::startNewGame);


    createBoard();
    startNewGame();
}

MineSweeper::~MineSweeper() {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            delete buttons[i][j];
        }
    }
}

void MineSweeper::createBoard() {
    buttons.resize(rows);
    board.resize(rows);
    flags.resize(rows);
    for (int i = 0; i < rows; ++i) {
        buttons[i].resize(cols);
        board[i].resize(cols);
        flags[i].resize(cols, false);
        for (int j = 0; j < cols; ++j) {
            buttons[i][j] = new CellsButton(this);
            buttons[i][j]->setFixedSize(40, 40);
            gridLayout->addWidget(buttons[i][j], i + 1, j);
            connect(buttons[i][j], &CellsButton::leftClicked, this, [this, i, j]() { leftClick(i, j); });
            connect(buttons[i][j], &CellsButton::rightClicked, this, [this, i, j]() { rightClick(i, j); });
        }
    }
}

void MineSweeper::startNewGame() {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            board[i][j] = 0;
            flags[i][j] = false;
            buttons[i][j]->setText("");
            buttons[i][j]->setEnabled(true);
        }
    }
    flagsLeft = mineCount;
    minesLabel->setText(QString("Miny: %1").arg(mineCount));
    placeMines();
    calculateNumbers();
}

void MineSweeper::placeMines() {
    srand(time(nullptr));
    int placedMines = 0;
    while (placedMines < mineCount) {
        int row = rand() % rows;
        int col = rand() % cols;
        if (board[row][col] != -1) {
            board[row][col] = -1;
            ++placedMines;
        }
    }
}

void MineSweeper::calculateNumbers() {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (board[i][j] == -1) continue;
            int mineCount = 0;
            for (int di = -1; di <= 1; ++di) {
                for (int dj = -1; dj <= 1; ++dj) {
                    if (di == 0 && dj == 0) continue;
                    int ni = i + di;
                    int nj = j + dj;
                    if (ni >= 0 && ni < rows && nj >= 0 && nj < cols && board[ni][nj] == -1) {
                        ++mineCount;
                    }
                }
            }
            board[i][j] = mineCount;
        }
    }
}


void MineSweeper::leftClick(int row, int col) {
    if(flags[row][col]) return;

    if (board[row][col] == -1) {
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                int value = board[i][j];

                if (board[i][j] == -1) {
                    buttons[i][j]->setText("X");
                }
                else if(value>0) buttons[i][j]->setText(QString::number(value));

                buttons[i][j]->setEnabled(false);
            }
        }
    } else {
        openCell(row, col);
        checkWinCondition();
    }
}

void MineSweeper::rightClick(int row, int col) {
    if (!buttons[row][col]->isEnabled() ) return;

    if (flags[row][col]) {
        buttons[row][col]->setText("");
        flags[row][col] = false;
        ++flagsLeft;
    } else if (flagsLeft!=0) {
        buttons[row][col]->setText("F");
        flags[row][col] = true;
        --flagsLeft;
    }
    minesLabel->setText(QString("Miny: %1").arg(flagsLeft));
}

void MineSweeper::openCell(int row, int col) {
    if (row < 0 || row >= rows || col < 0 || col >= cols || !buttons[row][col]->isEnabled())
    {

        return;
    }

    buttons[row][col]->setEnabled(false);
    int value = board[row][col];
    if (value > 0) {
        buttons[row][col]->setText(QString::number(value));
    } else if (value == 0) {
        for (int di = -1; di <= 1; ++di) {
            for (int dj = -1; dj <= 1; ++dj) {
                if (di != 0 || dj != 0) {
                    openCell(row + di, col + dj);
                }
            }
        }
    }
}


void MineSweeper::checkWinCondition() {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (board[i][j] != -1 && buttons[i][j]->isEnabled()) {
                return;
            }
        }
    }
    minesLabel->setText("Vyhrál!");
}

