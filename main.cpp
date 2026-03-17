#include <raylib.h>
#include <iostream>

using namespace std;

enum Block
{
    BarBlock,
    BoxBlock,
    TBlock,
    LBlock,
    JBlock,
    ZBlock,
    SBlock
};
enum Orientation
{
    Up,
    Right,
    Down,
    Left
};

const int BOARD_WIDTH = 300;
const int BOARD_HEIGHT = 600;
const int ROWS = 20;
const int COLS = 10;
const int CELL_WIDTH = BOARD_WIDTH / COLS;
const int CELL_HEIGHT = BOARD_HEIGHT / ROWS;

const int INFO_AREA_WIDTH = 250;
const int INFO_AREA_HEIGHT = BOARD_HEIGHT;

const Color WINDOW_BG_COLOR = WHITE;
const Color GRID_LINE_COLOR = LIGHTGRAY;
const Color LOCKED_CELL_COLOR = DARKGRAY;
const Color INFO_COLOR = BLACK;
const Color GAME_OVER_COLOR = GREEN;

struct ActiveBlock
{
    Block block;
    Orientation orientation;
    int x;
    int y;
    Color color;
};

int cellInfo[ROWS][COLS];
int score = 0;
int level = score / 100 + 1;
bool gameOver = false;

void init();
void initCells();

void spawnBlock(ActiveBlock &activeBlock);
int findMiddle(Block block, Orientation Orientation);

Block chooseRandomBlock();
Orientation chooseRandomOrientation();

void drawGrid();

void playGame(ActiveBlock &activeBlock);

void drawActiveBlock(ActiveBlock activeBlock);
void drawBarBlock(ActiveBlock activeBlock);
void drawBoxBlock(ActiveBlock activeBlock);
void drawTBlock(ActiveBlock activeBlock);
void drawLBlock(ActiveBlock activeBlock);
void drawJBlock(ActiveBlock activeBlock);
void drawZBlock(ActiveBlock activeBlock);
void drawSBlock(ActiveBlock activeBlock);

bool canBlockGoDown(ActiveBlock activeBlock);
bool canBarGoDown(ActiveBlock activeBlock);
bool canBoxGoDown(ActiveBlock activeBlock);
bool canTGoDown(ActiveBlock activeBlock);
bool canLGoDown(ActiveBlock activeBlock);
bool canJGoDown(ActiveBlock activeBlock);
bool canZGoDown(ActiveBlock activeBlock);
bool canSGoDown(ActiveBlock activeBlock);

void lockActiveBlock(ActiveBlock activeBlock);
void lockBarBlock(ActiveBlock activeBlock);
void lockBoxBlock(ActiveBlock activeBlock);
void lockTBlock(ActiveBlock activeBlock);
void lockLBlock(ActiveBlock activeBlock);
void lockJBlock(ActiveBlock activeBlock);
void lockZBlock(ActiveBlock activeBlock);
void lockSBlock(ActiveBlock activeBlock);

void drawLockedCells();

bool canBlockGoLeft(ActiveBlock activeBlock);
bool canBarGoLeft(ActiveBlock activeBlock);
bool canBoxGoLeft(ActiveBlock activeBlock);
bool canTGoLeft(ActiveBlock actuveBlock);
bool canLGoLeft(ActiveBlock activeBlock);
bool canJGoLeft(ActiveBlock activeBlock);
bool canZGoLeft(ActiveBlock actuveBlock);
bool canSGoLeft(ActiveBlock activeBlock);

bool canBlockGoRight(ActiveBlock activeBlock);
bool canBarGoRight(ActiveBlock activeBlock);
bool canBoxGoRight(ActiveBlock activeBlock);
bool canTGoRight(ActiveBlock activeBlock);
bool canLGoRight(ActiveBlock activeBlock);
bool canJGoRight(ActiveBlock activeBlock);
bool canZGoRight(ActiveBlock activeBlock);
bool canSGoRight(ActiveBlock activeBlock);

bool canBlockRotate(ActiveBlock activeBlock);
bool canBarRotate(ActiveBlock activeBlock);
bool canBoxRotate(ActiveBlock acitveBlock);
bool canTRotate(ActiveBlock activeBlock);
bool canLRotate(ActiveBlock activeBlock);
bool canJRotate(ActiveBlock activeBlock);
bool canZRotate(ActiveBlock activeBlock);
bool canSRotate(ActiveBlock activeBlock);

bool isGameOver();

void rotateBlock(ActiveBlock &activeBlock);

void drawInfoArea();
void drawScore();
void clearLines();

int main()
{
    init();
    initCells();
    ActiveBlock activeBlock;
    spawnBlock(activeBlock);
    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(WINDOW_BG_COLOR);
        playGame(activeBlock);
        drawGrid();
        EndDrawing();
    }
    CloseWindow();
    return 0;
}

void init()
{
    InitWindow(BOARD_WIDTH + INFO_AREA_WIDTH, BOARD_HEIGHT, "TETRIS");
    SetTargetFPS(60);
}

void initCells()
{
    for (int row = 0; row < ROWS; row++)
    {
        for (int col = 0; col < COLS; col++)
        {
            cellInfo[row][col] = 0;
        }
    }
}

void spawnBlock(ActiveBlock &activeBlock)
{
    activeBlock.block = chooseRandomBlock();
    activeBlock.orientation = chooseRandomOrientation();
    activeBlock.x = findMiddle(activeBlock.block, activeBlock.orientation);
    activeBlock.y = 0;
    activeBlock.color = GetRandomValue(0, 1) == 0 ? RED : MAGENTA;

    if (isGameOver())
    {
        gameOver = true;
    }
}

int findMiddle(Block block, Orientation orientation)
{
    switch (block)
    {
    case BarBlock:
        if (orientation == Up || orientation == Down)
        {
            return COLS / 2;
        }
        else
        {
            return (COLS / 2) - 2;
        }
        break;
    case BoxBlock:
        return (COLS / 2) - 1;
        break;
    case TBlock:
        if (orientation == Right || orientation == Left)
        {
            return (COLS / 2) - 1;
        }
        else if (orientation == Up || orientation == Down)
        {
            return (COLS / 2) - 2;
        }
        break;
    case LBlock:
        return (COLS / 2) - 1;
        break;
    case JBlock:
        return (COLS / 2) - 1;
        break;
    case ZBlock:
        return (COLS / 2) - 1;
        break;
    case SBlock:
        return (COLS / 2) - 1;
        break;
    default:
        return (COLS / 2);
        break;
    }
}

Block chooseRandomBlock()
{
    return Block(GetRandomValue(BarBlock, SBlock));
}

Orientation chooseRandomOrientation()
{
    return Orientation(GetRandomValue(Up, Left));
}

void drawGrid()
{
    int verticalLineStart = 0;
    int horizontalLineStart = 0;

    for (int row = 0; row <= ROWS; row++)
    {
        DrawLine(horizontalLineStart, row * CELL_HEIGHT, BOARD_WIDTH, row * CELL_HEIGHT, GRID_LINE_COLOR);
    }

    for (int col = 0; col <= COLS; col++)
    {
        DrawLine(col * CELL_WIDTH, verticalLineStart, col * CELL_WIDTH, BOARD_HEIGHT, GRID_LINE_COLOR);
    }
}

