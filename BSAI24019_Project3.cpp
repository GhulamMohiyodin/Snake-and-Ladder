#include<iostream>
#include<windows.h>
#include<conio.h>
#include <cmath>
#include<math.h>
#include<fstream>
using namespace std;

void getRowColbyLeftClick(int& rpos, int& cpos)
{
    HANDLE hInput = GetStdHandle(STD_INPUT_HANDLE);
    DWORD Events;
    INPUT_RECORD InputRecord;
    SetConsoleMode(hInput, ENABLE_PROCESSED_INPUT | ENABLE_MOUSE_INPUT |
        ENABLE_EXTENDED_FLAGS);
    do
    {
        ReadConsoleInput(hInput, &InputRecord, 1, &Events);
        if (InputRecord.Event.MouseEvent.dwButtonState ==

            FROM_LEFT_1ST_BUTTON_PRESSED)

        {
            cpos = InputRecord.Event.MouseEvent.dwMousePosition.X;
            rpos = InputRecord.Event.MouseEvent.dwMousePosition.Y;
            break;
        }
    } while (true);
}
void gotoRowCol(int rpos, int cpos)
{
    COORD scrn;
    HANDLE hOuput = GetStdHandle(STD_OUTPUT_HANDLE);
    scrn.X = cpos;
    scrn.Y = rpos;
    SetConsoleCursorPosition(hOuput, scrn);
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
void DrawLine(int r1, int c1, int r2, int c2, char sym = -37)
{
    int steps = max(abs(r2 - r1), abs(c2 - c1));

    for (int i = 0; i <= steps; i++)
    {
        int r = r1 + (r2 - r1) * i / steps;
        int c = c1 + (c2 - c1) * i / steps;

        gotoRowCol(r, c);
        cout << sym;
    }
}
void Line(int Pr1, int Pc1, int Pr2, int Pc2, char sym = -37)
{
    for (float alpha = 0; alpha <= 1; alpha += 0.01)
    {
        int r = Pr1 * (1 - alpha) + Pr2 * alpha;
        int c = Pc1 * (1 - alpha) + Pc2 * alpha;

        gotoRowCol(r, c);
        cout << sym;
    }
}


void PrintMsg(int r, int c, const char msg[])
{
    gotoRowCol(r, c);
    cout << msg;
}

void PrintDabba(int sr, int sc, int Br, int Bc,int c,char sym=-37)
{
    
    color(c);
    for (int i = 0; i < Br; i++)
    {
        for (int j = 0; j < Bc; j++)
        {
            gotoRowCol(sr + i, sc + j);
            cout << sym;
        }
        
    }
}

void PrintGrid()
{
    int c = 6;
    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 10; j++)
        {
            PrintDabba(i * 8, j * 8, 8, 8, c);
            if (c == 6)
                c = 7;
            else
                c = 6;
        }
        if (c == 6)
            c = 7;
        else
            c = 6;
    }
}

void GetBoxStartPosition(int num, int& sr, int& sc)
{
    int cellSize = 8;
    int row = (num - 1) / 10;
    int col = (num - 1) % 10;
    if (row % 2 == 1)
    {
        col = 9 - col;
    }
    sr = (9 - row) * cellSize;
    sc = col * cellSize;
}

void GetNumberPosition(int num, int& R, int& C)
{
    int cellHeight = 8;
    int cellWidth = 8;
    int row = (num - 1) / 10;
    int col = (num - 1) % 10;
    if (row % 2 == 1)
        col = 9 - col;
    int sr = (9 - row) * cellHeight;
    int sc = col * cellWidth;
    R = sr + cellHeight / 2;
    C = sc + cellWidth / 2;
    if (num >= 10)
        C--;

}

void PrintNumbers()
{
    int R,C;
    for (int i = 1; i <= 100; i++)
    {
        GetNumberPosition(i, R, C);
        gotoRowCol(R, C);
        cout << i;
    }
}


void ShowOne(int sr,int sc,int c,char sym=-37)
{
    color(c);
    gotoRowCol(sr+4, sc+4);
    cout << sym;
}

void ShowTwo(int sr, int sc, int c, char sym = -37)
{
    color(c);
    gotoRowCol(sr+4, sc+2);
    cout << sym;
    gotoRowCol(sr+4,sc+ 7);
    cout << sym;
}
void ShowThree(int sr, int sc, int c, char sym = -37)
{
    color(c);
    gotoRowCol(sr+2, sc+2);
    cout << sym;
    gotoRowCol(sr+4, sc+4);
    cout << sym;
    gotoRowCol(sr+6, sc+6);
    cout << sym;
}

