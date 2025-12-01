#include <iostream>
#include <windows.h>
#include <conio.h>
#include <cmath>
#include <iomanip>
#include <ctime>
using namespace std;

int player_positions[2] = { 0, 0 }; 
int sixes[2] = { 0, 0 }; 
int players = 2; 

void gotoRowCol(int rpos, int cpos)
{
    COORD scrn;
    HANDLE hOutput = GetStdHandle(STD_OUTPUT_HANDLE);
    scrn.X = (SHORT)cpos;
    scrn.Y = (SHORT)rpos;
    SetConsoleCursorPosition(hOutput, scrn);
}

void color(int k)
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, k);
}

void hideConsoleCursor()
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hConsole, &cursorInfo);
    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(hConsole, &cursorInfo);
}

void drawLine(int p1r, int p1c, int p2r, int p2c, double alpha, char sym)
{
    for (double a = 0; a <= 1; a += alpha)
    {
        int prow = round((1 - a) * p1r + a * p2r);
        int pcol = round((1 - a) * p1c + a * p2c);

        gotoRowCol(prow, pcol);
        cout << sym;
    }
}

void print_IN_Middle_Box(int r, int c, int brow, int bcol, int num)
{
    gotoRowCol(r * brow + brow / 2, c * bcol + bcol / 2 - 1);
    cout << num;
}

void convert_1D_to2D(int N, int& r, int& c)
{
    N -= 1;
    r = 10 - 1 - N / 10;
    if (r % 2 == 1)
    {
        c = N % 10;
    }
    else
    {
        c = 10 - 1 - N % 10;
    }
}

void printNum(int N, int b_row, int b_col)
{
    int r, c;
    convert_1D_to2D(N, r, c);
    print_IN_Middle_Box(r, c, b_row, b_col, N);
}

void drawRectangle(int rp, int cp, int row, int col)
{
    char sym = -37;
    for (int r = 0; r < row; r++)
    {
        for (int c = 0; c < col; c++)
        {
            if (r == 0 || c == 0 || r == row - 1 || c == col - 1)
            {
                gotoRowCol(rp + r, cp + c);
                cout << sym;
            }
        }
    }
}

void PrintSnake(int r1, int c1, int r2, int c2, int Amp, int W, char sym)
{
    for (int theta = 0; theta < 360 * W; theta++)
    {
        double t = (double)theta / (360.0 * W);
        double rads = theta * 3.14159 / 180.0;

        double r = r1 + t * (r2 - r1);
        double c = c1 + t * (c2 - c1);

        int sr = (int)(r - Amp * sin(rads));
        int sc = (int)(c);

        gotoRowCol(sr, sc);
        cout << sym;
    }

}

void drawLadders()
{
    char sym = -37;
    double alpha = 0.01;

    color(3);
    drawLine(15, 37, 42, 57, alpha, sym);
    drawLine(10, 40, 37, 61, alpha, sym);

    drawLine(32, 57, 37, 53, alpha, sym);
    drawLine(29, 47, 26, 52, alpha, sym);
    drawLine(20, 40, 17, 46, alpha, sym);

    drawLine(51, 36, 69, 50, alpha, sym);
    drawLine(46, 40, 64, 54, alpha, sym);

    drawLine(56, 40, 52, 44, alpha, sym);
    drawLine(64, 45, 60, 49, alpha, sym);

    drawLine(20, 22, 46, 1, alpha, sym);
    drawLine(24, 26, 52, 5, alpha, sym);

    drawLine(42, 6, 46, 11, alpha, sym);
    drawLine(34, 16, 31, 12, alpha, sym);
}

void drawSnakes()
{
    char sym = -37;

    color(4);
    PrintSnake(51, 22, 83, 44, 3, 2, sym);

    PrintSnake(6, 25, 29, 37, 3, 2, sym);

    PrintSnake(60, 8, 65, 4, 3, 2, sym);

    PrintSnake(69, 22, 83, 11, 3, 2, sym);

    color(7);
}

