//之前似乎出现了一个情况，就是不知怎么回事，程序就是调试不了，也就是无法启动生成。后来发现是它这个程序挂在后台没关，（但它在开始启动那一栏没有图标）结束进程后就可以正常调试了。
//可能有时候程序结束后没结束进程。。？导致下一次重新编译执行不了。（可能是因为Sleep函数挂后台进程的缘故，导致它就挂在后台。。）
//注释写在声明前面，不然那个#include头文件会报错。。可能是那个头文件被注释给屏蔽了。。
#include <graphics.h>
#include <stdio.h>
#include <windows.h>

#define _CRT_SECURE_NO_WARNINGS //这个好像没有用

#pragma warning(disable:4996) //规避返回值【scanf】,这个有效。

static TCHAR str [64];

int colorflag = 0;

static int chesstemporary_x[5];
static int chesstemporary_y[5];

char chessboard[9][9] =
{
	{'_','_','_','_','_','_','_','_','_'},
	{'_','_','_','_','_','_','_','_','_'},
	{'_','_','_','_','_','_','_','_','_'},
	{'_','_','_','_','_','_','_','_','_'},
	{'_','_','_','_','_','_','_','_','_'},
	{'_','_','_','_','_','_','_','_','_'},
	{'_','_','_','_','_','_','_','_','_'},
	{'_','_','_','_','_','_','_','_','_'},
	{'_','_','_','_','_','_','_','_','_'}
};//这里初始化棋盘上所有子为'_'，之后每次落子来改变数组中值

char current_piece = 'o';//初始化落子，即'o'玩家为先手，之后可以反复改变

//int count = 0;//落子次数计数君，似乎？没用。。

void delay(int a)
{
	int i = 0;
	for (i = 0; i <= a; i++);
}

bool checkwin(const char & c)//指定子玩家是否获胜,收入形参为字符
{
	int i = 0, j = 0,k=0, c1 = 0, c11 = 0, c2 = 0, c3 = 0;//这个判断只要横向，斜对角线判断即可。
	for (i = 0; i <= 8; i++)
	{
		for (j = 0; j < 5; j++)//横向。j用于定x轴
		{
			for (k = 0; k < 5; k++)//像右加5个单位
			{
				if (chessboard[j + k][i] == c)//i定y轴
				{
					chesstemporary_x[k] = j+k;//记录下这一次的格子数据方便后面改变它的颜色时取值
					chesstemporary_y[k] = i;
					c1++;
				}
				if (c1 == 5)
				{
					if (current_piece == 'o')
					{
						colorflag = 1;
					}
					else
					{
						colorflag = 2;
					}
					printf("横向。结束于chessboard[%d][%d]\n", j+k,i);
					return true;//这个东西好像根本不能用？？？不是检测字符c啊喂，是字符变量c。。
				}
			}
			c1 = 0;//每次统计完重置计数君
			
		}

		for (j = 0; j < 5; j++)//竖向。
		{
			for (k = 0; k < 5; k++)//向下加5个单位
			{
				if (chessboard[i][j + k] == c)
				{
					chesstemporary_x[k] = i;
					chesstemporary_y[k] = j+k;
					c11++;
				}
				if (c11 == 5)
				{
					colorflag = 1;
					printf("竖向。结束于chessboard[%d][%d]\n", i, j+k);
					return true;
				}
			}
			c11 = 0;
			
		}

		if (i <= 4)
		{
			for (j = 0; j < 5; j++)
			{
				for (k = 0; k < 5; k++)
				{
					if (chessboard[i + k][j + k] == c)//右下斜向
					{
						chesstemporary_x[k] = i+ k;
						chesstemporary_y[k] = j+k;
						c2++;
						if (c2 == 5)
						{
							colorflag = 1;
							printf("右下斜向。结束于chessboard[%d][%d]\n", i+k, j+k);
							/*
							for (k = 0; k < 5; k++)
							{
								printf("chessboard[%d][%d]\n", chesstemporary_x[k], chesstemporary_y[k]);
							}
							*///这里自检表示数组下标记录是没有问题的
							return true;//三重for循环遍览棋盘一个5x5的棋盘,但这个就会变成谁先下5个子谁就胜利。。。遍览整个棋盘c
							//要连续5个子。。
						}
					}
				}//这一层是取一次5个子，这一层完之后重置c2。
				//它现在又有个问题，现在这个五个字只要共线就行，不用连在一起。。。？？？
				c2 = 0;
				
			}
		}
		
	    if (i >= 4)//4是需要取到的,分两段就可以同时取到4了，这样就可以避开4这个真空区的问题。
		{
			for (j = 0; j < 5; j++)//y轴
			{
				for (k = 0; k < 5; k++)
				{
					if (chessboard[i - k][j + k] == c)//左下斜向，注意y轴都是向下，是加k
					{
						chesstemporary_x[k] = i- k;
						chesstemporary_y[k] = j+k;
						c3++;
						if (c3 == 5)
						{
							colorflag = 1;
							printf("左下斜向。结束于chessboard[%d][%d]\n", i-k, j+k);
							return true;//三重for循环遍览棋盘一个5x5的棋盘,但这个就会变成谁先下5个子谁就胜利。。。遍览整个棋盘c
							//要连续5个子。。
						}
					}
				}//这一层是取一次5个子，这一层完之后重置c3。
				c3 = 0;
				
			}
		}
		
	}
	return false;//函数若什么都不执行返回false。还是记得要出返回值啊
}

