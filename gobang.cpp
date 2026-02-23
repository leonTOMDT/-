#include <iostream>
#include <vector>
#include <string>
#include <windows.h>

using namespace std;

// 棋盘大小
const int BOARD_SIZE = 15;

// 棋子类型
enum class PieceType {
    EMPTY,
    BLACK,
    WHITE
};

// 位置结构体
struct Position {
    int x;
    int y;
    Position(int x = 0, int y = 0) : x(x), y(y) {}
};

// 棋盘类
class Board {
private:
    vector<vector<PieceType>> grid;
public:
    Board() {
        // 初始化棋盘
        grid.resize(BOARD_SIZE, vector<PieceType>(BOARD_SIZE, PieceType::EMPTY));
    }
    
    // 检查位置是否合法
    bool isValidPosition(int x, int y) {
        return x >= 0 && x < BOARD_SIZE && y >= 0 && y < BOARD_SIZE;
    }
    
    // 检查位置是否为空
    bool isEmpty(int x, int y) {
        if (!isValidPosition(x, y)) return false;
        return grid[x][y] == PieceType::EMPTY;
    }
    
    // 落子
    bool placePiece(int x, int y, PieceType type) {
        if (!isEmpty(x, y)) return false;
        grid[x][y] = type;
        return true;
    }
    
    // 获取指定位置的棋子类型
    PieceType getPiece(int x, int y) {
        if (!isValidPosition(x, y)) return PieceType::EMPTY;
        return grid[x][y];
    }
    
    // 打印棋盘
    void print() {
        // 打印列坐标
        cout << "  ";
        for (int j = 0; j < BOARD_SIZE; j++) {
            cout << j % 10 << " ";
        }
        cout << endl;
        
        // 打印棋盘
        for (int i = 0; i < BOARD_SIZE; i++) {
            // 打印行坐标
            cout << i % 10 << " ";
            
            // 打印棋子
            for (int j = 0; j < BOARD_SIZE; j++) {
                switch (grid[i][j]) {
                    case PieceType::EMPTY:
                        cout << "· ";
                        break;
                    case PieceType::BLACK:
                        cout << "● ";
                        break;
                    case PieceType::WHITE:
                        cout << "○ ";
                        break;
                }
            }
            cout << endl;
        }
    }
};

// 游戏类
class Game {
private:
    Board board;
    PieceType currentPlayer;
    bool gameOver;
    PieceType winner;
public:
    Game() : currentPlayer(PieceType::BLACK), gameOver(false), winner(PieceType::EMPTY) {}
    
    // 切换玩家
    void switchPlayer() {
        currentPlayer = (currentPlayer == PieceType::BLACK) ? PieceType::WHITE : PieceType::BLACK;
    }
    
    // 获取当前玩家
    PieceType getCurrentPlayer() {
        return currentPlayer;
    }
    
    // 检查是否获胜
    bool checkWin(int x, int y, PieceType type) {
        // 检查四个方向：横、竖、左上-右下、右上-左下
        int directions[4][2] = {{0, 1}, {1, 0}, {1, 1}, {1, -1}};
        
        for (int i = 0; i < 4; i++) {
            int dx = directions[i][0];
            int dy = directions[i][1];
            int count = 1; // 当前位置已经有一个棋子
            
            // 向正方向检查
            for (int step = 1; step < 5; step++) {
                int nx = x + step * dx;
                int ny = y + step * dy;
                if (!board.isValidPosition(nx, ny) || board.getPiece(nx, ny) != type) {
                    break;
                }
                count++;
            }
            
            // 向反方向检查
            for (int step = 1; step < 5; step++) {
                int nx = x - step * dx;
                int ny = y - step * dy;
                if (!board.isValidPosition(nx, ny) || board.getPiece(nx, ny) != type) {
                    break;
                }
                count++;
            }
            
            // 如果有五个连续的棋子，返回胜利
            if (count >= 5) {
                return true;
            }
        }
        
        return false;
    }
    
    // 处理落子
    bool makeMove(int x, int y) {
        if (!board.placePiece(x, y, currentPlayer)) {
            return false;
        }
        
        // 检查是否获胜
        if (checkWin(x, y, currentPlayer)) {
            gameOver = true;
            winner = currentPlayer;
            return true;
        }
        
        // 检查是否平局
        bool isDraw = true;
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (board.getPiece(i, j) == PieceType::EMPTY) {
                    isDraw = false;
                    break;
                }
            }
            if (!isDraw) break;
        }
        
        if (isDraw) {
            gameOver = true;
            return true;
        }
        
        // 切换玩家
        switchPlayer();
        return true;
    }
    
    // 游戏是否结束
    bool isGameOver() {
        return gameOver;
    }
    
    // 获取获胜者
    PieceType getWinner() {
        return winner;
    }
    
    // 打印棋盘
    void printBoard() {
        board.print();
    }
};

// 主函数
int main() {
        // 设置控制台输出编码为UTF-8
    SetConsoleOutputCP(CP_UTF8);
    // 设置控制台输入编码为UTF-8
    SetConsoleCP(CP_UTF8);
    
    cout << "欢迎来到五子棋游戏！" << endl;
    cout << "游戏规则：黑棋先行，率先在一条直线上连成五子者获胜。" << endl;
    cout << "输入格式：x y（例如：7 7）" << endl;
    cout << "输入-1 -1退出游戏" << endl << endl;
    
    Game game;
    
    while (!game.isGameOver()) {
        // 打印棋盘
        game.printBoard();
        
        // 显示当前玩家
        cout << "当前玩家：" << (game.getCurrentPlayer() == PieceType::BLACK ? "黑棋" : "白棋") << endl;
        
        // 获取用户输入
        int x, y;
        cout << "请输入落子位置：";
        cin >> x >> y;
        
        // 检查是否退出
        if (x == -1 && y == -1) {
            cout << "游戏已退出！" << endl;
            break;
        }
        
        // 处理落子
        if (!game.makeMove(x, y)) {
            cout << "位置无效，请重新输入！" << endl;
        }
        
        cout << endl;
    }
    
    // 游戏结束，显示结果
    if (game.isGameOver()) {
        game.printBoard();
        PieceType winner = game.getWinner();
        if (winner == PieceType::BLACK) {
            cout << "恭喜黑棋获胜！" << endl;
        } else if (winner == PieceType::WHITE) {
            cout << "恭喜白棋获胜！" << endl;
        } else {
            cout << "平局！" << endl;
        }
    }
    
    cout << "游戏结束，谢谢参与！" << endl;
    
    return 0;
}