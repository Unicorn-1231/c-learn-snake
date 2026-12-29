// 文件 1/3：test.cpp —— 入口与外层「再来一局」循环
// 按讲义第 9 节的 test.cpp 自己敲进来（共两部分：test() 与 main()）。
#include "Snake.h"
#include <locale.h>
void test()
{
    int ch=0;
    srand((unsigned int)time(NULL));
    do
    {
        Snake snake={0};
        GameStart(&snake);
        GameRun(&snake);
        GameEnd(&snake);
        SetPos(20,15);
        printf("再来一局吗？(Y/N):");
        ch=getchar();
        getchar();
    }while(ch=='Y'||ch=='y');
    SetPos(0,27);

}
int main()
{
    setlocale(LC_ALL,"");
    test();
    return 0;
}
