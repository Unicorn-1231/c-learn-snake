#include "Snake.h"

/*
 * 本文件按「步骤」留了 TODO，一步一步填，每填完一步就编译跑一次：
 *   step 1: SetPos、HideCursor
 *   step 2: CreateMap、InitSnake
 *   step 3: SnakeMove、NoFood（此时 NextIsFood 恒返回 0，食物先不管）
 *   step 4: CreateFood、NextIsFood、EatFood、KillByWall、KillBySelf
 *   step 5: WelcomeToGame、PrintHelpInfo、PauseGame、GameStart、GameRun、GameEnd、test
 * 后面的函数调用前面的函数，所以顺序不要跳。
 */

/* ============================================================
 * step 1
 * ============================================================ */

void SetPos(int x, int y)
{
    // COORD 就是「控制台字符格子」里的坐标：X 是列，Y 是行，都从 0 开始
    COORD pos = { (SHORT)x, (SHORT)y };
    // 标准输出句柄：可以理解成「当前控制台窗口」的身份证
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut == INVALID_HANDLE_VALUE || hOut == NULL)
    {
        return;
    }
    // 注意：这里传 pos 本身（按值），不是 &pos
    SetConsoleCursorPosition(hOut, pos);
}

void HideCursor(void)
{
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut == INVALID_HANDLE_VALUE || hOut == NULL)
    {
        return;
    }
    CONSOLE_CURSOR_INFO info;
    // 读：API 要把结果写回你的变量，所以传地址
    if (!GetConsoleCursorInfo(hOut, &info))
    {
        return;
    }
    info.bVisible = FALSE;      // 只改可见性，dwSize 保持原样
    // 写：同样传地址
    SetConsoleCursorInfo(hOut, &info);
}

/* ============================================================
 * step 2
 * ============================================================ */

void CreateMap(void)
{
    // TODO(step 2)：画墙，墙的坐标是：
    //   上边：y = 0，x 从 0 到 56（用 SetPos + wprintf，注意 x 每次 +2）
    //   下边：y = 26，x 从 0 到 56
    //   左边：x = 0，y 从 1 到 25
    //   右边：x = 56，y 从 1 到 25
    // 只需一个循环变量，四段循环。
}

void InitSnake(pSnake ps)
{
    // TODO(step 2)：创建 5 节蛇身（范围 for i = 0..4）
    //   - 每节 malloc 一个 SnakeNode，判空（perror + return）
    //   - 坐标：x = POS_X + i * 2，y = POS_Y
    //   - 用头插法接到 ps->_pSnake 前面（先处理链表为空的情况）
    //   - 循环结束后遍历链表，把每节用 SetPos + wprintf(L"%lc", BODY) 打印出来
    //   - 最后初始化状态：_SleepTime = 200; _Score = 0; _Status = OK;
    //                    _Dir = RIGHT; _foodWeight = 10;
    (void)ps;
}

/* ============================================================
 * step 3
 * ============================================================ */

void NoFood(pSnakeNode psn, pSnake ps)
{
    // TODO(step 3)：没吃到食物时的「头插新头 + 擦尾」
    //   - psn->next = ps->_pSnake; ps->_pSnake = psn;
    //   - cur 从新蛇头开始，while (cur->next->next) 打印 BODY 并后移
    //     （循环结束时 cur 指向倒数第二节）
    //   - SetPos 到 cur->next 的位置，printf("  ") 打两个空格擦掉旧尾
    //   - free(cur->next); cur->next = NULL;
    (void)psn;
    (void)ps;
}

void SnakeMove(pSnake ps)
{
    // TODO(step 3)：走一步
    //   1) malloc 一个新节点 pNextNode，判空
    //   2) 根据 ps->_Dir 的四个分支算出新节点坐标：
    //        UP:    y - 1        DOWN:  y + 1
    //        LEFT:  x - 2        RIGHT: x + 2
    //   3) if (NextIsFood(pNextNode, ps)) EatFood(...); else NoFood(...);
    //   4) KillByWall(ps); KillBySelf(ps);
    (void)ps;
}

/* ============================================================
 * step 4
 * ============================================================ */

void CreateFood(pSnake ps)
{
    // TODO(step 4)：随机生成食物
    //   - x = rand() % 53 + 2; 只要偶数（while 或 do-while 重摇）
    //   - y = rand() % 25 + 1;
    //   - 遍历蛇身，若坐标和蛇身重合就重来（用 goto again; 或外层 while）
    //   - malloc 一个节点存食物坐标，打印 FOOD，挂到 ps->_pFood
    (void)ps;
}

int NextIsFood(pSnakeNode psn, pSnake ps)
{
    // TODO(step 4)：psn 的坐标和 ps->_pFood 的坐标都相等时返回 1，否则 0
    (void)psn;
    (void)ps;
    return 0;
}

void EatFood(pSnakeNode psn, pSnake ps)
{
    // TODO(step 4)：吃到食物
    //   - psn 头插到 ps->_pSnake 前面（不要删尾巴！）
    //   - 遍历链表把每节重新打一遍 BODY（新头会盖掉原来的 ★）
    //   - ps->_Score += ps->_foodWeight;
    //   - free(ps->_pFood); CreateFood(ps);
    (void)psn;
    (void)ps;
}

int KillByWall(pSnake ps)
{
    // TODO(step 4)：蛇头 x == 0 或 x == 56 或 y == 0 或 y == 26 时
    //   把 _Status 置为 KILL_BY_WALL 并 return 1；否则 return 0
    (void)ps;
    return 0;
}

int KillBySelf(pSnake ps)
{
    // TODO(step 4)：从 ps->_pSnake->next 开始遍历，
    //   若有节点坐标和蛇头相同，_Status = KILL_BY_SELF 并 return 1；否则 0
    (void)ps;
    return 0;
}

/* ============================================================
 * step 5
 * ============================================================ */

void WelcomeToGame(void)
{
    // TODO(step 5)：欢迎界面 + 操作说明，两次 system("pause") / system("cls")
}

void PrintHelpInfo(void)
{
    // TODO(step 5)：在右侧 (64, 15)~(64, 20) 打帮助信息
}

void PauseGame(void)
{
    // TODO(step 5)：while (1) { Sleep(300); if (KEY_PRESS(VK_SPACE)) break; }
}

void GameStart(pSnake ps)
{
    // TODO(step 5)：mode con cols=100 lines=30、title，
    //   HideCursor()、WelcomeToGame()、CreateMap()、InitSnake(ps)、CreateFood(ps)
    (void)ps;
}

void GameRun(pSnake ps)
{
    // TODO(step 5)：PrintHelpInfo()；do { 刷分数、读方向键（挡住 180 度掉头）、
    //   空格暂停、ESC 退出、F3 加速、F4 减速、Sleep、SnakeMove } while (_Status == OK)
    (void)ps;
}

void GameEnd(pSnake ps)
{
    // TODO(step 5)：按 _Status 打印三种结束语，然后遍历链表 free 每个节点
    (void)ps;
}

void test(void)
{
    // TODO(step 5)：do { Snake snake = { 0 }; GameStart(&snake); GameRun(&snake);
    //   GameEnd(&snake); printf("再来一局吗？(Y/N):"); scanf(" %c", &ch); } while (ch == 'Y' || ch == 'y');
}