bool checkdraw()//平局,判定每一格若都非'_'，就是平局了。它上面已经先检测胜利，若都是满格且无人满足胜利则必是下面这种平局状况了
//老用for不会算力无端占用？？？
{
	int i = 0, j = 0;


	for (i = 0; i < 9; i++)
	{
		for (j = 0; j < 9; j++)
		{
			if (chessboard[i][j] == '_')//说明它还没填满，返回false
				return false;
			/*
			else
				return true;//这样子就只能检测一格的，即第一格。。不是返回就是关闭
			*/
		}
	}
	colorflag = 3;
	return true;//我们一般是在函数结束的地方出一个返回值。但是一个函数只要规定了的话就一定要有返回值。

}

void drawboard(int y)//画棋盘
{
	int i = 0;
	/*
	line(200, 0, 200, 600);
	line(400, 0, 400, 600);//竖线
	*/
	for (i = 1; i <= y; i++)
	{
		line(i*y/9, 0, i * y / 9, y);
	}
	Sleep(10);
	/*
	line(0, 200, 600, 200);
	line(0, 400, 600, 400);//横线
	*/
	for (i = 1; i <= y; i++)
	{
		line(0,i * y / 9,   y,i * y / 9 );
	}
	Sleep(5);
}

void drawpiece(int x)//画棋子
{
	int i = 0, j = 0,k=0;//这里头的i,j都是普通局部变量
	for (i = 0; i <9; i++)
	{
		for (j = 0; j < 9; j++)
		{
			if (chessboard[i][j] == 'x')
			{
						setlinecolor(RGB(255, 255, 255));//它这个会全部覆盖，导致只有最后一个五子连线子可以成功上色。
						line(i * x / 9, j * x / 9, (i + 1) * x / 9, (j + 1) * x / 9);//右下斜线
						line((i + 1) * x / 9, j * x / 9, i * x / 9, (j + 1) * x / 9);//左下斜线	
			}
			if (chessboard[i][j] == 'o')//画圆
			{
					setlinecolor(RGB(255, 255, 255));
					circle(
						x / 18 + i * x / 9,
						x / 18 + j * x / 9,
						x / 18
					);
				
			}
		}
	}
	if (colorflag == 1 || colorflag == 2)
	{
		for (i = 0; i < 9; i++)
		{
			for (j = 0; j < 9; j++)
			{
				for (k = 0; k < 5; k++)
				{
					if ( i == chesstemporary_x[k] && j == chesstemporary_y[k])
					{
						printf("chessboard[%d][%d]\n", chesstemporary_x[k], chesstemporary_y[k]);
						setlinecolor(RGB(128, 138, 255));
						if (chessboard[i][j] == 'x')
						{
							line(i * x / 9, j * x / 9, (i + 1) * x / 9, (j + 1) * x / 9);//右下斜线
							line((i + 1) * x / 9, j * x / 9, i * x / 9, (j + 1) * x / 9);//左下斜线
						}
						if (chessboard[i][j] == 'o')
						{
							circle(
								x / 18 + i * x / 9,
								x / 18 + j * x / 9,
								x / 18
							);
						}
					}
				}
			}
		}//这样子可以让它在全部棋子绘图完毕后，最后再对那五个特殊棋子绘色。
		setlinecolor(RGB(255, 255, 255));
	}
}