void ShowFour(int sr, int sc, int c, char sym = -37)
{
    color(c);
    gotoRowCol(sr + 2, sc + 2);
    cout << sym;
    gotoRowCol(sr + 2, sc + 7);
    cout << sym;
    gotoRowCol(sr + 7, sc + 2);
    cout << sym;
    gotoRowCol(sr + 7, sc + 7);
    cout << sym;
}

void ShowFive(int sr, int sc, int c, char sym = -37)
{
    color(c);
    gotoRowCol(sr + 2, sc + 2);
    cout << sym;
    gotoRowCol(sr + 2, sc + 7);
    cout << sym;
    gotoRowCol(sr + 7, sc + 2);
    cout << sym;
    gotoRowCol(sr + 7, sc + 7);
    cout << sym;
    gotoRowCol(sr + 5, sc + 5);
    cout << sym;
}

void ShowSix(int sr, int sc, int c, char sym = -37)
{
    color(c);
    gotoRowCol(sr + 2, sc + 2);
    cout << sym;
    gotoRowCol(sr + 2, sc + 7);
    cout << sym;
    gotoRowCol(sr + 5, sc + 2);
    cout << sym;
    gotoRowCol(sr + 5, sc + 7);
    cout << sym;
    gotoRowCol(sr + 8, sc + 7);
    cout << sym;
    gotoRowCol(sr + 8, sc + 2);
    cout << sym;
}

int SpinDice(int sr,int sc)
{
    color(7);
    PrintDabba(sr, sc, 10, 10, 7);
    int c = 0,Num;
    while (true)
    {
        if (_kbhit()) 
            break;
        ShowOne(sr, sc, 0);
        Sleep(100);
        ShowOne(sr, sc, 7);
        c++;
        if (_kbhit()) 
            break;
        ShowTwo(sr, sc, 0);
        Sleep(100);
        ShowTwo(sr, sc, 7);
        c++;
        if (_kbhit()) 
            break;
        ShowThree(sr, sc, 0);
        Sleep(100);
        ShowThree(sr, sc, 7);
        c++;
        if (_kbhit()) 
            break;
        ShowFour(sr, sc, 0);
        Sleep(100);
        ShowFour(sr, sc, 7);
        c++;
        if (_kbhit()) 
            break;
        ShowFive(sr, sc, 0);
        Sleep(100);
        ShowFive(sr, sc, 7);
        c++;
        if (_kbhit()) 
            break;
        ShowSix(sr, sc, 0);
        Sleep(100);
        ShowSix(sr, sc, 7);
        c++;
    }
    Num = rand() % 6 + 1;
    switch (Num)
    {
    case 1:
        ShowOne(sr, sc, 0);
        return 1;
    case 2:
        ShowTwo(sr, sc, 0);
        return 2;
    case 3:
        ShowThree(sr, sc, 0);
        return 3;
    case 4:
        ShowFour(sr, sc, 0);
        return 4;
    case 5:
        ShowFive(sr, sc, 0);
        return 5;
    case 6:
        ShowSix(sr, sc, 0);
        return 6;
    }

}

void PrintGotti(int r,int c,int clrs[],int n,char sym=-37)
{
    int R=0, C=0;
    color(clrs[n]);
    switch (n)
    {
    case 0:
        R = r, C = c;
        break;
    case 1:
        R = r, C = c + 2;
        break;
    case 2:
        R = r, C = c + 4;
        break;
    case 3:
        R = r, C = c + 6;
        break;
    }
    gotoRowCol(R, C), cout << sym, gotoRowCol(R, C + 1), cout << sym;
    gotoRowCol(R + 1, C), cout << sym, gotoRowCol(R + 1, C + 1), cout << sym;
}

int RotateDice()
{
    _getch();
    int n = SpinDice(24, 95);
    _getch();
    return n;
}

void PrintGottiBox(int R, int C, int* clrs, int n,char sym=-37)
{
    color(clrs[n]);
    gotoRowCol(R, C), cout << sym, gotoRowCol(R, C + 1), cout << sym;
    gotoRowCol(R + 1, C), cout << sym, gotoRowCol(R + 1, C + 1), cout << sym;
}

void PrintWinner(int Turn,int WinC)
{

    color(96);
    int rn = 5, cn = 108;
    rn = rn + Turn * 3;
    gotoRowCol(rn, cn);
    cout << "Winner " << WinC;
}