void drawGAMENAME()
{
    char sym = -37;
    double alpha = 0.01;
    color(1);
    drawLine(2, 71, 2, 112, alpha, sym);
    drawLine(2, 71, 8, 71, alpha, sym);
    drawLine(2, 112, 8, 112, alpha, sym);
    drawLine(8, 71, 8, 112, alpha, sym);

    color(2);
    gotoRowCol(5, 73);
    cout << "  (-_-) SNAKES and LADDERS (-_-)  ";

    color(7);
}

void drawDice_AND_Press_button()
{
    char sym = -37;
    double alpha = 0.01;

    color(2);
    drawLine(16, 73, 16, 102, alpha, sym);
    drawLine(16, 73, 27, 73, alpha, sym);
    drawLine(27, 73, 27, 102, alpha, sym);
    drawLine(16, 102, 27, 102, alpha, sym);
    drawLine(16, 88, 27, 88, alpha, sym);

    color(4);
    gotoRowCol(18, 103);
    cout << "<- Press SPACE";
    gotoRowCol(20, 103);
    cout << "<- Stop dice";

    color(7);
}

void drawBoard(int b_row, int b_col)
{
    for (int r = 0; r < 10; r++)
    {
        for (int c = 0; c < 10; c++)
        {
            drawRectangle(r * b_row, c * b_col, b_row, b_col);
        }
    }

    for (int N = 1; N <= 100; N++)
    {
        printNum(N, b_row, b_col);
    }
    drawLadders();
    drawSnakes();
    drawGAMENAME();
    drawDice_AND_Press_button();

    color(7);
}

int diceRoll()
{
    return (rand() % 6) + 1;
}

void drawDice(int row, int col, int number)
{
    for (int i = 0; i < 5; i++)
    {
        gotoRowCol(row + i, col);
        cout << "     ";
    }

    gotoRowCol(row, col);
    cout << "-----";
    color(3);
    for (int i = 1; i <= 3; i++)
    {
        gotoRowCol(row + i, col);
        cout << "|   |";
    }
    gotoRowCol(row + 4, col);
    cout << "-----";

    if (number == 1 || number == 3 || number == 5)
    {
        gotoRowCol(row + 2, col + 2);
        cout << ".";
    }

    if (number >= 2)
    {
        gotoRowCol(row + 1, col + 1);
        cout << ".";
        gotoRowCol(row + 3, col + 3);
        cout << ".";
    }

    if (number >= 4)
    {
        gotoRowCol(row + 3, col + 1);
        cout << ".";
        gotoRowCol(row + 1, col + 3);
        cout << ".";
    }

    if (number == 6)
    {
        gotoRowCol(row + 2, col + 1);
        cout << ".";
        gotoRowCol(row + 2, col + 3);
        cout << ".";
    }

    color(7);
}

void remgotti_user(int gotp, int b_row, int b_col)
{
    if (gotp <= 0)
    {
        return;
    }
    int r, c;
    convert_1D_to2D(gotp, r, c);
    int scr_r = r * b_row + b_row / 2;
    int scr_c = c * b_col + b_col / 2 - 1;
    gotoRowCol(scr_r, scr_c);
    cout << "   ";
}

void drawgotti_user(int pos, int playerNum, int b_row, int b_col)
{
    if (pos <= 0)
    {
        return;
    }

    int r, c;
    convert_1D_to2D(pos, r, c);
    int scr_r = r * b_row + b_row / 2;
    int scr_c = c * b_col + b_col / 2 - 1;

    if (playerNum == 0)
    {
        color(10);
        gotoRowCol(scr_r, scr_c);
        cout << "A";
    }
    else
    {
        color(12);
        gotoRowCol(scr_r, scr_c);
        cout << "B";
    }
    color(7);
}

void designdice_user(int& result, int diceRow, int diceCol)
{
    while (true)
    {
        if (_kbhit())
        {
            int ch = _getch();
            if (ch == ' ')
            {
                break;
            }
        }
    }

    int current = 1;
    while (true)
    {
        current = diceRoll();
        drawDice(diceRow, diceCol, current);
        Sleep(90);

        if (_kbhit())
        {
            int ch = _getch();
            if (ch == ' ')
            {
                result = current;
                drawDice(diceRow, diceCol, result);
                return;
            }
        }
    }
}

