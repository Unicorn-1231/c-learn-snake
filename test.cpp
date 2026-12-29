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

int main(void)
{
    setlocale(LC_ALL, "");              // 必须放在最前面，否则宽字符打不出来
    srand((unsigned int)time(NULL));    // 洗牌随机数种子（后面随机食物用）

    // ---- 当前在第 1 步：填完 SetPos 和 HideCursor 后运行这里 ----
    Step1Check();

    // 后面每完成一步，到这里把 Step1Check 换成对应的验证函数（到时我再给你补）。

    return 0;
}
