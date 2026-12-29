#include "Snake.h"

/*
 * 文件 3/3：snake.cpp —— 所有游戏函数的实现（讲义第 9 节 snake.cpp）
 * 全部为空桩，由你自己按讲义顺序写。
 *
 * 编译：C:\ev\mingw64\bin\gcc.exe -g -Wall Snake.cpp test.cpp -o snake.exe
 * 每写完一个函数就把 TODO 删掉换成实现，注意函数签名必须和 Snake.h 一字不差。
 */

// 设置光标的坐标
void SetPos(short x, short y)
{
    // TODO：COORD pos = { x, y }; 取标准输出句柄；SetConsoleCursorPosition(hOutput, pos);
    // 讲义原版：先 HANDLE hOutput = NULL; 再 GetStdHandle(STD_OUTPUT_HANDLE);
    (void)x; (void)y;
}

// 欢迎界面
void WelcomeToGame()
{
    // TODO：欢迎页 + system("pause") + system("cls")；再一屏操作说明 + pause + cls
}

// 创建地图
void CreateMap()
{
    // TODO：上/下边 y=0、y=26，x 从 0 到 56 步长 2；左/右边 x=0、x=56，y 从 1 到 25
}

// 初始化蛇
void InitSnake(pSnake ps)
{
    // TODO：循环 5 次 malloc 节点并头插（x=POS_X+i*2, y=POS_Y），遍历打印 BODY，
    // 再初始化 _SleepTime=200、_Socre=0、_Status=OK、_Dir=RIGHT、_foodWeight=10
    (void)ps;
}

// 创建食物
void CreateFood(pSnake ps)
{
    // TODO：随机 x（2~54 且为偶数）、y（1~25），不能和蛇身重合；
    // malloc 节点、SetPos 后打印 FOOD，挂到 ps->_pFood
    (void)ps;
}

// 打印帮助信息
void PrintHelpInfo()
{
    // TODO：右侧 (64,15)~(64,20) 打印帮助
}

// 暂停响应
void pause()
{
    // TODO：while(1) { Sleep(300); if (KEY_PRESS(VK_SPACE)) break; }
}

// 下一个节点是食物
int NextIsFood(pSnakeNode psn, pSnake ps)
{
    // TODO：psn 与 ps->_pFood 的 x、y 都相等返回 1，否则 0
    (void)psn; (void)ps;
    return 0;
}

// 吃食物
void EatFood(pSnakeNode psn, pSnake ps)
{
    // TODO：psn 头插（不删尾）；遍历重画 BODY；_Socre += _foodWeight；
    // free 旧食物；CreateFood(ps)
    (void)psn; (void)ps;
}

// 不吃食物
void NoFood(pSnakeNode psn, pSnake ps)
{
    // TODO：psn 头插；从新头遍历到倒数第二节打印 BODY；
    // 旧尾位置打两个空格；free 旧尾并把它前驱的 next 置 NULL
    (void)psn; (void)ps;
}

// 撞墙检测
int KillByWall(pSnake ps)
{
    // TODO：蛇头撞 0/56/0/26 四条边时 _Status = KILL_BY_WALL 并 return 1
    (void)ps;
    return 0;
}

// 撞自身检测
int KillBySelf(pSnake ps)
{
    // TODO：从蛇头 next 开始遍历，同坐标则 _Status = KILL_BY_SELF 并 return 1
    (void)ps;
    return 0;
}

// 蛇的移动
void SnakeMove(pSnake ps)
{
    // TODO：malloc 下一节点→按 _Dir 算坐标→NextIsFood 分 EatFood/NoFood
    // →KillByWall→KillBySelf
    (void)ps;
}

// 游戏初始化
void GameStart(pSnake ps)
{
    // TODO：mode con cols=100 lines=30、title、隐藏光标、WelcomeToGame、
    // CreateMap、InitSnake(ps)、CreateFood(ps)
    (void)ps;
}

// 游戏运行
void GameRun(pSnake ps)
{
    // TODO：PrintHelpInfo；do { 刷分数；读按键（方向/空格/ESC/F3/F4）；Sleep；SnakeMove }
    // while (_Status == OK)
    (void)ps;
}

// 游戏结束
void GameEnd(pSnake ps)
{
    // TODO：按 _Status 打结束语；遍历释放所有蛇身节点
    (void)ps;
}
