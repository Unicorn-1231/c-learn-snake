#include "Snake.h"

// 每完成一步，只改这个数字：1 / 2 / 3 / 4 / 5
// 第 5 步跑的是真正的游戏（test() 在 Snake.cpp 里）
#ifndef CURRENT_STEP
#define CURRENT_STEP 1
#endif

// ============================================================
// 第 1 步验证：隐藏光标 + SetPos(10,5) 打 □ + SetPos(10,8) 打提示
// ============================================================
void Step1Check(void)
{
    HideCursor();

    SetPos(10, 5);
    wprintf(L"□");

    SetPos(10, 8);
    wprintf(L"第 1 步跑通了，按回车退出...");

    (void)getchar();
}

// ============================================================
// 第 2 步验证：矩形墙 + 5 节蛇（y=5，x=24~32，头在最右）
// ============================================================
void Step2Check(void)
{
    CreateMap();

    Snake snake = { 0 };
    InitSnake(&snake);

    SetPos(10, 12);
    wprintf(L"第 2 步验证：墙围成矩形，5 节蛇身应在 y=5、x=24~32 排成一行。");
    SetPos(10, 14);
    wprintf(L"按回车退出...");

    (void)getchar();
}

// ============================================================
// 第 3 步验证：蛇从 x=32 一路走到 x=54，看「前进 + 擦尾」
// 注意：此时 NextIsFood 必须还是桩（return 0），CreateFood 也还没写，
//       不要提前把第 4 步的函数填上，否则这里会因 _pFood 为空崩溃。
// ============================================================
void Step3Check(void)
{
    CreateMap();

    Snake snake = { 0 };
    InitSnake(&snake);

    int guard = 0;   // 防止写错时无限循环的安全阀
    while (snake._pSnake != NULL && snake._pSnake->x < 54 && guard++ < 60)
    {
        Sleep(200);
        SnakeMove(&snake);
    }

    SetPos(10, 12);
    wprintf(L"第 3 步验证：蛇整体右移到墙边，尾巴没有残留。按回车退出...");
    (void)getchar();
}

// ============================================================
// 第 4 步验证：把食物搬到 (40,5) 保证能吃到，然后走到撞墙为止
// 跑完应显示：状态=2（KILL_BY_WALL），得分至少 10
// ============================================================
void Step4Check(void)
{
    CreateMap();

    Snake snake = { 0 };
    InitSnake(&snake);
    CreateFood(&snake);

    // 测试用：把食物挪到蛇头正前方 (40,5)
    SetPos(snake._pFood->x, snake._pFood->y);
    wprintf(L"  ");                     // 擦掉原来的 ★
    snake._pFood->x = 40;
    snake._pFood->y = 5;
    SetPos(40, 5);
    wprintf(L"%lc", FOOD);              // 在固定位置重画

    int guard = 0;
    while (snake._Status == OK && guard++ < 80)
    {
        Sleep(200);
        SnakeMove(&snake);
    }

    SetPos(10, 12);
    wprintf(L"第 4 步验证：状态=%d（2=撞墙） 得分=%d（至少 10）", (int)snake._Status, snake._Score);
    SetPos(10, 14);
    wprintf(L"按回车退出...");
    (void)getchar();
}

int main(void)
{
    setlocale(LC_ALL, "");              // 必须放在最前面，否则宽字符打不出来
    srand((unsigned int)time(NULL));    // 随机数种子，后面随机食物用

#if CURRENT_STEP == 1
    Step1Check();
#elif CURRENT_STEP == 2
    Step2Check();
#elif CURRENT_STEP == 3
    Step3Check();
#elif CURRENT_STEP == 4
    Step4Check();
#else
    test();                             // 第 5 步：完整游戏
#endif

    return 0;
}
