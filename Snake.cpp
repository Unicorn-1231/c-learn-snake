#include "Snake.h"

/*
 * 这个文件里的 17 个函数全部是空桩，需要你自己实现。
 * 顺序：
 *   step 1: SetPos、HideCursor
 *   step 2: CreateMap、InitSnake
 *   step 3: SnakeMove、NoFood（这一步 NextIsFood 保持空桩返回 0，别提前写第 4 步）
 *   step 4: CreateFood、NextIsFood、EatFood、KillByWall、KillBySelf
 *   step 5: WelcomeToGame、PrintHelpInfo、PauseGame、GameStart、GameRun、GameEnd、test
 *
 * 每写完一步：把 test.cpp 顶部的 CURRENT_STEP 改成对应数字，按 F5 看验证台；
 * 跑通后自己 commit 一次：git add -A && git commit -m "step N: ..." && git push
 */

/* ============================================================
 * step 1：让光标听话
 * ============================================================ */

void SetPos(int x, int y)
{
    // TODO(step 1)：把光标移到第 y 行、第 x 列（控制台左上角是 (0,0)）
    // 会用到：COORD、GetStdHandle(STD_OUTPUT_HANDLE)、SetConsoleCursorPosition
    // 先判断句柄是否有效；想一想 SetConsoleCursorPosition 的第二个参数要值还是要地址
    (void)x;
    (void)y;
}

void HideCursor(void)
{
    // TODO(step 1)：让闪烁的光标消失
    // 会用到：CONSOLE_CURSOR_INFO、GetConsoleCursorInfo、SetConsoleCursorInfo
    // 先读出当前设置，只改可见性字段，再写回去；想一想哪几个调用要传 &info
}

/* ============================================================
 * step 2：画地图、放蛇
 * ============================================================ */

void CreateMap(void)
{
    // TODO(step 2)：用 WALL 画出四堵墙
    // 上边 y=0：x 从 0 到 56，每次 +2（宽字符占 2 列）
    // 下边 y=26：同上
    // 左边 x=0：y 从 1 到 25，每次 +1
    // 右边 x=56：同上
    // 想一想：SetPos 该写在循环外还是循环里？由「这一行要打几个字符」决定
}

void InitSnake(pSnake ps)
{
    // TODO(step 2)：用头插法建 5 个节点，打印蛇身，再初始化 5 个字段
    // 1) 循环 i = 0..4：malloc 一个 SnakeNode 并判空，坐标 (POS_X + i*2, POS_Y)
    // 2) 把头插的两行位置想清楚：谁先接旧头、谁后移动头指针
    // 3) 从 ps->_pSnake 开始遍历，SetPos 后输出 BODY
    // 4) 给 _SleepTime / _Score / _Status / _Dir / _foodWeight 赋初值
    //    （数值：200 / 0 / OK / RIGHT / 10）
}

/* ============================================================
 * step 3：让蛇走起来（只做头插新头 + 擦掉旧尾）
 * ============================================================ */

void NoFood(pSnakeNode psn, pSnake ps)
{
    // TODO(step 3)：
    // 1) 把 psn 头插成新蛇头
    // 2) 从新蛇头开始，把除旧尾以外的蛇身用 BODY 重新打印一遍，
    //    循环条件要让你停在「倒数第二节」
    // 3) 在旧尾的位置打两个空格擦掉它（为什么是两个？）
    // 4) free 旧尾节点，并把它的前驱 next 置空（为什么必须置空？）
    (void)psn;
    (void)ps;
}

void SnakeMove(pSnake ps)
{
    // TODO(step 3)：
    // 1) malloc 一个新节点，判空
    // 2) 按 ps->_Dir 的四种方向算出新节点坐标（上下 ±1 行，左右 ±2 列）
    // 3) 下一格是食物就走 EatFood，否则走 NoFood
    // 4) 最后依次判撞墙、咬自己
    (void)ps;
}

/* ============================================================
 * step 4：食物、吃、撞墙、咬到自己
 * ============================================================ */

void CreateFood(pSnake ps)
{
    // TODO(step 4)：
    // 1) 随机生成坐标：x 在 [2,54] 且必须是偶数，y 在 [1,25]
    //    （想一想：53 和 +2 各是为了把范围卡在哪；为什么要过滤奇数）
    // 2) 如果坐标和蛇身重合，回头重新生成
    // 3) malloc 一个节点存坐标，SetPos 后输出 FOOD，挂到 ps->_pFood
    (void)ps;
}

int NextIsFood(pSnakeNode psn, pSnake ps)
{
    // TODO(step 4)：psn 与 ps->_pFood 两个坐标都相等时返回 1，否则返回 0
    (void)psn;
    (void)ps;
    return 0;
}

void EatFood(pSnakeNode psn, pSnake ps)
{
    // TODO(step 4)：
    // 1) psn 头插成新蛇头（这一次不删尾巴）
    // 2) 从头遍历，把整条蛇重新打印一遍 BODY
    // 3) 加上食物分值
    // 4) 释放旧食物节点，然后生成下一个食物
    (void)psn;
    (void)ps;
}

int KillByWall(pSnake ps)
{
    // TODO(step 4)：蛇头踩到 x==0 / x==56 / y==0 / y==26 任意一条边时，
    // 把 ps->_Status 改为 KILL_BY_WALL 并返回 1；否则返回 0
    (void)ps;
    return 0;
}

int KillBySelf(pSnake ps)
{
    // TODO(step 4)：从蛇头的下一节开始遍历，若有节点和蛇头坐标相同，
    // 把 ps->_Status 改为 KILL_BY_SELF 并返回 1；否则返回 0
    // 想一想：为什么不能从蛇头自己开始比？
    (void)ps;
    return 0;
}

/* ============================================================
 * step 5：界面、主循环、结算、重开
 * ============================================================ */

void WelcomeToGame(void)
{
    // TODO(step 5)：欢迎页（标题 + 按任意键继续），清屏后再放操作说明页
}

void PrintHelpInfo(void)
{
    // TODO(step 5)：在右侧 (64,15)~(64,20) 打印操作帮助
}

void PauseGame(void)
{
    // TODO(step 5)：循环里 Sleep(300)，检测到空格键按下就跳出循环
}

void GameStart(pSnake ps)
{
    // TODO(step 5)：设置窗口大小/标题、隐藏光标、欢迎页、画地图、初始化蛇、放第一个食物
    (void)ps;
}

void GameRun(pSnake ps)
{
    // TODO(step 5)：打印帮助；每帧：刷新分数 -> 读一个按键（方向/暂停/退出/加速/减速）
    //               -> 休眠 -> 走一步；直到 _Status 不再是 OK
    // 注意：方向键要屏蔽反向；一次只响应一个按键
    (void)ps;
}

void GameEnd(pSnake ps)
{
    // TODO(step 5)：按 _Status 打印三种结束原因；遍历链表 free 每个蛇身节点，
    //               顺便 free 食物节点并把指针置空
    (void)ps;
}

void test(void)
{
    // TODO(step 5)：循环：每局新建一个清零的 Snake -> GameStart -> GameRun -> GameEnd
    //               -> 问「再来一局吗？(Y/N)」读一个字符；输入 Y 或 y 就继续
}