/*
void drawpiece(int x)//画棋子
{
	int i = 0, j = 0, k = 0;//这里头的i,j都是普通局部变量
	for (i = 0; i < 9; i++)
	{
		for (j = 0; j < 9; j++)
		{
			if (chessboard[i][j] == 'x')
			{
				for (k = 0; k < 5; k++)
				{
					if (colorflag == 1 && i == chesstemporary_x[k] && j == chesstemporary_y[k])
					{
						printf("chessboard[%d][%d]\n", chesstemporary_x[k], chesstemporary_y[k]);
						setlinecolor(RGB(128, 138, 255));
						line(i * x / 9, j * x / 9, (i + 1) * x / 9, (j + 1) * x / 9);//右下斜线
						line((i + 1) * x / 9, j * x / 9, i * x / 9, (j + 1) * x / 9);//左下斜线

					}
				}
				if (colorflag != 1 && colorflag != 2)
				{
					setlinecolor(RGB(255, 255, 255));//它这个会全部覆盖，导致只有最后一个五子连线子可以成功上色。
					line(i * x / 9, j * x / 9, (i + 1) * x / 9, (j + 1) * x / 9);//右下斜线
					line((i + 1) * x / 9, j * x / 9, i * x / 9, (j + 1) * x / 9);//左下斜线	
				}


			}

			if (chessboard[i][j] == 'o')//画圆
			{
				for (k = 0; k < 5; k++)
				{
					if (colorflag == 2 && i == chesstemporary_x[k] && j == chesstemporary_y[k])
					{
						printf("chessboard[%d][%d]\n", chesstemporary_x[k], chesstemporary_y[k]);
						setlinecolor(RGB(128, 138, 255));
						circle(
							x / 18 + i * x / 9,
							x / 18 + j * x / 9,
							x / 18
						);

					}
				}
				if (colorflag != 1 && colorflag != 2)
				{
					setlinecolor(RGB(255, 255, 255));
					circle(
						x / 18 + i * x / 9,
						x / 18 + j * x / 9,
						x / 18
					);
				}
			}//这样子写，当那个windiws窗口关闭后，只会绘制那五个连成一串的棋子（上过色的）。。。无意间也可以实现五子连线强调了。就是把其他清掉了。。其实也可以吧。
			//是不是可以让那五个棋子最后绘制？？？即跳过它们，最后绘制。[coutine]但它要跳两层循环。。
		}
	}
}
*/ //这种的是最后绘图时只留那5个蓝色子。

static void drawtip()//提示信息
{
	static TCHAR string[64];//静态局部变量static修饰符
	//TCHAR用来引用（定义）UNICODE宏，这样就可以处理双字节字符串了
	//string是一个输入缓冲区数组
	_stprintf_s(string, _T("当前将落子玩家为：%c"), current_piece);
	//这个东西是字符串格式化函数，把那个字符串格式化为一个新字符串，并将结果储存在string数组中
	//之后可以通过printf("%s\n",string);来输出这一串字符
	settextcolor(RGB(88, 156, 167));
	outtextxy
	(
		0,
		0,
		string//它这个outtestxy函数只接收输出UNICODE编码格式化的字符串。。。所以它操作对象是这个string字符数组。把这个缓冲区数组中字符打印在屏幕上。。
		//用UNICODE编码主要是它更普适（可各种语言通用。）
	);//它这里就是要输出字符串。。。
}