void playGame(ActiveBlock &activeBlock)
{
    drawActiveBlock(activeBlock);
    drawLockedCells();
    drawInfoArea();
    drawScore();

    if (gameOver)
    {
        DrawText("GAME OVER", BOARD_WIDTH / 6, BOARD_WIDTH / 2, 40, GAME_OVER_COLOR);
        return;
    }

    int speedTier = score / 400;
    float gameSpeed = 0.5f / (1.0f + speedTier * 0.15f);
    if (gameSpeed < 0.15f)
    {
        gameSpeed = 0.15f;
    }
    static float fallDelay = 0;
    fallDelay += GetFrameTime();

    if (fallDelay > gameSpeed)
    {
        if (canBlockGoDown(activeBlock))
        {
            activeBlock.y++;
            fallDelay = 0;
        }
        else
        {
            lockActiveBlock(activeBlock);
            spawnBlock(activeBlock);
        }
    }

    if (IsKeyPressed(KEY_LEFT))
    {
        if (canBlockGoLeft(activeBlock))
            activeBlock.x--;
    }

    if (IsKeyPressed(KEY_RIGHT))
    {
        if (canBlockGoRight(activeBlock))
            activeBlock.x++;
    }

    if (IsKeyPressed(KEY_UP))
    {
        if (canBlockRotate(activeBlock))
        {
            rotateBlock(activeBlock);
        }
    }

    if (IsKeyPressed(KEY_SPACE))
    {
        while (canBlockGoDown(activeBlock))
        {
            activeBlock.y++;
        }
    }
}

void drawActiveBlock(ActiveBlock activeBlock)
{
    switch (activeBlock.block)
    {
    case BarBlock:
        drawBarBlock(activeBlock);
        break;
    case BoxBlock:
        drawBoxBlock(activeBlock);
        break;
    case TBlock:
        drawTBlock(activeBlock);
        break;
    case LBlock:
        drawLBlock(activeBlock);
        break;
    case JBlock:
        drawJBlock(activeBlock);
        break;
    case ZBlock:
        drawZBlock(activeBlock);
        break;
    case SBlock:
        drawSBlock(activeBlock);
        break;
    }
}

