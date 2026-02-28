#include <graphics.h>
#include <stdio.h>
#include <dos.h>//这个东西里也有sleep()函数。

/*结构。
int main()
{
	//初始化
	while (1)
	{
		//读取操作；
		//处理数据；
		//绘制图像；
	}
	//释放资源；
	return 0;
}
*/

//全局变量出棋盘


char chessboard[3][3] =
{
	{'_','_','_'},
	{'_','_','_'},
	{'_','_','_'}
};//这里初始化棋盘上所有子为'_'，之后每次落子来改变数组中值

char current_piece = 'o';//初始化落子，即'o'玩家为先手，之后可以反复改变

//int count = 0;//落子次数计数君，似乎？没用。。

void delay(int a)
{
	int i = 0;
	for (i = 0; i <= a; i++);
}

bool checkwin ( char c)//指定子玩家是否获胜,收入形参为字符
{
	int i = 0,j = 0,c1=0,c2=0,c3=0;//这个判断只要横向，斜对角线判断即可。
	for (i = 0; i <= 2; i++)
	{
		for (j = 0; j < 3; j++)//横向。
		{

			if (chessboard[i][j] == c)
				c1++;
			if (c1 == 3)
				return true;//这个东西好像根本不能用？？？不是检测字符c啊喂，是字符变量c。。
		}
		c1 = 0;//每次统计完重置计数君

		for (j = 0; j < 3; j++)//竖向。
		{
			if (chessboard[j][i] == c)
				c1++;
			if (c1 == 3)
				return true;
		}
		c1 = 0;

		if (chessboard[i][i] == c)//右下斜向
		{
			c2++;
			if (c2 == 3)
				return true;
		}

		if (chessboard[i][2-i] == c)//左下斜向
		{
			c3++;
			if (c3 == 3)
				return true;
		}
	}
	return false;//函数若什么都不执行返回false。还是记得要出返回值啊
}

bool checkdraw()//平局,判定每一格若都非'_'，就是平局了。它上面已经先检测胜利，若都是满格且无人满足胜利则必是下面这种平局状况了
//老用for不会算力无端占用？？？
{
	int i = 0, j = 0;
	
	
	for (i = 0; i < 3; i++)
	{
		for (j = 0; j < 3; j++)
		{
			if (chessboard[i][j] == '_')//说明它还没填满，返回false
				return false;
			/*
			else
				return true;//这样子就只能检测一格的，即第一格。。不是返回就是关闭
			*/
		}
	}
	return true;//我们一般是在函数结束的地方出一个返回值。但是一个函数只要规定了的话就一定要有返回值。
	
}

void drawboard()//画棋盘
{
	line(200, 0, 200, 600);
	line(400, 0, 400, 600);//竖线

	line(0, 200, 600, 200);
	line(0, 400, 600, 400);//横线
}

void drawpiece()//画棋子
{
	int i = 0, j = 0;//这里头的i,j都是普通局部变量
	for (i = 0; i < 3; i++)
	{
		for (j = 0; j < 3; j++)
		{
			if (chessboard[i][j] == 'x')
			{
				line(i*200, j*200, (i+1)*200, (j+1)*200);//右下斜线
				line((i+1)*200, j*200, i*200, (j+1)* 200);//左下斜线
			}

			if (chessboard[i][j] == 'o')//画圆
			{
				circle(
					 100+i*200,
					 100+j*200,
					 100
				);
			}
		}
	}
}

void drawtip()//提示信息
{
	static TCHAR string[64];//静态局部变量static修饰符
	//TCHAR用来引用（定义）UNICODE宏，这样就可以处理双字节字符串了
	//string是一个输入缓冲区数组
	_stprintf_s(string,_T("当前将落子玩家为：%c"), current_piece);
	//这个东西是字符串格式化函数，把那个字符串格式化为一个新字符串，并将结果储存在string数组中
	//之后可以通过printf("%s\n",string);来输出这一串字符
	settextcolor(RGB(88,87,86));
	outtextxy
	(
		0,
		0,
		string//它这个outtestxy函数只接收输出UNICODE编码格式化的字符串。。。所以它操作对象是这个string字符数组。把这个缓冲区数组中字符打印在屏幕上。。
		//用UNICODE编码主要是它更普适（可各种语言通用。）
	);//它这里就是要输出字符串。。。
}