void Shashkay(int clrs[],int NOP,char **Ns)
{
    color(96);
    for (int i = 5; i < 15; i++)
    {
        gotoRowCol(i, 83);
        cout << "                                  ";
    }
    int rn = 5;
    for (int i = 0; i < NOP; i++)
    {
        gotoRowCol(rn, 83);
        cout << Ns[i];
        rn += 3;
    }
    rn = 5;
    for (int i = 0; i < NOP; i++)
    {
        PrintGottiBox(rn, 105, clrs, i);
        rn += 3;
    }
    color(7);
    DrawLine(17, 81, 17, 116);
}

void Init(int &NOP,char** &Ns,int &Turn,int* &Positions,int* &clrs,bool* &Winner,int &WinC)
{
    color(7);
    DrawLine(0, 81, 78, 81);
    DrawLine(3, 81, 3, 116);
    PrintMsg(1, 93, "Display Screen");
    do
    {
        PrintMsg(5, 83,"Enter the number of Players");        
        PrintMsg(6,83, "(2 or 3 or 4) : ");
        cin >> NOP;
    } while (NOP != 2 and NOP != 3 and NOP != 4);
    Winner = new bool[NOP];
    WinC = 0;
    for (int i = 0; i < NOP; i++)
        Winner[i] = false;
    Ns = new char*[NOP];
    for (int i = 0; i < NOP; i++)
    {
        Ns[i] = new char[20];
    }
    Positions = new int[NOP];
    for (int i = 0; i < NOP; i++)
    {
        Positions[i] = 0;
    }
    int rn = 7;
    for (int i = 0; i < NOP; i++)
    {
        PrintMsg(rn++, 83,"Enter the name of player "),cout << i + 1 << " : ";
        cin >> Ns[i];
    }
    int c = 2;
    clrs = new int[4];
    for (int i = 0; i < 4; i++)
        clrs[i] = c++;
    Turn = rand() % NOP;
    Shashkay(clrs, NOP, Ns);
}

void DisplayTurnMsg(int r, int c,char** Ns,int Turn)
{
    color(7);
    gotoRowCol(r, c);
    cout << "                    ";
    gotoRowCol(r, c);
    cout << "It's your turn " << Ns[Turn];
    PrintMsg(r + 1, c, "Press space Key to start and stop");
    PrintMsg(r+2,c,"spinning Dice.");
}

void AlternateTurn(int& Turn,int NOP)
{
    Turn = (Turn + 1) % NOP;
}

void DisplayDiceNumber(int r, int c, int n,bool erase)
{
    color(7);
    gotoRowCol(r, c);
    if (erase)
    {
        cout << "        ";
        return;
    }
    cout << n;
}

void ErasePrevGotti(int* Positions, int Turn, int& sum, int NOP, int* clrs)
{
    int r, c, num;
    num = Positions[Turn];
    int clr = (Positions[Turn] % 2) ? 7 : 6;
    if (Positions[Turn] + sum > 100)
    {
        sum = 0;
        return;
    }
    Positions[Turn] += sum;
    sum = Positions[Turn];

    if (num > 100 or num < 1)
        return;
    GetBoxStartPosition(num, r, c);

    PrintDabba(r, c, 8, 8, clr);
    GetNumberPosition(num, r, c);
    gotoRowCol(r, c);
    color(96);
    cout << num;

    for (int i = 0; i < NOP; i++)
    {
        if (Positions[i] == num)
        {
            GetBoxStartPosition(num, r, c);
            PrintGotti(r, c, clrs, i);
        }
    }

}

void LoadSnL(int** &Ladder,int &NOL,const char fname[])
{
    ifstream Rdr(fname);
    if (!Rdr)
    {
        cout << "File not found!\n";
        return;
    }
    Rdr >> NOL;
    Ladder = new int*[2];
    for (int i = 0; i < 2; i++)
        Ladder[i] = new int[NOL];
    for (int i = 0; i < NOL; i++)
    {
        Rdr >> Ladder[0][i]; 
        Rdr >> Ladder[1][i];
    }
}

void SnLCheck(int **Snake,int *Positions,int Turn,int &sum,int NOS)
{
    for (int i = 0; i < NOS; i++)
    {
        if (Positions[Turn] + sum == Snake[0][i])
        {
            sum = Snake[1][i] - Positions[Turn];
            return;
        }
    }
}


void DrawLadders(int **Ladder,int NOL)
{
    color(9);
    int r1, c1,r2,c2;
    for (int i = 0; i < NOL; i++)
    {
        GetBoxStartPosition(Ladder[0][i], r1, c1);
        GetBoxStartPosition(Ladder[1][i], r2, c2);
        Line(r1 + 6, c1 + 2, r2 + 6, c2 + 2);
        Line(r1 + 6, c1 + 4, r2 + 6, c2 + 4);
    }

}