void chess_clear()
{
	for (auto i = 0; i < 9; i++)
	{
		for (auto j = 0; j < 9; j++)//额这里j写成i了难怪破限访问
		{
			//Sleep(10);//有这个	Sleep()它就不报错了，是不是有时间给它执行出栈操作？
			//额多执行几次程序它就直接报错说读不进去。
			chessboard[i][j] = '_';
			//printf("%d\n",chessboard[i][j]);
		}//这样写它说堆栈溢出？？？似乎是这样，因为数组定义过大了导致它这个数组越界？？
	}							//报错：写入位置 0x00007FF69B361000 时发生访问冲突？？？

		//chessboard[1][1] = '_';//这个东西单个赋值可以用，但要是for循环它就不行。。可能是它在调用一个参数表示数组下标之后导致堆栈溢出了，但普通数字引用只是重定义单个元素，好像不占用栈。。
		//数据结构，指针。。。。
		//Sleep(10);

	//额，调完之后可以用了这个(调试的时候发现j一直在破限访问。。原来上限写成i了hhhh)
}

int main(void)
{
	int a =900;
	printf("输入所需要的窗口大小：");
	scanf("%d",&a);
	
	//initgraph(a, a);
	initgraph(a, a, EX_SHOWCONSOLE);//加这个后，那个控制台窗口会保留。
	bool running = true;//判断窗口是否运行的开关。
	int x = 0, y = 0;
	int index_x = 0, index_y = 0;

	ExMessage msg;
	BeginBatchDraw();//开始批量绘图
	setbkmode(TRANSPARENT);

	DWORD start_time = GetTickCount() / 1000;//它这个取程序运行秒数单位为毫秒。为防止数据溢出。因为它取的是开机到现在的毫秒数，最大位数是2^31-1毫秒，一但数据溢出就会重置到零，所以VS会警告。
	//这个东西可以求时间差，用于短途计时。除以1000就可以读到秒级单位了
	while (running)
	{
		DWORD s_time = GetTickCount() / 1000;
		while (peekmessage(&msg))//获得消息，返回true，但它会不会和scanf一样有光标停在那里等待输入呢
		{
			if (msg.message == WM_LBUTTONDOWN)//读左键按下消息
			{
				int x = msg.x;
				int y = msg.y;//读取鼠标位置。

				int index_x = x / (a/9);
				int index_y = y / (a/9);//这个是自动校准。若x属于（0,200），这里x/200都为0，如此对应数组中第一个元素下标。y取值逻辑同理
				//printf("!");在这里加一个printf语句不知道为什么鼠标操作就读不进去
				//尝试落子

				if (chessboard[index_x][index_y] == '_')//检查这个格子是否为空
				{
					chessboard[index_x][index_y] = current_piece;//将当前子值赋给这个格子		

					//交换落子
					if (current_piece == 'o')
						current_piece = 'x';
					else
						current_piece = 'o';
				}
			}
		}

		cleardevice();//先用背景色填充全屏以清空全屏，这样设计主要是为了渲染优化。
		//如果只用这一个清屏，会在每一次绘图时有闪烁

		//setlinecolor(RGB(128, 138, 255));//设置棋盘颜色。

		drawpiece(a);//画棋子
		
		drawboard(a);//画棋盘

		drawtip();//提示信息

		DWORD e_time = GetTickCount() / 1000;//DWORD是短整型，输出控制符为%hd，GetTickCount()的函数返回类型是DWORD，所以这里只好写对应变量类型这个去匹配它。
		DWORD Delta_t1 = (e_time - s_time);

		static TCHAR string3[64];
		_stprintf_s(string3, _T("当前帧数为：%hd"), Delta_t1);

		settextcolor(RGB(128, 138, 135));
		outtextxy
		(
			0,
			880,
			string3//这个屏幕上输出字符的数据类型是LPCTSTR或TCHAR，就是它要求输出数据为UNICODE形式。
		);
		FlushBatchDraw();//再把绘图任务输出
		//如果把这个放在胜负判断后面，就会导致绘图还未结束，就会弹出判定窗口，视觉观感不好，所以要把这个图像处理一套逻辑移到胜负判断逻辑前面

		if (!(colorflag == 0))
		{
			Sleep(2000);
			chess_clear();
			
			colorflag = 0;
		}

		if (checkwin('x'))
		{
			
			int msgboxID1 = MessageBox//这里开始涉及基本的弹窗交互了
			(
				GetHWnd(),//获得窗口句柄，使用windowsAPI编辑窗口
				_T("x玩家胜利"),//窗口内文本,使用字符串格式
				_T("Game over"),//窗口头标题
				MB_RETRYCANCEL | MB_ICONQUESTION | MB_DEFBUTTON1//第一个显示OK与cancel两个键,第二个显示弹窗样式为一个?的图标，第三个显示默认选项提示，即着重强调第一个键即OK这个键

				//这个东西可以自定义那个按钮按下去之后的返回值，对返回值进行处理可以实现弹窗交互
			);//这个是windows自带的弹窗函数。是c++内置的windows.h里的内置函数。它是使用windows开放的API，可以自定义
	
			switch (msgboxID1)
			{
			case (IDRETRY):
				{			
					break;
				}
			case (IDCANCEL):
				{
					running = false;//开关。比如游戏结束，'x'玩家胜利，程序返回false，窗口关闭
					break;
				}
			}
		}

		else if (checkwin('o'))
		{
			int msgboxID2 = MessageBox
			(
				GetHWnd(),
				_T("o玩家胜利"),
				_T("Game over"),
				MB_RETRYCANCEL | MB_ICONQUESTION | MB_DEFBUTTON1
			);
			switch (msgboxID2)
			{
			case (IDRETRY):
			{
				break;
			}
			case (IDCANCEL):
			{
				running = false;//开关。比如游戏结束，'x'玩家胜利，程序返回false，窗口关闭
				break;
			}
			}
		}

		else if (checkdraw())
		{
			auto msgboxID3 = MessageBox
			(
				GetHWnd(),
				_T("平局"),//_T是让程序支持UNICODE编码，这种字节处理方式用于处理双字节字符，如中文。会出来半个汉字。另：若用_L来保存，则一律将字符串用UNICOED形式保存
				_T("Game over"),
				MB_RETRYCANCEL | MB_ICONQUESTION | MB_DEFBUTTON1
			);
			switch (msgboxID3)
			{
			case (IDRETRY):
			{
				break;
			}
			case (IDCANCEL):
			{
				running = false;//开关。比如游戏结束，'x'玩家胜利，程序返回false，窗口关闭
				break;
			}
			}
		}

		//Sleep(10);//加一个这个之后，那个while就不会一秒成千上万次的运转。。这样程序就可以实现所谓动态延时性能优化。
		//Sleep()这也是一个#include <windows.h>系统函数，就是将程序执行挂起一段时间，即延迟。在VC中，这个延迟的单位是毫秒。即延迟一秒，为Sleep(1000);
		//这个挂起会把CPU让给其它进程，显然更好。
		// 但是在VC中是Sleep();而在其他编译器中都是sleep();
		//usleep();这个东西windows不能用
		//delay(90000);//也可以自己写一个无意义的while循环来卡死程序，用for加while来卡死特定的时间。但显然，这是一种浪费CPU内存的行为。太c了。。越卡越占内存。。

	}

	DWORD end_time = GetTickCount();//DWORD是短整型，输出控制符为%hd
	DWORD Delta_t = (end_time - start_time);
	if (Delta_t < 1000 / 60)//这个东西的意思是每一次循环，即每一次刷新画面的秒数若小于60FPS即小于60帧，则要进行强制延迟来进行补帧（补满60帧）。即这是一个渲染优化操作。
	{
		Sleep(1000 / 60 - Delta_t);
	}

	static TCHAR string2[64];
	_stprintf_s(string2, _T("本次程序运行时间为：%lf"), Delta_t/1000.0);

	settextcolor(RGB(255, 255, 255));
	outtextxy
	(
		0,
		a-20,
		string2
	);
	EndBatchDraw();//结束批量绘图
	Sleep(5000);//延迟10秒

	return 0;
}