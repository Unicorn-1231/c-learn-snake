#include "Snake.h"

// 第 1 步的验证台：跑完后应该是
//   - 光标不闪烁、看不见
//   - (10, 5) 处出现一个 □
//   - (10, 8) 处出现一行提示文字
// 注意：□ 是宽字符，占第 10、11 两列。
static void Step1Check(void)
{
    HideCursor();

    SetPos(10, 5);
    wprintf(L"□");

    SetPos(10, 8);
    wprintf(L"第 1 步跑通了，按回车退出...");

    (void)getchar();
}

// 第 2 步的验证台：跑完后应该是
//   - 矩形墙把画面围起来（上/下在 y=0/26，左/右在 x=0/56）
//   - y=5 这一行出现 5 个 ●，从 x=24 排到 x=32，蛇头在最右那节
static void Step2Check(void)
{
    CreateMap();

    Snake snake = { 0 };     // 整局状态先清零，再交给 InitSnake
    InitSnake(&snake);

    SetPos(10, 12);
    wprintf(L"第 2 步验证：墙围成矩形，5 节蛇身应在 y=5、x=24~32 排成一行。");
    SetPos(10, 14);
    wprintf(L"按回车退出...");

    (void)getchar();
}

int main(void)
{
    setlocale(LC_ALL, "");              // 必须放在最前面，否则宽字符打不出来
    srand((unsigned int)time(NULL));    // 洗牌随机数种子（后面随机食物用）

    // ---- 当前在第 1 步：填完 SetPos 和 HideCursor 后运行这里 ----
    Step1Check();

    // ---- 第 2 步写完后：注释掉上面那行，打开下面这行 ----
    // Step2Check();

    return 0;
}