void DrawSnakes(int** Snake, int NOL)
{
    color(11);
    int r1, c1, r2, c2;
    for (int i = 0; i < NOL; i++)
    {
        GetBoxStartPosition(Snake[0][i], r1, c1);
        GetBoxStartPosition(Snake[1][i], r2, c2);
        Line(r1 + 6, c1 + 2, r2 + 6, c2 + 2);
    }

}

void ClearAll(char**& Ns, int*& Positions, int*& clrs,bool*& Winner, int NOP,int**& Ladder, int**& Snake)
{
    for (int i = 0; i < NOP; i++)
    {
        delete[] Ns[i];
    }
    delete[] Ns;
    Ns = nullptr;
    delete[] Positions;
    Positions = nullptr;
    delete[] clrs;
    clrs = nullptr;
    delete[] Winner;
    Winner = nullptr;
    for (int i = 0; i < 2; i++)
    {
        delete[] Ladder[i];
    }
    delete[] Ladder;
    Ladder = nullptr;
    for (int i = 0; i < 2; i++)
    {
        delete[] Snake[i];
    }
    delete[] Snake;
    Snake = nullptr;
}

void LoadGame(int &NOP,char** &Ns,int &Turn,int* &Positions,int* &clrs,bool* &Winner,int &WinC)
{
    ifstream Rdr("Input.txt");
    if (!Rdr)
    {
        cout << "File Not Found...";
        return;
    }
    color(7);
    DrawLine(0, 81, 78, 81);
    DrawLine(3, 81, 3, 116);
    PrintMsg(1, 93, "Display Screen");
    cin >> NOP;
    
    Winner = new bool[NOP];
    WinC = 0;
    for (int i = 0; i < NOP; i++)
        Rdr >> Winner[i];
    Ns = new char* [NOP];
    for (int i = 0; i < NOP; i++)
    {
        Rdr >> Ns[i];
    }
    Positions = new int[NOP];
    for (int i = 0; i < NOP; i++)
    {
        Rdr >> Positions[i];
    }
    int rn = 7;
    for (int i = 0; i < NOP; i++)
    {
        
        Rdr >> Ns[i];
    }
    int c = 2;
    clrs = new int[4];
    for (int i = 0; i < 4; i++)
        clrs[i] = c++;
    Rdr >> Turn;
    Shashkay(clrs, NOP, Ns);
}

int main()
{
    srand(time(0));
    int NOL,NOS,NOP,Turn,*Positions,sum=0,n,col=105,*clrs,R,C,**Ladder,**Snake,WinC,GC;
    char** Ns=nullptr;
    bool* Winner;
    cout << "Do you want to start:" << endl;
    cout << "1. New Game\n2. Old Game\n";
    cin >> GC;
    PrintGrid();
    color(96);
    PrintNumbers();
    color(7);
    if (GC == 1)
        Init(NOP, Ns, Turn, Positions, clrs, Winner, WinC);
    else
        LoadGame(NOP, Ns, Turn, Positions, clrs, Winner, WinC);
    
    LoadSnL(Ladder, NOL, "LadderInputs.txt");
    LoadSnL(Snake, NOS, "SnakeInputs.txt");
    while (WinC<NOP-1)
    {
        DrawLadders(Ladder, NOL);
        DrawSnakes(Snake, NOS);
        if (!Winner[Turn])
        {
            sum = 0, col = 105;
            DisplayTurnMsg(19, 83, Ns, Turn);
            DisplayDiceNumber(19, col, 0, true);
            do
            {
                if (sum == 18)
                {
                    sum = 0;
                    break;
                }
                n = RotateDice();
                DisplayDiceNumber(19, col, n, false);
                sum += n, col += 2;
            } while (sum % 6 == 0);
            SnLCheck(Snake, Positions, Turn, sum, NOS);
            SnLCheck(Ladder, Positions, Turn, sum, NOL);
            ErasePrevGotti(Positions, Turn, sum, NOP, clrs);
            GetBoxStartPosition(sum, R, C);
            PrintGotti(R, C, clrs, Turn);
            if (Positions[Turn] == 100)
            {
                Winner[Turn] = true;
                WinC++;
                PrintWinner(Turn,WinC);
            }
        }
        AlternateTurn(Turn,NOP);
    }
    ClearAll(Ns, Positions,clrs,Winner,NOP,Ladder,Snake);
    hideConsoleCursor();
    _getch();
    return 0;
}

