#pragma once
#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>
#include <windows.h>

// ===== 画面元素（宽字符，一个占 2 个字符列）=====
#define WALL L'□'
#define BODY L'●'
#define FOOD L'★'

// ===== 蛇的初始位置 =====
#define POS_X 24
#define POS_Y 5

// 判断某个虚拟键是否「刚被按下」：取最低位，按一次只会为 1 一帧
#define KEY_PRESS(VK) ((GetAsyncKeyState(VK) & 0x1) ? 1 : 0)

// 方向：第一个显式给 1，后面自动递增
enum DIRECTION
{
    UP = 1,
    DOWN,
    LEFT,
    RIGHT
};

// 游戏状态
enum GAME_STATUS
{
    OK = 1,
    KILL_BY_WALL,
    KILL_BY_SELF,
    END_NORMAL      // 注意：讲义原文拼作 END_NOMAL，这里统一用正确拼写
};

// 蛇身节点：位置 + 下一个节点的指针
typedef struct SnakeNode
{
    int x;
    int y;
    struct SnakeNode* next;
} SnakeNode, *pSnakeNode;

// 一局游戏的全部状态，所有函数都通过 pSnake 访问它
typedef struct Snake
{
    pSnakeNode _pSnake;      // 蛇头指针（整条链表）
    pSnakeNode _pFood;       // 食物节点
    enum DIRECTION _Dir;     // 当前移动方向
    enum GAME_STATUS _Status;// 当前游戏状态
    int _Score;              // 得分（讲义原文拼作 _Socre，这里统一改正）
    int _foodWeight;         // 吃一个食物加多少分
    int _SleepTime;          // 每步休眠毫秒数，越小越快
} Snake, *pSnake;

// ===== 控制台小工具 =====
void SetPos(int x, int y);      // 把光标移到 (x, y)
void HideCursor(void);          // 隐藏控制台光标

// ===== 游戏流程 =====
void test(void);                // 外层：控制「是否再来一局」
void GameStart(pSnake ps);      // 布置场地：窗口、地图、蛇、食物
void GameRun(pSnake ps);        // 主循环
void GameEnd(pSnake ps);        // 结算并释放所有节点

// ===== 界面 =====
void WelcomeToGame(void);       // 欢迎页 + 操作说明
void CreateMap(void);           // 画四堵墙
void PrintHelpInfo(void);       // 右侧帮助文字

// ===== 蛇与食物 =====
void InitSnake(pSnake ps);              // 初始化 5 节蛇（头插法）
void CreateFood(pSnake ps);             // 随机生成食物
int  NextIsFood(pSnakeNode psn, pSnake ps); // 下一格是不是食物
void EatFood(pSnakeNode psn, pSnake ps);    // 吃到：保留尾巴，长度 +1
void NoFood(pSnakeNode psn, pSnake ps);     // 没吃到：擦掉旧尾并释放
int  KillByWall(pSnake ps);             // 蛇头撞墙？
int  KillBySelf(pSnake ps);             // 蛇头咬到自己？
void SnakeMove(pSnake ps);              // 走一步：方向 -> 吃/不吃 -> 判死

// ===== 其他 =====
void PauseGame(void);           // 暂停（讲义里叫 pause()，这里改名避免和库函数重名）