int laddersArr[2][2] = { {11, 55}, {21, 75} };
int snakesArr[2][2] = { {94, 58}, {70, 26} };

int main()
{
    int time = 0;
    srand(time);
    hideConsoleCursor();

    int row = 47;
    int col = 110;
    int board_row = row / 5;
    int board_col = col / 15;

   

    int players = 2;
    char names[2][30];
    for (int i = 0; i < players; i++)
    {
        gotoRowCol(0, 0);
        cout << "Enter name for Player " << i + 1 << ": ";
        cin >> names[i];
    }

    system("cls");
    drawBoard(board_row, board_col);

    int pp[2] = { 0, 0 };
    int intsixes[2] = { 0, 0 };

    int diceRow = 18;
    int diceCol = 80;
    int presentpl = 0;

    while (true)
    {
        gotoRowCol(5, 120);
        cout << "                                         ";
        gotoRowCol(5, 120);
        cout << names[presentpl] << "'s turn. (Press SPACE to roll)";

        int ans = 0;
        designdice_user(ans, diceRow, diceCol);

        gotoRowCol(10, 120);
        cout << "Result: " << ans << "   ";

        bool cancelation = false;
        if (ans == 6)
        {
            intsixes[presentpl]++;
            if (intsixes[presentpl] == 3)
            {
                gotoRowCol(6, 120);
                cout << names[presentpl] << " got 3 sixes -> token reset!" << "        ";
                remgotti_user(pp[presentpl], board_row, board_col);
                pp[presentpl] = 0;
                intsixes[presentpl] = 0;
                cancelation = true;
                gotoRowCol(6, 120);
                cout << "                                         ";
            }
        }
        else
        {
            intsixes[presentpl] = 0;
        }

        int m = 0;
        if (!cancelation)
        {
            m += ans;
        }

        if (ans == 6 && !cancelation)
        {
            gotoRowCol(8, 120);
            cout << "Extra Turn for " << names[presentpl] << "         ";

            bool innerCancel = cancelation;
            while (!innerCancel && ans == 6)
            {
                gotoRowCol(5, 120);
                cout << names[presentpl] << "'s extra roll (SPACE)...            ";
                designdice_user(ans, diceRow, diceCol);
                gotoRowCol(10, 120);
                cout << "Result: " << ans << "   ";

                if (ans == 6)
                {
                    intsixes[presentpl]++;
                    if (intsixes[presentpl] == 3)
                    {
                        gotoRowCol(6, 120);
                        cout << names[presentpl] << " got 3 sixes -> token reset!" << "        ";
                        remgotti_user(pp[presentpl], board_row, board_col);
                        pp[presentpl] = 0;
                        intsixes[presentpl] = 0;
                        innerCancel = true;
                        cancelation = true;
                        gotoRowCol(6, 120);
                        cout << "                                         ";
                        break;
                    }
                }
                else
                {
                    intsixes[presentpl] = 0;
                }

                if (!innerCancel)
                {
                    m += ans;
                }

                if (ans != 6)
                {
                    break;
                }
            }
            gotoRowCol(8, 120);
            cout << "                                         ";
        }

        if (!cancelation)
        {
            remgotti_user(pp[presentpl], board_row, board_col);

            pp[presentpl] += m;
            if (pp[presentpl] > 100)
            {
                pp[presentpl] = 100;
            }

            for (int j = 0; j < 2; j++)
            {
                if (pp[presentpl] == laddersArr[j][0])
                {
                    pp[presentpl] = laddersArr[j][1];
                }
                if (pp[presentpl] == snakesArr[j][0])
                {
                    pp[presentpl] = snakesArr[j][1];
                }
            }

            drawgotti_user(pp[presentpl], presentpl, board_row, board_col);

            if (pp[presentpl] >= 100)
            {
                gotoRowCol(7, 120);
                cout << names[presentpl] << " wins the game! Congratulations!    ";
                color(10);
                gotoRowCol(9, 120);
                cout << "Press any key to exit...";
                _getch();
                return 0;
            }
        }

        presentpl = (presentpl + 1) % players;
        Sleep(150);
    }

    return 0;
}