void drawBarBlock(ActiveBlock activeBlock)
{
    int barCells = 4;

    if (activeBlock.orientation == Up || activeBlock.orientation == Down)
    {
        for (int y = 0; y < barCells; y++)
        {
            DrawRectangle((activeBlock.x) * CELL_WIDTH, (activeBlock.y + y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
    }
    else
    {
        for (int x = 0; x < barCells; x++)
        {
            DrawRectangle((activeBlock.x + x) * CELL_WIDTH, (activeBlock.y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
    }
}

void drawBoxBlock(ActiveBlock activeBlock)
{
    int boxCells = 2;
    for (int y = 0; y < boxCells; y++)
    {
        for (int x = 0; x < boxCells; x++)
        {
            DrawRectangle((activeBlock.x + x) * CELL_WIDTH, (activeBlock.y + y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
    }
}

void drawTBlock(ActiveBlock activeBlock)
{
    int tCells = 3;
    int tCells2 = 2;

    if (activeBlock.orientation == Up)
    {
        DrawRectangle((activeBlock.x + tCells2 - 1) * CELL_WIDTH, (activeBlock.y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        for (int x = 0; x < tCells; x++)
        {
            DrawRectangle((activeBlock.x + x) * CELL_WIDTH, (activeBlock.y + tCells2 - 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
    }
    else if (activeBlock.orientation == Down)
    {
        for (int x = 0; x < tCells; x++)
        {
            DrawRectangle((activeBlock.x + x) * CELL_WIDTH, (activeBlock.y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
        DrawRectangle((activeBlock.x + tCells2 - 1) * CELL_WIDTH, (activeBlock.y + tCells2 - 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
    }
    else if (activeBlock.orientation == Right)
    {
        for (int y = 0; y < tCells; y++)
        {
            DrawRectangle((activeBlock.x) * CELL_WIDTH, (activeBlock.y + y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
        DrawRectangle((activeBlock.x + tCells2 - 1) * CELL_WIDTH, (activeBlock.y + tCells2 - 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
    }
    else
    {
        for (int y = 0; y < tCells; y++)
        {
            DrawRectangle((activeBlock.x + tCells2 - 1) * CELL_WIDTH, (activeBlock.y + y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
        DrawRectangle((activeBlock.x) * CELL_WIDTH, (activeBlock.y + tCells2 - 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
    }
}
void drawLBlock(ActiveBlock activeBlock)
{
    int lCells = 3;
    int lCells2 = 2;

    if (activeBlock.orientation == Up)
    {
        for (int y = 0; y < lCells; y++)
        {
            DrawRectangle((activeBlock.x) * CELL_WIDTH, (activeBlock.y + y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
        DrawRectangle((activeBlock.x + lCells2 - 1) * CELL_WIDTH, (activeBlock.y + lCells2) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
    }
    else if (activeBlock.orientation == Down)
    {
        for (int y = 0; y < lCells; y++)
        {
            DrawRectangle((activeBlock.x + lCells2 - 1) * CELL_WIDTH, (activeBlock.y + y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
        DrawRectangle((activeBlock.x) * CELL_WIDTH, (activeBlock.y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
    }
    else if (activeBlock.orientation == Right)
    {
        for (int x = 0; x < lCells; x++)
        {
            DrawRectangle((activeBlock.x + x) * CELL_WIDTH, (activeBlock.y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
        DrawRectangle((activeBlock.x) * CELL_WIDTH, (activeBlock.y + lCells2 - 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
    }
    else
    {
        for (int x = 0; x < lCells; x++)
        {
            DrawRectangle((activeBlock.x + x) * CELL_WIDTH, (activeBlock.y + lCells2 - 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
        DrawRectangle((activeBlock.x + lCells2) * CELL_WIDTH, (activeBlock.y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
    }
}

void drawJBlock(ActiveBlock activeBlock)
{
    int jCells = 3;
    int jCells2 = 2;

    if (activeBlock.orientation == Up)
    {
        for (int y = 0; y < jCells; y++)
        {
            DrawRectangle((activeBlock.x + jCells2 - 1) * CELL_WIDTH, (activeBlock.y + y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
        DrawRectangle((activeBlock.x) * CELL_WIDTH, (activeBlock.y + jCells2) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
    }
    else if (activeBlock.orientation == Down)
    {
        for (int y = 0; y < jCells; y++)
        {
            DrawRectangle((activeBlock.x) * CELL_WIDTH, (activeBlock.y + y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
        DrawRectangle((activeBlock.x + jCells2 - 1) * CELL_WIDTH, (activeBlock.y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
    }
    else if (activeBlock.orientation == Right)
    {
        DrawRectangle((activeBlock.x) * CELL_WIDTH, (activeBlock.y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        for (int x = 0; x < jCells; x++)
        {
            DrawRectangle((activeBlock.x + x) * CELL_WIDTH, (activeBlock.y + jCells2 - 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
    }
    else
    {
        for (int x = 0; x < jCells; x++)
        {
            DrawRectangle((activeBlock.x + x) * CELL_WIDTH, (activeBlock.y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
        DrawRectangle((activeBlock.x + jCells2) * CELL_WIDTH, (activeBlock.y + jCells2 - 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
    }
}

void drawZBlock(ActiveBlock activeBlock)
{
    int zCells = 2;

    if (activeBlock.orientation == Up || activeBlock.orientation == Down)
    {
        for (int x = 0; x < zCells; x++)
        {
            DrawRectangle((activeBlock.x + x) * CELL_WIDTH, (activeBlock.y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
        for (int x = 0; x < zCells; x++)
        {
            DrawRectangle(((activeBlock.x + zCells - 1) + x) * CELL_WIDTH, (activeBlock.y + zCells - 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
    }
    else
    {
        for (int y = 0; y < zCells; y++)
        {
            DrawRectangle((activeBlock.x + zCells - 1) * CELL_WIDTH, (activeBlock.y + y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
        for (int y = 0; y < zCells; y++)
        {
            DrawRectangle((activeBlock.x) * CELL_WIDTH, ((activeBlock.y + zCells - 1) + y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
    }
}

void drawSBlock(ActiveBlock activeBlock)
{
    int sCells = 2;
    if (activeBlock.orientation == Up || activeBlock.orientation == Down)
    {
        for (int x = 0; x < sCells; x++)
        {
            DrawRectangle(((activeBlock.x + sCells - 1) + x) * CELL_WIDTH, (activeBlock.y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
        for (int x = 0; x < sCells; x++)
        {
            DrawRectangle((activeBlock.x + x) * CELL_WIDTH, (activeBlock.y + sCells - 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
    }
    else
    {
        for (int y = 0; y < sCells; y++)
        {
            DrawRectangle((activeBlock.x) * CELL_WIDTH, (activeBlock.y + y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
        for (int y = 0; y < sCells; y++)
        {
            DrawRectangle((activeBlock.x + sCells - 1) * CELL_WIDTH, ((activeBlock.y + sCells - 1) + y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
    }
}

bool canBlockGoDown(ActiveBlock activeBlock)
{
    switch (activeBlock.block)
    {
    case BarBlock:
        return canBarGoDown(activeBlock);
        break;
    case BoxBlock:
        return canBoxGoDown(activeBlock);
        break;
    case TBlock:
        return canTGoDown(activeBlock);
        break;
    case LBlock:
        return canLGoDown(activeBlock);
        break;
    case JBlock:
        return canJGoDown(activeBlock);
        break;
    case ZBlock:
        return canZGoDown(activeBlock);
        break;
    case SBlock:
        return canSGoDown(activeBlock);
        break;
    }
}

bool canBarGoDown(ActiveBlock activeBlock)
{
    int barCells = 4;
    if (activeBlock.orientation == Up || activeBlock.orientation == Down)
    {
        if (activeBlock.y + barCells >= ROWS)
            return false;
        if (cellInfo[activeBlock.y + barCells][activeBlock.x] == 1)
            return false;
    }
    else
    {
        if (activeBlock.y + 1 >= ROWS)
            return false;
        for (int x = 0; x < barCells; x++)
        {
            if (cellInfo[activeBlock.y + 1][activeBlock.x + x] == 1)
                return false;
        }
    }
    return true;
}

bool canBoxGoDown(ActiveBlock activeBlock)
{
    int boxCells = 2;
    if (activeBlock.y + boxCells >= ROWS)
        return false;
    for (int x = 0; x < boxCells; x++)
    {
        if (cellInfo[activeBlock.y + boxCells][activeBlock.x + x] == 1)
            return false;
    }
    return true;
}

bool canTGoDown(ActiveBlock activeBlock)
{
    int tCells = 3;
    int tCells2 = 2;

    if (activeBlock.orientation == Up)
    {
        if (activeBlock.y + tCells2 >= ROWS)
        {
            return false;
        }

        for (int x = 0; x < tCells; x++)
        {
            if (cellInfo[activeBlock.y + tCells2][activeBlock.x + x] == 1)
                return false;
        }
    }
    else if (activeBlock.orientation == Down)
    {
        if (activeBlock.y + tCells2 >= ROWS)
        {
            return false;
        }
        else if (cellInfo[activeBlock.y + tCells2 - 1][activeBlock.x] == 1)
            return false;
        else if (cellInfo[activeBlock.y + tCells2 - 1][activeBlock.x + tCells2] == 1)
            return false;
        else if (cellInfo[activeBlock.y + tCells2][activeBlock.x + tCells2 - 1] == 1)
            return false;
    }

    else if (activeBlock.orientation == Right)
    {
        if (activeBlock.y + tCells >= ROWS)
            return false;
        else if (cellInfo[activeBlock.y + tCells][activeBlock.x] == 1)
            return false;
        else if (cellInfo[activeBlock.y + tCells2][activeBlock.x + tCells2 - 1] == 1)
            return false;
    }

    else
    {
        if (activeBlock.y + tCells >= ROWS)
            return false;
        if (cellInfo[activeBlock.y + tCells][activeBlock.x + tCells2 - 1] == 1)
            return false;
        if (cellInfo[activeBlock.y + tCells2][activeBlock.x] == 1)
            return false;
    }
    return true;
}

bool canLGoDown(ActiveBlock activeBlock)
{
    int lCells = 3;
    int lCells2 = 2;

    if (activeBlock.orientation == Up)
    {
        if ((activeBlock.y + lCells) >= ROWS)
            return false;
        else if (cellInfo[activeBlock.y + lCells][activeBlock.x] == 1)
            return false;
        else if (cellInfo[activeBlock.y + lCells][activeBlock.x + lCells2 - 1] == 1)
            return false;
    }

    else if (activeBlock.orientation == Down)
    {
        if ((activeBlock.y + lCells) >= ROWS)
            return false;
        else if (cellInfo[activeBlock.y + lCells2 - 1][activeBlock.x] == 1)
            return false;
        else if (cellInfo[activeBlock.y + lCells][activeBlock.x + lCells2 - 1] == 1)
            return false;
    }

    else if (activeBlock.orientation == Right)
    {
        if (activeBlock.y + lCells2 >= ROWS)
            return false;
        else if (cellInfo[activeBlock.y + lCells2][activeBlock.x] == 1)
            return false;
        else if (cellInfo[activeBlock.y + lCells2 - 1][activeBlock.x + lCells2 - 1] == 1)
            return false;
        else if (cellInfo[activeBlock.y + lCells2 - 1][activeBlock.x + lCells2] == 1)
            return false;
    }

    else
    {
        if (activeBlock.y + lCells2 >= ROWS)
            return false;
        for (int x = 0; x < lCells; x++)
        {
            if (cellInfo[activeBlock.y + lCells2][activeBlock.x + x] == 1)
                return false;
        }
    }
    return true;
}

bool canJGoDown(ActiveBlock activeBlock)
{
    int jCells = 3;
    int jCells2 = 2;

    if (activeBlock.orientation == Up)
    {
        if (activeBlock.y + jCells >= ROWS)
            return false;
        else if (cellInfo[activeBlock.y + jCells][activeBlock.x] == 1)
            return false;
        else if (cellInfo[activeBlock.y + jCells][activeBlock.x + jCells2 - 1] == 1)
            return false;
    }

    else if (activeBlock.orientation == Down)
    {
        if (activeBlock.y + jCells >= ROWS)
            return false;
        else if (cellInfo[activeBlock.y + jCells][activeBlock.x] == 1)
            return false;
        else if (cellInfo[activeBlock.y + jCells2 - 1][activeBlock.x + jCells2 - 1] == 1)
            return false;
    }

    else if (activeBlock.orientation == Right)
    {
        if (activeBlock.y + jCells2 >= ROWS)
            return false;
        for (int x = 0; x < jCells; x++)
        {
            if (cellInfo[activeBlock.y + jCells2][activeBlock.x + x] == 1)
                return false;
        }
    }

    else
    {
        if (activeBlock.y + jCells2 >= ROWS)
            return false;
        else if (cellInfo[activeBlock.y + jCells2 - 1][activeBlock.x] == 1)
            return false;
        else if (cellInfo[activeBlock.y + jCells2 - 1][activeBlock.x + jCells2 - 1] == 1)
            return false;
        else if (cellInfo[activeBlock.y + jCells2][activeBlock.x + jCells2] == 1)
            return false;
    }
    return true;
}

bool canZGoDown(ActiveBlock activeBlock)
{

    int zCells = 2;

    if (activeBlock.orientation == Up || activeBlock.orientation == Down)
    {
        if (activeBlock.y + zCells >= ROWS)
            return false;
        if (cellInfo[activeBlock.y + zCells - 1][activeBlock.x] == 1)
            return false;
        if (cellInfo[activeBlock.y + zCells][activeBlock.x + zCells - 1] == 1)
            return false;
        if (cellInfo[activeBlock.y + zCells][activeBlock.x + zCells] == 1)
            return false;
    }
    else
    {
        if (activeBlock.y + zCells + 1 >= ROWS)
            return false;
        if (cellInfo[activeBlock.y + zCells][activeBlock.x + zCells - 1] == 1)
            return false;
        if (cellInfo[activeBlock.y + zCells + 1][activeBlock.x] == 1)
            return false;
    }
    return true;
}

bool canSGoDown(ActiveBlock activeBlock)
{
    int sCells = 2;

    if (activeBlock.orientation == Up || activeBlock.orientation == Down)
    {
        if (activeBlock.y + sCells >= ROWS)
            return false;
        if (cellInfo[activeBlock.y + sCells][activeBlock.x] == 1)
            return false;
        if (cellInfo[activeBlock.y + sCells][activeBlock.x + sCells - 1] == 1)
            return false;
        if (cellInfo[activeBlock.y + sCells - 1][activeBlock.x + sCells] == 1)
            return false;
    }
    else
    {
        if (activeBlock.y + sCells + 1 >= ROWS)
            return false;
        if (cellInfo[activeBlock.y + sCells][activeBlock.x] == 1)
            return false;
        if (cellInfo[activeBlock.y + sCells + 1][activeBlock.x + sCells - 1] == 1)
            return false;
    }
    return true;
}

void lockActiveBlock(ActiveBlock activeBlock)
{

    switch (activeBlock.block)
    {
    case BarBlock:
        lockBarBlock(activeBlock);
        break;
    case BoxBlock:
        lockBoxBlock(activeBlock);
        break;
    case TBlock:
        lockTBlock(activeBlock);
        break;
    case LBlock:
        lockLBlock(activeBlock);
        break;
    case JBlock:
        lockJBlock(activeBlock);
        break;
    case ZBlock:
        lockZBlock(activeBlock);
        break;
    case SBlock:
        lockSBlock(activeBlock);
        break;
    }
    clearLines();
}

void lockBarBlock(ActiveBlock activeBlock)
{
    int barCells = 4;
    if (activeBlock.orientation == Up || activeBlock.orientation == Down)
    {
        for (int y = 0; y < barCells; y++)
        {
            cellInfo[activeBlock.y + y][activeBlock.x] = 1;
        }
    }
    else
    {
        for (int x = 0; x < barCells; x++)
        {
            cellInfo[activeBlock.y][activeBlock.x + x] = 1;
        }
    }
}

void lockBoxBlock(ActiveBlock activeBlock)
{
    int boxCells = 2;
    for (int y = 0; y < boxCells; y++)
    {
        for (int x = 0; x < boxCells; x++)
        {
            cellInfo[activeBlock.y + y][activeBlock.x + x] = 1;
        }
    }
}

void lockTBlock(ActiveBlock activeBlock)
{
    int tCells = 3;
    int tCells2 = 2;

    if (activeBlock.orientation == Up)
    {

        cellInfo[activeBlock.y][activeBlock.x + tCells2 - 1] = 1;

        for (int x = 0; x < tCells; x++)
        {
            cellInfo[activeBlock.y + tCells2 - 1][activeBlock.x + x] = 1;
        }
    }
    else if (activeBlock.orientation == Down)
    {
        for (int x = 0; x < tCells; x++)
        {
            cellInfo[activeBlock.y][activeBlock.x + x] = 1;
        }
        cellInfo[activeBlock.y + tCells2 - 1][activeBlock.x + tCells2 - 1] = 1;
    }

    else if (activeBlock.orientation == Right)
    {
        for (int y = 0; y < tCells; y++)
        {
            cellInfo[activeBlock.y + y][activeBlock.x] = 1;
        }
        cellInfo[activeBlock.y + tCells2 - 1][activeBlock.x + tCells2 - 1] = 1;
    }
    else
    {
        for (int y = 0; y < tCells; y++)
        {
            cellInfo[activeBlock.y + y][activeBlock.x + tCells2 - 1] = 1;
        }
        cellInfo[activeBlock.y + tCells2 - 1][activeBlock.x] = 1;
    }
}

void lockLBlock(ActiveBlock activeBlock)
{
    int lCells = 3;
    int lCells2 = 2;

    if (activeBlock.orientation == Up)
    {
        for (int y = 0; y < lCells; y++)
        {
            cellInfo[activeBlock.y + y][activeBlock.x] = 1;
        }
        cellInfo[activeBlock.y + lCells2][activeBlock.x + lCells2 - 1] = 1;
    }

    else if (activeBlock.orientation == Down)
    {
        for (int y = 0; y < lCells; y++)
        {
            cellInfo[activeBlock.y + y][activeBlock.x + lCells2 - 1] = 1;
        }
        cellInfo[activeBlock.y][activeBlock.x] = 1;
    }

    else if (activeBlock.orientation == Right)
    {
        for (int x = 0; x < lCells; x++)
        {
            cellInfo[activeBlock.y][activeBlock.x + x] = 1;
        }
        cellInfo[activeBlock.y + lCells2 - 1][activeBlock.x] = 1;
    }

    else
    {
        for (int x = 0; x < lCells; x++)
        {
            cellInfo[activeBlock.y + lCells2 - 1][activeBlock.x + x] = 1;
        }
        cellInfo[activeBlock.y][activeBlock.x + lCells2] = 1;
    }
}

void lockJBlock(ActiveBlock activeBlock)
{
    int jCells = 3;
    int jCells2 = 2;

    if (activeBlock.orientation == Up)
    {
        for (int y = 0; y < jCells; y++)
        {
            cellInfo[activeBlock.y + y][activeBlock.x + jCells2 - 1] = 1;
        }
        cellInfo[activeBlock.y + jCells2][activeBlock.x] = 1;
    }

    else if (activeBlock.orientation == Down)
    {
        for (int y = 0; y < jCells; y++)
        {
            cellInfo[activeBlock.y + y][activeBlock.x] = 1;
        }
        cellInfo[activeBlock.y][activeBlock.x + jCells2 - 1] = 1;
    }

    else if (activeBlock.orientation == Right)
    {
        cellInfo[activeBlock.y][activeBlock.x] = 1;
        for (int x = 0; x < jCells; x++)
        {
            cellInfo[activeBlock.y + jCells2 - 1][activeBlock.x + x] = 1;
        }
    }

    else
    {
        cellInfo[activeBlock.y + jCells2 - 1][activeBlock.x + jCells2] = 1;
        for (int x = 0; x < jCells; x++)
        {
            cellInfo[activeBlock.y][activeBlock.x + x] = 1;
        }
    }
}

void lockZBlock(ActiveBlock activeBlock)
{
    int zCells = 2;
    if (activeBlock.orientation == Up || activeBlock.orientation == Down)
    {
        for (int x = 0; x < zCells; x++)
        {
            cellInfo[activeBlock.y][activeBlock.x + x] = 1;
        }
        for (int x = 0; x < zCells; x++)
        {
            cellInfo[activeBlock.y + zCells - 1][(activeBlock.x + zCells - 1) + x] = 1;
        }
    }
    else
    {
        for (int y = 0; y < zCells; y++)
        {
            cellInfo[activeBlock.y + y][activeBlock.x + zCells - 1] = 1;
        }
        for (int y = 0; y < zCells; y++)
        {
            cellInfo[(activeBlock.y + zCells - 1) + y][activeBlock.x] = 1;
        }
    }
}

void lockSBlock(ActiveBlock activeBlock)
{
    int sCells = 2;
    if (activeBlock.orientation == Up || activeBlock.orientation == Down)
    {
        for (int x = 0; x < sCells; x++)
        {
            cellInfo[activeBlock.y][(activeBlock.x + sCells - 1) + x] = 1;
        }
        for (int x = 0; x < sCells; x++)
        {
            cellInfo[activeBlock.y + sCells - 1][activeBlock.x + x] = 1;
        }
    }
    else
    {
        for (int y = 0; y < sCells; y++)
        {
            cellInfo[activeBlock.y + y][activeBlock.x] = 1;
        }
        for (int y = 0; y < sCells; y++)
        {
            cellInfo[(activeBlock.y + sCells - 1) + y][activeBlock.x + sCells - 1] = 1;
        }
    }
}

void drawLockedCells()
{
    for (int row = 0; row < ROWS; row++)
    {
        for (int col = 0; col < COLS; col++)
        {
            if (cellInfo[row][col] == 1)
            {
                DrawRectangle(col * CELL_WIDTH, row * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, LOCKED_CELL_COLOR);
            }
        }
    }
}

bool canBlockGoLeft(ActiveBlock activeBlock)
{
    switch (activeBlock.block)
    {
    case BarBlock:
        return canBarGoLeft(activeBlock);
        break;
    case BoxBlock:
        return canBoxGoLeft(activeBlock);
        break;
    case TBlock:
        return canTGoLeft(activeBlock);
        break;
    case LBlock:
        return canLGoLeft(activeBlock);
        break;
    case JBlock:
        return canJGoLeft(activeBlock);
        break;
    case ZBlock:
        return canZGoLeft(activeBlock);
        break;
    case SBlock:
        return canSGoLeft(activeBlock);
        break;
    }
}

bool canBarGoLeft(ActiveBlock activeBlock)
{
    int barCells = 4;
    if (activeBlock.orientation == Up || activeBlock.orientation == Down)
    {
        if (activeBlock.x - 1 < 0)
            return false;
        for (int y = 0; y < barCells; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x - 1] == 1)
                return false;
        }
    }
    else
    {
        if (activeBlock.x - 1 < 0)
            return false;
        if (cellInfo[activeBlock.y][activeBlock.x - 1] == 1)
            return false;
    }
    return true;
}

bool canBoxGoLeft(ActiveBlock activeBlock)
{
    int boxCells = 2;
    if (activeBlock.x - 1 < 0)
        return false;
    for (int y = 0; y < boxCells; y++)
    {
        if (cellInfo[activeBlock.y + y][activeBlock.x - 1] == 1)
            return false;
    }
    return true;
}

bool canTGoLeft(ActiveBlock activeBlock)
{
    int tCells = 3;
    int tCells2 = 2;

    if (activeBlock.orientation == Up)
    {
        if (activeBlock.x - 1 < 0)
            return false;
        else if (cellInfo[activeBlock.y][activeBlock.x] == 1)
            return false;
        else if (cellInfo[activeBlock.y + 1][activeBlock.x - 1] == 1)
            return false;
    }

    else if (activeBlock.orientation == Down)
    {
        if (activeBlock.x - 1 < 0)
            return false;
        else if (cellInfo[activeBlock.y][activeBlock.x - 1] == 1)
            return false;
        else if (cellInfo[activeBlock.y + tCells2 - 1][activeBlock.x] == 1)
            return false;
    }

    else if (activeBlock.orientation == Right)
    {
        if (activeBlock.x - 1 < 0)
            return false;
        for (int y = 0; y < tCells; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x - 1] == 1)
                return false;
        }
    }

    else
    {
        if (activeBlock.x - 1 < 0)
            return false;
        else if (cellInfo[activeBlock.y + tCells2 - 1][activeBlock.x - 1] == 1)
            return false;
        else if (cellInfo[activeBlock.y][activeBlock.x] == 1)
            return false;
        else if (cellInfo[activeBlock.y + tCells2][activeBlock.x] == 1)
            return false;
    }
    return true;
}

bool canLGoLeft(ActiveBlock activeBlock)
{
    int lCells = 3;
    int lCells2 = 2;

    if (activeBlock.orientation == Up)
    {
        if (activeBlock.x - 1 < 0)
            return false;
        for (int y = 0; y < lCells; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x - 1] == 1)
                return false;
        }
    }
    else if (activeBlock.orientation == Down)
    {
        if (activeBlock.x - 1 < 0)
            return false;
        else if (cellInfo[activeBlock.y][activeBlock.x - 1] == 1)
            return false;
        else if (cellInfo[activeBlock.y + lCells2 - 1][activeBlock.x] == 1)
            return false;
        else if (cellInfo[activeBlock.y + lCells2][activeBlock.x] == 1)
            return false;
    }

    else if (activeBlock.orientation == Right)
    {
        if (activeBlock.x - 1 < 0)
            return false;
        for (int y = 0; y < lCells2; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x - 1] == 1)
                return false;
        }
    }

    else
    {
        if (activeBlock.x - 1 < 0)
            return false;
        else if (cellInfo[activeBlock.y][activeBlock.x + lCells2 - 1] == 1)
            return false;
        else if (cellInfo[activeBlock.y + lCells2 - 1][activeBlock.x - 1] == 1)
            return false;
        else if (cellInfo[activeBlock.y][activeBlock.x + lCells2] == 1)
            return false;
    }
    return true;
}

bool canJGoLeft(ActiveBlock activeBlock)
{
    int jCells = 3;
    int jCells2 = 2;

    if (activeBlock.orientation == Up)
    {
        if (activeBlock.x - 1 < 0)
            return false;
        else if (cellInfo[activeBlock.y][activeBlock.x] == 1)
            return false;
        else if (cellInfo[activeBlock.y + jCells2 - 1][activeBlock.x] == 1)
            return false;
        else if (cellInfo[activeBlock.y + jCells2][activeBlock.x - 1] == 1)
            return false;
    }

    else if (activeBlock.orientation == Down)
    {
        if (activeBlock.x - 1 < 0)
            return false;
        for (int y = 0; y < jCells; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x - 1] == 1)
                return false;
        }
    }

    else if (activeBlock.orientation == Right)
    {
        if (activeBlock.x - 1 < 0)
            return false;
        for (int y = 0; y < jCells2; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x - 1] == 1)
                return false;
        }
    }

    else
    {
        if (activeBlock.x - 1 < 0)
            return false;
        if (cellInfo[activeBlock.y][activeBlock.x - 1] == 1)
            return false;
        if (cellInfo[activeBlock.y + jCells2 - 1][activeBlock.x + jCells2 - 1] == 1)
            return false;
        else if (cellInfo[activeBlock.y + jCells2 - 1][activeBlock.x + jCells2] == 1)
            return false;
    }
    return true;
}

bool canZGoLeft(ActiveBlock activeBlock)
{
    int zCells = 2;
    if (activeBlock.orientation == Up || activeBlock.orientation == Down)
    {
        if (activeBlock.x - 1 < 0)
            return false;
        else if (cellInfo[activeBlock.y][activeBlock.x - 1] == 1)
            return false;
        else if (cellInfo[activeBlock.y + zCells - 1][activeBlock.x] == 1)
            return false;
    }
    else
    {
        if (activeBlock.x - 1 < 0)
            return false;
        else if (cellInfo[activeBlock.y][activeBlock.x] == 1)
            return false;
        else if (cellInfo[activeBlock.y + 1][activeBlock.x - 1] == 1)
            return false;
        else if (cellInfo[activeBlock.y + 2][activeBlock.x - 1] == 1)
            return false;
    }
    return true;
}

bool canSGoLeft(ActiveBlock activeBlock)
{
    int sCells = 2;
    if (activeBlock.orientation == Up || activeBlock.orientation == Down)
    {
        if (activeBlock.x - 1 < 0)
            return false;
        else if (cellInfo[activeBlock.y][activeBlock.x] == 1)
            return false;
        else if (cellInfo[activeBlock.y + sCells - 1][activeBlock.x - 1] == 1)
            return false;
    }
    else
    {
        if (activeBlock.x - 1 < 0)
            return false;
        for (int y = 0; y < sCells; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x - 1] == 1)
                return false;
        }
        if (cellInfo[activeBlock.y + 2][activeBlock.x] == 1)
            return false;
    }
    return true;
}

bool canBlockGoRight(ActiveBlock activeBlock)
{
    switch (activeBlock.block)
    {
    case BarBlock:
        return canBarGoRight(activeBlock);
        break;
    case BoxBlock:
        return canBoxGoRight(activeBlock);
        break;
    case TBlock:
        return canTGoRight(activeBlock);
        break;
    case LBlock:
        return canLGoRight(activeBlock);
        break;
    case JBlock:
        return canJGoRight(activeBlock);
        break;
    case ZBlock:
        return canZGoRight(activeBlock);
        break;
    case SBlock:
        return canSGoRight(activeBlock);
        break;
    }
}

bool canBarGoRight(ActiveBlock activeBlock)
{
    int barCells = 4;
    if (activeBlock.orientation == Up || activeBlock.orientation == Down)
    {
        if (activeBlock.x + 1 >= COLS)
            return false;
        for (int y = 0; y < barCells; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x + 1] == 1)
                return false;
        }
    }
    else
    {
        if (activeBlock.x + barCells >= COLS)
            return false;
        else if (cellInfo[activeBlock.y][activeBlock.x + barCells] == 1)
            return false;
    }
    return true;
}

bool canBoxGoRight(ActiveBlock activeBlock)
{
    int boxCells = 2;
    if (activeBlock.x + boxCells >= COLS)
        return false;
    for (int y = 0; y < boxCells; y++)
    {
        if (cellInfo[activeBlock.y + y][activeBlock.x + boxCells] == 1)
            return false;
    }
    return true;
}

bool canTGoRight(ActiveBlock activeBlock)
{
    int tCells = 3;
    int tCells2 = 2;

    if (activeBlock.orientation == Up)
    {
        if (activeBlock.x + tCells >= COLS)
            return false;
        else if (cellInfo[activeBlock.y][activeBlock.x + tCells2] == 1)
            return false;
        else if (cellInfo[activeBlock.y + tCells2 - 1][activeBlock.x + tCells] == 1)
            return false;
    }

    else if (activeBlock.orientation == Down)
    {
        if (activeBlock.x + tCells >= COLS)
            return false;
        else if (cellInfo[activeBlock.y][activeBlock.x + tCells] == 1)
            return false;
        else if (cellInfo[activeBlock.y + tCells2 - 1][activeBlock.x + tCells2] == 1)
            return false;
    }

    else if (activeBlock.orientation == Right)
    {
        if (activeBlock.x + tCells2 >= COLS)
            return false;
        else if (cellInfo[activeBlock.y + tCells2 - 1][activeBlock.x + tCells2] == 1)
            return false;
        else if (cellInfo[activeBlock.y][activeBlock.x + tCells2 - 1] == 1)
            return false;
        else if (cellInfo[activeBlock.y + tCells2][activeBlock.x + tCells2 - 1] == 1)
            return false;
    }

    else
    {
        if (activeBlock.x + tCells2 >= COLS)
            return false;
        for (int y = 0; y < tCells; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x + tCells2] == 1)
                return false;
        }
    }
    return true;
}

bool canLGoRight(ActiveBlock activeBlock)
{
    int lCells = 3;
    int lCells2 = 2;

    if (activeBlock.orientation == Up)
    {
        if (activeBlock.x + lCells2 >= COLS)
            return false;
        for (int y = 0; y < lCells2; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x + lCells2 - 1] == 1)
                return false;
        }
        if (cellInfo[activeBlock.y + lCells2][activeBlock.x + lCells2] == 1)
            return false;
    }

    else if (activeBlock.orientation == Down)
    {
        if (activeBlock.x + lCells2 >= COLS)
            return false;
        for (int y = 0; y < lCells; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x + lCells2] == 1)
                return false;
        }
    }

    else if (activeBlock.orientation == Right)
    {
        if (activeBlock.x + lCells >= COLS)
            return false;
        else if (cellInfo[activeBlock.y][activeBlock.x + lCells] == 1)
            return false;
        else if (cellInfo[activeBlock.y + 1][activeBlock.x + lCells2 - 1] == 1)
            return false;
    }

    else
    {
        if (activeBlock.x + lCells >= COLS)
            return false;
        for (int y = 0; y < lCells2; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x + lCells] == 1)
                return false;
        }
    }
    return true;
}

bool canJGoRight(ActiveBlock activeBlock)
{
    int jCells = 3;
    int jCells2 = 2;

    if (activeBlock.orientation == Up)
    {
        if (activeBlock.x + jCells2 >= COLS)
            return false;
        for (int y = 0; y < jCells; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x + jCells2] == 1)
                return false;
        }
    }

    else if (activeBlock.orientation == Down)
    {
        if (activeBlock.x + jCells2 >= COLS)
            return false;
        else if (cellInfo[activeBlock.y][activeBlock.x + jCells2] == 1)
            return false;
        else if (cellInfo[activeBlock.y + jCells2 - 1][activeBlock.x + jCells2 - 1] == 1)
            return false;
        else if (cellInfo[activeBlock.y + jCells2][activeBlock.x + jCells2 - 1] == 1)
            return false;
    }

    else if (activeBlock.orientation == Right)
    {
        if (activeBlock.x + jCells >= COLS)
            return false;
        else if (cellInfo[activeBlock.y][activeBlock.x + jCells2 - 1] == 1)
            return false;
        else if (cellInfo[activeBlock.y + jCells2 - 1][activeBlock.x + jCells] == 1)
            return false;
    }

    else
    {
        if (activeBlock.x + jCells >= COLS)
            return false;
        for (int y = 0; y < jCells2; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x + jCells2 - 1])
                return false;
        }
    }
    return true;
}

bool canZGoRight(ActiveBlock activeBlock)
{
    int zCells = 2;
    if (activeBlock.orientation == Up || activeBlock.orientation == Down)
    {
        if (activeBlock.x + (zCells + 1) >= COLS)
            return false;
        else if (cellInfo[activeBlock.y][activeBlock.x + zCells] == 1)
            return false;
        else if (cellInfo[activeBlock.y + zCells - 1][activeBlock.x + (zCells + 1)] == 1)
            return false;
    }
    else
    {
        if (activeBlock.x + zCells >= COLS)
            return false;
        else if (cellInfo[activeBlock.y][activeBlock.x + zCells] == 1)
            return false;
        else if (cellInfo[activeBlock.y + zCells - 1][activeBlock.x + zCells - 1] == 1)
            return false;
        else if (cellInfo[activeBlock.y + zCells][activeBlock.x + zCells - 1] == 1)
            return false;
    }
    return true;
}

bool canSGoRight(ActiveBlock activeBlock)
{
    int sCells = 2;
    if (activeBlock.orientation == Up || activeBlock.orientation == Down)
    {
        if (activeBlock.x + (sCells + 1) >= COLS)
            return false;
        else if (cellInfo[activeBlock.y][activeBlock.x + (sCells + 1)] == 1)
            return false;
        else if (cellInfo[activeBlock.y + sCells - 1][activeBlock.x + sCells] == 1)
            return false;
    }
    else
    {
        if (activeBlock.x + sCells >= COLS)
            return false;
        else if (cellInfo[activeBlock.y][activeBlock.x + sCells - 1] == 1)
            return false;
        else if (cellInfo[activeBlock.y + sCells - 1][activeBlock.x + sCells] == 1)
            return false;
        else if (cellInfo[activeBlock.y + sCells][activeBlock.x + sCells] == 1)
            return false;
    }
    return true;
}

bool canBlockRotate(ActiveBlock activeBlock)
{
    switch (activeBlock.block)
    {
    case BarBlock:
        return canBarRotate(activeBlock);
        break;
    case BoxBlock:
        return canBoxRotate(activeBlock);
        break;
    case TBlock:
        return canTRotate(activeBlock);
        break;
    case LBlock:
        return canLRotate(activeBlock);
        break;
    case JBlock:
        return canJRotate(activeBlock);
        break;
    case ZBlock:
        return canZRotate(activeBlock);
        break;
    case SBlock:
        return canSRotate(activeBlock);
        break;
    }
}

bool canBarRotate(ActiveBlock activeBlock)
{
    int barCells = 4;
    if (activeBlock.orientation == Up || activeBlock.orientation == Down)
    {
        if ((activeBlock.x - 1) < 0)
            return false;
        else if ((activeBlock.x - 1) + barCells >= COLS)
            return false;
        for (int x = -1; x < barCells - 1; x++)
        {
            if (cellInfo[activeBlock.y][activeBlock.x + x] == 1)
                return false;
        }
    }
    else
    {
        if (activeBlock.y + barCells >= ROWS)
            return false;
        for (int y = 0; y < barCells; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x + 1] == 1)
                return false;
        }
    }
    return true;
}

bool canBoxRotate(ActiveBlock activeBlock)
{
    return false;
}

bool canTRotate(ActiveBlock activeBlock)
{
    int tCells = 3;

    if (activeBlock.orientation == Up)
    {
        if ((activeBlock.y + tCells - 1) >= ROWS)
            return false;
        else if ((activeBlock.x + tCells - 2) >= COLS)
            return false;
        else if (cellInfo[activeBlock.y][activeBlock.x] == 1)
            return false;
        else if (cellInfo[activeBlock.y + tCells - 2][activeBlock.x] == 1)
            return false;
        else if (cellInfo[activeBlock.y + tCells - 2][activeBlock.x + tCells - 2] == 1)
            return false;
        else if (cellInfo[activeBlock.y + tCells - 1][activeBlock.x] == 1)
            return false;
    }

    else if (activeBlock.orientation == Down)
    {
        if ((activeBlock.y + tCells - 1) >= ROWS)
            return false;
        else if ((activeBlock.x + tCells - 2) >= COLS)
            return false;
        else if (cellInfo[activeBlock.y][activeBlock.x + tCells - 2] == 1)
            return false;
        else if (cellInfo[activeBlock.y + tCells - 2][activeBlock.x + tCells - 2] == 1)
            return false;
        else if (cellInfo[activeBlock.y + tCells - 1][activeBlock.x + tCells - 2] == 1)
            return false;
        else if (cellInfo[activeBlock.y + tCells - 2][activeBlock.x] == 1)
            return false;
    }

    else if (activeBlock.orientation == Right)
    {
        if ((activeBlock.y + tCells - 2) >= ROWS)
            return false;
        else if ((activeBlock.x + tCells - 1) >= COLS)
            return false;
        else if (cellInfo[activeBlock.y][activeBlock.x] == 1)
            return false;
        else if (cellInfo[activeBlock.y][activeBlock.x + tCells - 2] == 1)
            return false;
        else if (cellInfo[activeBlock.y][activeBlock.x + tCells - 1] == 1)
            return false;
        else if (cellInfo[activeBlock.y + tCells - 2][activeBlock.x + tCells - 2] == 1)
            return false;
    }

    else
    {
        if ((activeBlock.y + tCells - 2) >= ROWS)
            return false;
        else if ((activeBlock.x + tCells - 1) >= COLS)
            return false;
        else if (cellInfo[activeBlock.y + tCells - 2][activeBlock.x] == 1)
            return false;
        else if (cellInfo[activeBlock.y + tCells - 2][activeBlock.x + tCells - 2] == 1)
            return false;
        else if (cellInfo[activeBlock.y + tCells - 2][activeBlock.x + tCells - 1] == 1)
            return false;
        else if (cellInfo[activeBlock.y][activeBlock.x + tCells - 2] == 1)
            return false;
    }

    return true;
}

bool canLRotate(ActiveBlock activeBlock)
{
    int lCells = 3;

    if (activeBlock.orientation == Up)
    {
        if ((activeBlock.y + lCells - 2) >= ROWS)
            return false;
        if ((activeBlock.x + lCells - 1) >= COLS)
            return false;
        if (cellInfo[activeBlock.y][activeBlock.x] == 1)
            return false;
        if (cellInfo[activeBlock.y + lCells - 2][activeBlock.x] == 1)
            return false;
        if (cellInfo[activeBlock.y][activeBlock.x + lCells - 2] == 1)
            return false;
        if (cellInfo[activeBlock.y][activeBlock.x + lCells - 1] == 1)
            return false;
    }

    else if (activeBlock.orientation == Down)
    {
        if ((activeBlock.y + lCells - 2) >= ROWS)
            return false;
        if ((activeBlock.x + lCells - 1) >= COLS)
            return false;
        if (cellInfo[activeBlock.y + lCells - 2][activeBlock.x] == 1)
            return false;
        if (cellInfo[activeBlock.y + lCells - 2][activeBlock.x + lCells - 2] == 1)
            return false;
        if (cellInfo[activeBlock.y + lCells - 2][activeBlock.x + lCells - 1] == 1)
            return false;
        if (cellInfo[activeBlock.y][activeBlock.x + lCells - 1] == 1)
            return false;
    }

    else if (activeBlock.orientation == Right)
    {
        if ((activeBlock.y + lCells - 1) >= ROWS)
            return false;
        if ((activeBlock.x + lCells - 2) >= COLS)
            return false;
        if (cellInfo[activeBlock.y][activeBlock.x] == 1)
            return false;
        if (cellInfo[activeBlock.y + lCells - 2][activeBlock.x] == 1)
            return false;
        if (cellInfo[activeBlock.y + lCells - 1][activeBlock.x] == 1)
            return false;
        if (cellInfo[activeBlock.y + lCells - 2][activeBlock.x + lCells - 2] == 1)
            return false;
    }

    else
    {
        if ((activeBlock.y + lCells - 1) >= ROWS)
            return false;
        if ((activeBlock.x + lCells - 2) >= COLS)
            return false;
        if (cellInfo[activeBlock.y][activeBlock.x] == 1)
            return false;
        if (cellInfo[activeBlock.y + lCells - 2][activeBlock.x + lCells - 2] == 1)
            return false;
        if (cellInfo[activeBlock.y + lCells - 1][activeBlock.x + lCells - 2] == 1)
            return false;
        if (cellInfo[activeBlock.y + lCells - 1][activeBlock.x] == 1)
            return false;
    }
    return true;
}

bool canJRotate(ActiveBlock activeBlock)
{
    int jCells = 3;

    if (activeBlock.orientation == Up)
    {
        if ((activeBlock.y + jCells - 2) >= ROWS)
            return false;
        if ((activeBlock.x + jCells - 1) >= COLS)
            return false;
        if (cellInfo[activeBlock.y][activeBlock.x] == 1)
            return false;
        if (cellInfo[activeBlock.y + jCells - 2][activeBlock.x] == 1)
            return false;
        if (cellInfo[activeBlock.y + jCells - 2][activeBlock.x + jCells - 2] == 1)
            return false;
        if (cellInfo[activeBlock.y + jCells - 2][activeBlock.x + jCells - 1] == 1)
            return false;
    }

    else if (activeBlock.orientation == Down)
    {
        if ((activeBlock.y + jCells - 1) >= ROWS)
            return false;
        if ((activeBlock.x + jCells - 2) >= COLS)
            return false;
        if (cellInfo[activeBlock.y][activeBlock.x + jCells - 2] == 1)
            return false;
        if (cellInfo[activeBlock.y + jCells - 2][activeBlock.x + jCells - 2] == 1)
            return false;
        if (cellInfo[activeBlock.y + jCells - 1][activeBlock.x] == 1)
            return false;
        if (cellInfo[activeBlock.y + jCells - 1][activeBlock.x + jCells - 2] == 1)
            return false;
    }

    else if (activeBlock.orientation == Right)
    {
        if ((activeBlock.y + jCells - 2) >= ROWS)
            return false;
        if ((activeBlock.x + jCells - 1) >= COLS)
            return false;
        if (cellInfo[activeBlock.y][activeBlock.x] == 1)
            return false;
        if (cellInfo[activeBlock.y][activeBlock.x + jCells - 2] == 1)
            return false;
        if (cellInfo[activeBlock.y + jCells - 2][activeBlock.x] == 1)
            return false;
        if (cellInfo[activeBlock.y + jCells - 2][activeBlock.x + jCells - 2] == 1)
            return false;
    }

    else
    {
        if ((activeBlock.y + jCells - 1) >= ROWS)
            return false;
        if ((activeBlock.x + jCells - 2) >= COLS)
            return false;
        if (cellInfo[activeBlock.y + jCells - 2][activeBlock.x] == 1)
            return false;
        if (cellInfo[activeBlock.y + jCells - 2][activeBlock.x + jCells - 2] == 1)
            return false;
        if (cellInfo[activeBlock.y + jCells - 2][activeBlock.x + jCells - 1] == 1)
            return false;
        if (cellInfo[activeBlock.y + jCells - 1][activeBlock.x + jCells - 1] == 1)
            return false;
    }
    return true;
}

bool canZRotate(ActiveBlock activeBlock)
{
    int zCells = 3;

    if (activeBlock.orientation == Up || activeBlock.orientation == Down)
    {
        if (activeBlock.y + zCells >= ROWS)
            return false;
        if (activeBlock.x + zCells - 1 >= COLS)
            return false;
        if (cellInfo[activeBlock.y][activeBlock.x + zCells - 2] == 1)
            return false;
        if (cellInfo[activeBlock.y + zCells - 2][activeBlock.x + zCells - 2] == 1)
            return false;
        if (cellInfo[activeBlock.y + zCells - 2][activeBlock.x] == 1)
            return false;
        if (cellInfo[activeBlock.y + zCells - 1][activeBlock.x] == 1)
            return false;
    }
    else
    {
        if (activeBlock.y + zCells - 1 >= ROWS)
            return false;
        if (activeBlock.x + zCells >= COLS)
            return false;
        if (cellInfo[activeBlock.y][activeBlock.x] == 1)
            return false;
        if (cellInfo[activeBlock.y][activeBlock.x + zCells - 2] == 1)
            return false;
        if (cellInfo[activeBlock.y + zCells - 2][activeBlock.x + zCells - 2] == 1)
            return false;
        if (cellInfo[activeBlock.y + zCells - 2][activeBlock.x + zCells - 1] == 1)
            return false;
    }
    return true;
}

bool canSRotate(ActiveBlock activeBlock)
{
    int sCells = 3;

    if (activeBlock.orientation == Up || activeBlock.orientation == Down)
    {
        if (activeBlock.y + sCells >= ROWS)
            return false;
        if (activeBlock.x + sCells - 1 >= COLS)
            return false;
        if (cellInfo[activeBlock.y][activeBlock.x] == 1)
            return false;
        if (cellInfo[activeBlock.y + sCells - 2][activeBlock.x] == 1)
            return false;
        if (cellInfo[activeBlock.y + sCells - 2][activeBlock.x + sCells - 2] == 1)
            return false;
        if (cellInfo[activeBlock.y + sCells - 1][activeBlock.x + sCells - 2] == 1)
            return false;
    }
    else
    {
        if (activeBlock.y + sCells - 1 >= ROWS)
            return false;
        if (activeBlock.x + sCells >= COLS)
            return false;
        if (cellInfo[activeBlock.y][activeBlock.x + sCells - 2] == 1)
            return false;
        if (cellInfo[activeBlock.y][activeBlock.x + sCells - 1] == 1)
            return false;
        if (cellInfo[activeBlock.y + sCells - 2][activeBlock.x] == 1)
            return false;
        if (cellInfo[activeBlock.y + sCells - 2][activeBlock.x + sCells - 2] == 1)
            return false;
    }
    return true;
}

void rotateBlock(ActiveBlock &activeBlock)
{
    switch (activeBlock.block)
    {
    case BarBlock:
        switch (activeBlock.orientation)
        {
        case Up:
        case Down:
            activeBlock.x--;
            activeBlock.orientation = Right;
            break;
        case Right:
        case Left:
            activeBlock.x++;
            activeBlock.y--;
            activeBlock.orientation = Up;
            break;
        }
        break;
    case BoxBlock:
        switch (activeBlock.orientation)
        {
        case Up:
        case Down:
        case Right:
        case Left:
            activeBlock.orientation = Up;
            break;
        }
        break;
    case TBlock:
        switch (activeBlock.orientation)
        {
        case Up:
            activeBlock.orientation = Right;
            break;
        case Right:
            activeBlock.orientation = Down;
            break;
        case Down:
            activeBlock.orientation = Left;
            break;
        case Left:
            activeBlock.orientation = Up;
            break;
        }
        break;
    case LBlock:
        switch (activeBlock.orientation)
        {
        case Up:
            activeBlock.orientation = Right;
            break;
        case Right:
            activeBlock.orientation = Down;
            break;
        case Down:
            activeBlock.orientation = Left;
            break;
        case Left:
            activeBlock.orientation = Up;
            break;
        }
        break;
    case JBlock:
        switch (activeBlock.orientation)
        {
        case Up:
            activeBlock.orientation = Right;
            break;
        case Right:
            activeBlock.orientation = Down;
            break;
        case Down:
            activeBlock.orientation = Left;
            break;
        case Left:
            activeBlock.orientation = Up;
            break;
        }
        break;
    case ZBlock:
        switch (activeBlock.orientation)
        {
        case Up:
        case Down:
            activeBlock.orientation = Left;
            break;
        case Right:
        case Left:
            activeBlock.orientation = Up;
            break;
        }
        break;
    case SBlock:
        switch (activeBlock.orientation)
        {
        case Up:
        case Down:
            activeBlock.orientation = Right;
            break;

        case Right:
        case Left:
            activeBlock.orientation = Up;
            break;
        }
        break;
    }
}

void drawInfoArea()
{
    const int INFO_AREA_HEIGHT = 10;

    DrawRectangleLines(BOARD_WIDTH + 5, INFO_AREA_HEIGHT, INFO_AREA_WIDTH - 20, BOARD_HEIGHT, INFO_COLOR);
    DrawText("TETRIS GAME", BOARD_WIDTH + 10, INFO_AREA_HEIGHT, 20, INFO_COLOR);
}

void drawScore()
{
    DrawText("Score: ", BOARD_WIDTH + 10, 40, 20, INFO_COLOR);
    DrawText(TextFormat("%i", score), BOARD_WIDTH + 100, 40, 20, INFO_COLOR);

    DrawText("Level: ", BOARD_WIDTH + 10, 70, 20, INFO_COLOR);
    DrawText(TextFormat("%i", score / 100 + 1), BOARD_WIDTH + 100, 70, 20, INFO_COLOR);
}

void clearLines()
{
    for (int row = ROWS - 1; row >= 0; row--)
    {
        bool full = true;
        for (int col = 0; col < COLS; col++)
        {
            if (cellInfo[row][col] == 0)
            {
                full = false;
                break;
            }
        }
        if (full)
        {

            for (int r = row; r > 0; r--)
            {
                for (int col = 0; col < COLS; col++)
                {
                    cellInfo[r][col] = cellInfo[r - 1][col];
                }
            }

            for (int col = 0; col < COLS; col++)
            {
                cellInfo[0][col] = 0;
            }
            score += 100;
            row++;
        }
    }
}

bool isGameOver()
{
    for (int col = 0; col < COLS; col++)
    {
        if (cellInfo[0][col] == 1)
            return true;
    }
    return false;
}