/*
int main()
{
	initgraph(600, 600);
	bool running = true;//判断窗口是否运行的开关。
	int x=0, y=0;
	int index_x=0, index_y=0;
	ExMessage msg;
	BeginBatchDraw();//开始批量绘图

	DWORD start_time = GetTickCount()/1000;//它这个取程序运行秒数单位为毫秒。为防止数据溢出。因为它取的是开机到现在的毫秒数，最大位数是2^31-1毫秒，一但数据溢出就会重置到零，所以VS会警告。
	//这个东西可以求时间差，用于短途计时。除以1000就可以读到秒级单位了
	while (running)
	{
		DWORD s_time = GetTickCount()/1000;
		while (peekmessage(&msg))//获得消息，返回true，但它会不会和scanf一样有光标停在那里等待输入呢
		//回来回答，不会，它就是一直循环（那个带running的循环），如果这个取鼠标操作的循环一直取不到操作，它就不执行这个循环。
		{
			if (msg.message == WM_LBUTTONDOWN)//读左键按下消息
			{
				int x = msg. x;
				int y = msg. y;//读取鼠标位置。

				int index_x = x / 200;
				int index_y = y / 200;//这个是自动校准。若x属于（0,200），这里x/200都为0，如此对应数组中第一个元素下标。y取值逻辑同理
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

		drawboard();//画棋盘
		drawpiece();//画棋子
		drawtip();//提示信息

		DWORD e_time = GetTickCount()/1000;//DWORD是短整型，输出控制符为%hd，GetTickCount()的函数返回类型是DWORD，所以这里只好写对应变量类型这个去匹配它。
		DWORD Delta_t1 = (e_time - s_time);

		static TCHAR string3[64];
		_stprintf_s(string3, _T("当前帧数为：%hd"), Delta_t1);

		settextcolor(RGB(128, 138, 135));
		outtextxy
		(
			0,
			580,
			string3//这个屏幕上输出字符的数据类型是LPCTSTR或TCHAR，就是它要求输出数据为UNICODE形式。
		);
		FlushBatchDraw();//再把绘图任务输出
		//如果把这个放在胜负判断后面，就会导致绘图还未结束，就会弹出判定窗口，视觉观感不好，所以要把这个图像处理一套逻辑移到胜负判断逻辑前面

		if (checkwin('x'))
		{
			MessageBox//这里开始涉及基本的弹窗交互了
			(
				GetHWnd(),//获得窗口句柄，使用windowsAPI编辑窗口,这个HWnd就是桌面窗口所用的句柄类型。
				_T("x玩家胜利"),//窗口内文本,使用字符串格式
				_T("Game over"),//窗口头标题
				MB_OKCANCEL | MB_ICONASTERISK | MB_DEFBUTTON1//第一个显示OK与cancel两个键,第二个显示弹窗样式为一个i的图标，第三个显示默认选项提示，即着重强调第一个键即OK这个键

				//这个东西可以自定义那个按钮按下去之后的返回值，对返回值进行处理可以实现弹窗交互
			);//这个是windows自带的弹窗函数。是c++内值的windows.h里的内置函数。它是使用windows开放的API，可以自定义
			running = false;//开关。比如游戏结束，'x'玩家胜利，程序返回false，窗口关闭
		}

		else if (checkwin('o'))
		{
			MessageBox
			(
				GetHWnd(),
				_T("o玩家胜利"),
				_T("Game over"),
				MB_OKCANCEL | MB_ICONWARNING | MB_DEFBUTTON1
			);
			running = false;
		}

		else if (checkdraw())
		{
			MessageBox
			(
				GetHWnd(),
				_T("平局"),//_T是让程序支持UNICODE编码，这种字节处理方式用于处理双字节字符，如中文。会出来半个汉字。另：若用_L来保存，则一律将字符串用UNICOED形式保存
				_T("Game over"),
				MB_OK
			);
			running = false;
		}

		Sleep(10);//加一个这个之后，那个while就不会一秒成千上万次的运转。。这样程序就可以实现所谓动态延时性能优化。
		//Sleep()这也是一个#include <windows.h>系统函数，就是将程序执行挂起一段时间，即延迟。在VC中，这个延迟的单位是毫秒。即延迟一秒，为Sleep(1000);
		//这个挂起会把CPU让给其它进程，显然更好。
		// 但是在VC中是Sleep();而在其他编译器中都是sleep();
		//usleep();这个东西windows不能用
		//delay(90000);//也可以自己写一个无意义的while循环来卡死程序，用for加while来卡死特定的时间。但显然，这是一种浪费CPU内存的行为。太c了。。越卡越占内存。。
		
	}

	EndBatchDraw();//结束批量绘图

	DWORD end_time = GetTickCount();//DWORD是短整型，输出控制符为%hd
	DWORD Delta_t = (end_time - start_time );
	if (Delta_t < 1000 / 60)//这个东西的意思是每一次循环，即每一次刷新画面的秒数若小于60FPS即小于60帧，则要进行强制延迟来进行补帧（补满60帧）。即这是一个渲染优化操作。
	{
		Sleep(1000 / 60- Delta_t);
	}

	static TCHAR string2[64];
	_stprintf_s(string2, _T("本次程序运行时间为：%hd"), Delta_t);
	
	settextcolor(RGB(30, 144, 255));
	outtextxy
	(
		300,
		300,
		string2
	);
	Sleep(10000);//延迟10秒

	return 0;
}
//如果就这样写，程序的执行会十分浪费内存，因为这while就会一直执行，CPU高速运转导致占用大部分资源（风扇转。。。）可以通过加个Sleep()来实现缓冲。/

/* //以下在测static修饰符



/*
void f()
{
	int n = 10;
	printf("n=%d\n",n);
	n++;
	printf("n++=%d\n",n);
}

void sf()
{
	static int j=1;
	printf("j=%d\n",j);
	j++;
	printf("j++=%d\n",j);
}
int main()
{
	int j=0;
	f();
	sf();
	printf("------j=%d\n",j);
	sf();
	printf("------------j=%d\n",j);
	f();
	return 0;
}
*/



/*
	输出结果为
	n=10
	n++=11
	j=1
	j++=2
	------j=0
	j=2
	j++=3，这里可以看到，有static前修饰符的局部变量j具有了全局变量性质，就是函数结束再回来时，j的值还可以保留而不是像普通的局部变量(比如n一样，明明有自增，但结束函数又)一样用完就释放。
	//就是说，系统有给它一个内存格子，永久的那种，它位于全局数据区。
	------------j=0
	n=10
	n++=11
	ps.好像还有static修饰函数？？？
*/




int main(void)
{
	int i = 0, j = 0;
	initgraph(600, 600);
	BeginBatchDraw();
	
	while (1)
	{
		for (i = 0; i < 10; i++)
		{
			cleardevice();
			circle( //圈1
				100,
				100,
				(i-1) * 10
			);
			circle( //圈2
				100,
				100,
				(i- 2) * 10
			);
			if (i % 2 == 0)
			{
				circle( //圈3
					100,
					100,
					i * 10
				);//这样
				setlinecolor(RGB(255, 255, 135));
			}
			else
				setlinecolor(RGB(255, 255, 255));
			
			
			Sleep(700);
			
			FlushBatchDraw();
		}
	}
	EndBatchDraw();
	return 0;
}