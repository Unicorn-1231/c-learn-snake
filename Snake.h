#pragma once
#include <windows.h>
#include <time.h>
#include <stdio.h>
#include <stdlib.h>   /* 讲义原版没有这行；malloc/rand 需要它，显式加上更稳 */

#define KEY_PRESS(VK)  ((GetAsyncKeyState(VK) & 0x1) ? 1 : 0)

// 方向（第一个显式给 1，后面自动递增）
enum DIRECTION
{
    UP = 1,
    DOWN,
    LEFT,
    RIGHT
};

// 游戏状态（注意：讲义这里 OK 是 0）
enum GAME_STATUS
{
    OK,             // 正常运行
    KILL_BY_WALL,   // 撞墙
    KILL_BY_SELF,   // 咬到自己
    END_NOMAL       // 正常结束（讲义原拼写，保留）
};

// 画面元素（宽字符，一个占 2 列）
#define WALL L'□'
#define BODY L'●'
#define FOOD L'★'

// 蛇的初始位置
#define POS_X 24
#define POS_Y 5

// 蛇身节点
typedef struct SnakeNode
{
    int x;
    int y;
    struct SnakeNode* next;
} SnakeNode, *pSnakeNode;

// 一整局游戏的状态
typedef struct Snake
{
    pSnakeNode _pSnake;            // 维护整条蛇的指针（指向蛇头）
    pSnakeNode _pFood;             // 维护食物的指针
    enum DIRECTION _Dir;           // 蛇头方向，默认向右
    enum GAME_STATUS _Status;      // 游戏状态
    int _Socre;                    // 当前得分（讲义原拼写，保留）
    int _foodWeight;               // 每个食物分值，默认 10
    int _SleepTime;                // 每走一步休眠的毫秒数
} Snake, *pSnake;

// 以下声明与讲义第 9 节一致（个别重复声明已合并）
void GameStart(pSnake ps);         // 游戏初始化
void GameRun(pSnake ps);           // 游戏运行
void GameEnd(pSnake ps);           // 游戏结束

void SetPos(short x, short y);     // 设置光标坐标
void WelcomeToGame();              // 欢迎界面
void PrintHelpInfo();              // 打印帮助信息
void CreateMap();                  // 创建地图
void InitSnake(pSnake ps);         // 初始化蛇
void CreateFood(pSnake ps);        // 创建食物
void pause();                      // 暂停响应
int  NextIsFood(pSnakeNode psn, pSnake ps);  // 下一节点是食物？
void EatFood(pSnakeNode psn, pSnake ps);     // 吃食物
void NoFood(pSnakeNode psn, pSnake ps);      // 没吃到
int  KillByWall(pSnake ps);        // 撞墙检测
int  KillBySelf(pSnake ps);        // 撞自身检测
void SnakeMove(pSnake ps);         // 蛇的移动
