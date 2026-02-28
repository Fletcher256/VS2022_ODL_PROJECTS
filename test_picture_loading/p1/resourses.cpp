//#include <graphics.h>

//#include <stdio.h>
//#include <math.h>
//#include <time.h>
//#include <stdlib.h>

//#include <wchar.h>
//#include <windows.h>
//#include <mmsystem.h>//没这个mciSendString也能用，它应该包含在windows.h里面

//#include <string>//这个东西定义了一个[字符串类]，这是c++带的。
//#include <vector>//使用vector这个容器。



//using namespace std;//发现似乎并不是很推荐直接用std的namespace,它们似乎更愿意用std::cout这种。。

//#pragma comment(lib,"MSIMG32.LIB")
//这东西是让AlphaBlend可以被支持使用。(之前有一次直接把putimage_aphla粘到另一个源码了，老说用不了原来少了这个)
//#pragma comment是主向机发送特定指令的一个指令(编译器指令好像叫)，让他对编译器开放特定的功能，便于其使用
//#pragma comment(lib,"Winmm.LIB")
//开始调用这种命令时不要在后面加注释，可能调用失败
//这个库用来对windows下的设备采集录音数据(应该就是读mp3之类的?)
#include "Scene.h"

const int FPS = 1000 / 30;

Inventory* i1 = NULL;

Button* pEsc = NULL;//这个构造函数其实只会调用父类内部的默认(无参版本)构造函数，真正有用的还是子类自己定义的构造函数。

Button* pStr = NULL;

Button* pCot = NULL;

Scene* s1 = NULL;

int screen_x = 80;

int screen_y = 50;
//直接全局变量算了，这个屏幕大小反正都是要全局应用的(按钮布局要用至少吧。。)

bool running = true;

DWORD Delta_t = 0;

IMAGE shadow_p1;

IMAGE sweep_right;

IMAGE sweep_left;

IMAGE * pGlint = NULL;

MS ms = MS::PRE;

Player* p1 = NULL;

ExMessage msg;//这里定义了一个结构体用于储存鼠标或键盘输入。

Atlas ep1(L"test1/enemy_right%lu.png", L"test1/enchanted_glint_1.png", 5, 1, 0);

Atlas sword_p(L"test1/sword%lu_right.png", 5, 1, 1);

Atlas sword_p_sweep(L"test1/sword%lu_right_sweep.png", 8, 1, 1);

Atlas bow_p(L"test1/bow_%lu.png", 4, 1, 0);

Atlas p_button(L"test1/button_%lu.png", 3, 0, 0);

//这个static修饰之后的变量与函数只能在本源文件中可见。。

inline double Get_dir(CDOUBLE x, CDOUBLE y)
{
	return sqrt(x * x + y * y);
}

inline void putimage_alpha(int x, int y, IMAGE* img)//这个inline是函数内联修饰符，它放在声明里是不起作用的，必须放在函数实体前才有效。
//这个内联函数是和宏定义一样的性质，它执行起来不像普通函数在每次调用时都要分配形参内存之类的，效率低。用了内联后，它会在每个调用这个函数的点上展开这一串代码，直接执行。（它的本质是拷贝代码，然后执行）
{
	//Bullet b1('u');//>>这样编译器会报错，说它无法引用 函数 "Bullet::Bullet(char)" (已声明 所在行数:399) -- 它是已删除的函数
	//这样就可以把不想要收入的，用于初始化类的构造函数版本给删除，防止意外(比如这char收进来他可能会转成int，而且这值还在用，那就。。不妙)
	//Bullet b2();//默认构造函数是不收入任何形参的。

	int w = img->getwidth();//这个->是指向IMAGE类中的结构成员函数
	int h = img->getheight();
	AlphaBlend//这个函数用于显示有特定透明度的函数（是windows自带的GDI函数,要用这个就要用#pragma预处理命令）
	(
		GetImageHDC(NULL),
		//写NULL空指针标识默认绘图窗口，即initgraph出来的绘图窗口
		//GetImageHDC是取得当前绘图设备窗口的HDC句柄，这个句柄是个整数，是windows系统用于表示操作对象的特色数据类型(用数字来代表某个特定应用对象,之后通过某个特定方法访问它)
		//HDC是设备上下文句柄，包含句柄指向（?或是代表）设备的上下文对象，这些对象封装了绘图用的windows-API。
		x,
		y,
		w,
		h,
		GetImageHDC(img),
		//写img，这个是指向源设备环境，也就是你加载的那个图片的绘图环境（png的格式可能就是那个环境？）
		//取img这个IMAGE的HDC,这个句柄可以对该IMAGE的GDI函数进行操作
		//GDI是设备(系统)与绘图程序间进行信息交换的的图形设备接口，它可以把程序输出信号转化为硬件设备上的输出（显示屏之类吧）
		0,
		0,
		w,
		h,
		//以下功能在一个叫blendFunction的结构（struct？）中实现
		{
			AC_SRC_OVER,
			0,
			255,
			AC_SRC_ALPHA
		}
		//如此可以实现目标窗口位图与源位图的Alpha混元
		//它应该是把源位图
	);
}//封装了一个类putimage函数来进行透明图片渲染处理（Alpha元处理？）

//这个思路。。额让仍然不够封装。。在观察敌人图片类和玩家图片类之后，会发现他俩都是一样的格式。
//up的享元模式是封装一个图集类存放不同实体状态的序列帧。
//然后共用调度

	Atlas::Atlas(const LPCTSTR & path, const size_t & num, bool damageable, bool enchantable)//这里把动画类的读字符串路径移植到这里来，主要是开始实现一种功能分离的效果
	{
		is_flipped = false;
		auto i = num;//size_t是定义无符号长整型。不知道为啥都用这个。
		//因为用无符号的话比普通int有两倍的数据长度定义。(因为int有正负，这个没正负了，存的东西自然比int大两倍了)
		//这是C库里面定义的东西，所以比较泛用
		for (i = 0; i < num; i++)
		{
			TCHAR path_file[256];//中间传输文件路径的东西，因为生命周期只有一个{}所以不用担心重定义。
			_stprintf_s(path_file, path, i);//传进来的文件路径是带%lu的，所以这里就可以比较好的读入图片文件了
			//这里要开内存给每个图片。
			//IMAGE * frame = (IMAGE *)malloc((size_t)(136));//开一个动态内存给一帧的图片。
			//即使按sizeof读的136分配内存，这里还是，额内存不够。。。sizeof只读静态内存，这class里恐怕有混入动态内存导致读错吧。。
			//c++的东西还是只能用c++的工具来开内存啊。。
			//c++的内存分配是基于具体的类型进行的。所以malloc这种要手动定义开的内存的东西。。就被淘汰了。。。
			IMAGE* frame = new IMAGE();//这个()里面也可以填值，就是在用new开内存初始化IMAGE时就能做的。
			//这个IMAGE()应该是IMAGE类构造函数的一个版本。
			//new就是能适配IMAGE存进去的大小，进行分配内存的调整。malloc就比较塑性了。。大小难动啊。
			if (frame == NULL)
			{
				printf("Malloc fall!\n");
				exit(-1);
			}
			Sci.push_back(frame);//把新开的动态内存的地址追加到frame_list的容器中
			
			loadimage(Sci[i], path_file);//这里把path_file这个路径下的图片加载到frame_list的一格一格里面。
			if (damageable)
			{
				Sci_hit.push_back(Hit_pic(frame));//要在图片分配内存之后再去追加，不然图片长宽未知。。。
			}
			if (enchantable)
			{
				Sci_glint.push_back(Glint_pic(frame));
			}
		}
	}

	Atlas::Atlas(const LPCTSTR& path, const LPCTSTR& glint_path, const size_t& num, bool damageable, bool enchantable)//这里把动画类的读字符串路径移植到这里来，主要是开始实现一种功能分离的效果
	{
		is_flipped = false;
		pGlint = new IMAGE;
		loadimage(pGlint,glint_path);//加载附魔光效覆盖图片。//这里内存会炸掉。。(访问NULL)
		auto i = num;//size_t是定义无符号长整型。不知道为啥都用这个。
		//因为用无符号的话比普通int有两倍的数据长度定义。(因为int有正负，这个没正负了，存的东西自然比int大两倍了)
		//这是C库里面定义的东西，所以比较泛用
		for (i = 0; i < num; i++)
		{
			TCHAR path_file[256];//中间传输文件路径的东西，因为生命周期只有一个{}所以不用担心重定义。
			_stprintf_s(path_file, path, i);//传进来的文件路径是带%lu的，所以这里就可以比较好的读入图片文件了
			//这里要开内存给每个图片。
			//IMAGE * frame = (IMAGE *)malloc((size_t)(136));//开一个动态内存给一帧的图片。
			//即使按sizeof读的136分配内存，这里还是，额内存不够。。。sizeof只读静态内存，这class里恐怕有混入动态内存导致读错吧。。
			//c++的东西还是只能用c++的工具来开内存啊。。
			//c++的内存分配是基于具体的类型进行的。所以malloc这种要手动定义开的内存的东西。。就被淘汰了。。。
			IMAGE* frame = new IMAGE();//这个()里面也可以填值，就是在用new开内存初始化IMAGE时就能做的。
			//这个IMAGE()应该是IMAGE类构造函数的一个版本。
			//new就是能适配IMAGE存进去的大小，进行分配内存的调整。malloc就比较塑性了。。大小难动啊。
			if (frame == NULL)
			{
				printf("Malloc fall!\n");
				exit(-1);
			}
			Sci.push_back(frame);//把新开的动态内存的地址追加到frame_list的容器中

			loadimage(Sci[i], path_file);//这里把path_file这个路径下的图片加载到frame_list的一格一格里面
			if (damageable)
			{
				Sci_hit.push_back(Hit_pic(frame));//要在图片分配内存之后再去追加，不然图片长宽未知。。。
			}
			if (enchantable)
			{
				Sci_glint.push_back(Glint_pic(frame));
			}
		}
	}

	Atlas::~Atlas()
	{
		size_t i = 0;
		for (i = 0; i < Sci.size(); i++)
		{
			delete (Sci[i]);
			if (Sci_hit.size())
			{
				delete (Sci_hit[i]);
			}//它现在要选择性的开hit的容器了，所以释放资源也要选择性。
			if (is_flipped)
			{
				delete (Flip_Sci[i]);
				if (Sci_hit.size())
				{
					delete (Flip_Sci_hit[i]);
				}
			}
		}
	}

	void Atlas::Flip_pic()
	{
		for (size_t i = 0; i < Sci.size(); i++)
		{
			auto frame = new IMAGE();

			if (frame == NULL)
			{
				printf("Malloc fall!\n");
				exit(-1);
			}

			Flip_Sci.push_back(frame);//给朝右的图片集开内存

			auto width = (*Sci[i]).getwidth();
			auto height = (*Sci[i]).getheight();

			Resize(Flip_Sci[i], width, height);

			//这个算是给这个IAMGE开一个缓冲区吧(这个开的其实是图片的内存。一开始对IMAGE定义的时候系统已经对这个类分配静态内存了，但[图片]这个数组在未用文件路径读入之前是未初始化的)
			//这里为它开了宽与高，相当于变相创建了这个图片数组的预先大小，是类似于 int a[width*height]; 这样的图片数组初定义(变量创建一类的吧)
			//这。就是所谓显示缓冲区?

			DWORD* buffer_right = GetImageBuffer(Flip_Sci[i]);
			DWORD* buffer_left = GetImageBuffer(Sci[i]);//这里取得两个图片的缓冲区指针，用来预备两个图片间的缓冲区构造。
			for (int y = 0; y < height; y++)//这里双层遍历数组来实现镜像倒置功能
			{
				for (int x = 0; x < width; x++)
				{
					//buffer_left[y][width -x-1] = buffer_right[y][x];//啊啊，这图片的像素点数组是线性的，它是个一维数组，却储存了一个二维平面的数据。。。。。
					buffer_right[y * width + width - x - 1] = buffer_left[x + y * width];
					//这个buffer_right的x是不用-1的，因为它是从0开始往后读的，它的上限已经限制了
					//这个buffer数组里的每个DWORD元素都是4个字节的结构体位变量(也就是每个点的颜色数据)。这个变量存放的是分别各自1字节的RGB颜色分量与一个Alpha通道值。
					//上面的操作就是取这个颜色点的值
				}
			}
			Flip_Sci_hit.push_back(Hit_pic(frame));
			Flip_Sci_glint.push_back(Glint_pic(frame));
		}
		is_flipped = true;
		return;
	}

	IMAGE*& Atlas::Glint_pic(IMAGE*& frame_sci)
	{
		IMAGE* frame_glint = new IMAGE;

		CINT HEIGHT = frame_sci->getheight();
		CINT WIDTH = frame_sci->getwidth();

		Resize(frame_glint,WIDTH,HEIGHT);

		DWORD* buffer_glint = GetImageBuffer(pGlint);//覆盖用图
		DWORD* buffer_sci = GetImageBuffer(frame_sci);//这里取得两个图片的缓冲区指针，用来预备两个图片间的缓冲区构造。
		DWORD* buffer_glint_obj = GetImageBuffer(frame_glint);//混合结果图

		static const double MIX_APHLA = 0.6;//用static享元整个类

		for (auto i = 0; i < HEIGHT; i++)//行迭代
		{
			for (auto j = 0; j < WIDTH; j++)
			{
				if (buffer_sci[i*WIDTH+j])//我这里是直接看如果这个格子的RGB值为0那它就算没有颜色
					//作者是看aphla值是否为0.。。
				{
					BYTE R = (BYTE)(MIX_APHLA*(buffer_sci[i * WIDTH + j] & 0xFF)+(1-MIX_APHLA)* (buffer_glint[i * WIDTH + j] & 0xFF));//内存中R的值好像是在B上面	
					WORD G = (WORD)(MIX_APHLA * (buffer_sci[i * WIDTH + j] & 0xFF00) + (1 - MIX_APHLA) * (buffer_glint[i * WIDTH + j] & 0xFF00));
					DWORD B = (DWORD)(MIX_APHLA * (buffer_sci[i * WIDTH + j] & 0xFF0000) + (1 - MIX_APHLA) * (buffer_glint[i * WIDTH + j] & 0xFF0000));//不过这样写，会有点失真。
					buffer_glint_obj[i * WIDTH + j] = ((0XFF000000) | R | G | B);//这个透明度要设为255(完全不透明，不然就是透明的，那。。它这个。。。就不显示啊。。)
				}//这些图形处理函数可能要单独调用，因为有时候它这个图集不需要这种处理。会浪费内存和处理进度
				//这些处理之后的图片好像用不了???(调试直接在putimage里面卡死。。)
				//额调试。。手慢一些好吧。。不然太快很容易直接崩掉。。
			}
		}

		return frame_glint;
	}

	IMAGE * & Atlas:: Hit_pic(IMAGE * &frame_sci)
	{
			auto frame_hit = new IMAGE();

			if (frame_hit == NULL)
			{
				printf("Malloc fall!\n");
				exit(-1);
			}

			//Flip_Sci.push_back(frame);//给朝右的图片集开内存

			auto width = frame_sci->getwidth();
			auto height = frame_sci->getheight();

			Resize(frame_hit, width, height);

			//这个算是给这个IAMGE开一个缓冲区吧(这个开的其实是图片的内存。一开始对IMAGE定义的时候系统已经对这个类分配静态内存了，但[图片]这个数组在未用文件路径读入之前是未初始化的)
			//这里为它开了宽与高，相当于变相创建了这个图片数组的预先大小，是类似于 int a[width*height]; 这样的图片数组初定义(变量创建一类的吧)
			//这。就是所谓显示缓冲区?

			DWORD RED_pix = BGR(RGB(200,0,0) | (((DWORD)(BYTE)200) << 24));
			//它这样先转成BYTE再转成WORD或者DWORD是为了方便检查。
			//这个RGB值在内存中是反过来的BGR。所以赋值的时候它要把原RGB值交换R与B才行
			//虽然RGB才占24个字节，但剩下8个字节其实是用来存Aplha透明度的。右移24格即可使用。
			DWORD* buffer_hit = GetImageBuffer(frame_hit);
			DWORD* buffer_sci = GetImageBuffer(frame_sci);//这里取得两个图片的缓冲区指针，用来预备两个图片间的缓冲区构造。
			for (int y = 0; y < height; y++)//这里双层遍历数组来实现镜像倒置功能
			{
				for (int x = 0; x < width; x++)
				{
					//buffer_left[y][width -x-1] = buffer_right[y][x];//啊啊，这图片的像素点数组是线性的，它是个一维数组，却储存了一个二维平面的数据。。。。。
					//buffer_right[y * width + width - x - 1] = buffer_left[x + y * width];
					//这个buffer_right的x是不用-1的，因为它是从0开始往后读的，它的上限已经限制了
					//这个buffer数组里的每个DWORD元素都是4个字节的结构体位变量(也就是每个点的颜色数据)。这个变量存放的是分别各自1字节的RGB颜色分量与一个Alpha通道值。
					//上面的操作就是取这个颜色点的值
					if (buffer_sci[y * width + x])//全为0就是(0,0,0)，那就是背景色了(纯透明色)
						//比较合理且好一点的思路是检查它的透明度是否为0即可。(有色透明度必不为0)
					{
						buffer_hit[y * width + x] = RED_pix;
					}
				}
			}
		return frame_hit;
	}

	const std::vector <IMAGE*> Atlas::Get_Sci()const
	{
		return Sci;
	}

	const std::vector <IMAGE*> Atlas::Get_Flip_Sci()const
	{
		if (is_flipped)
			return Flip_Sci;
		else
		{
			printf("Weather to flip it?\nPlease use Flip_pic to do it\n");
			return Flip_Sci;
		}

	}

	const std::vector <IMAGE*> Atlas::Get_Sci_hit()const
	{
		return Sci_hit;
	}

	const std::vector <IMAGE*> Atlas::Get_Flip_Sci_hit()const
	{
		return Flip_Sci_hit;
	}

	const std::vector <IMAGE*>  Atlas::Get_Sci_glint()const
	{
		return Sci_glint;
	}

	const std::vector <IMAGE*>  Atlas::Get_Flip_Sci_glint()const
	{
		return Flip_Sci_glint;
	}

//loadimage(&shadow_p1, L"test1/shadow_p1.png");//全局变量区不能写函数操作????
//好像是只能声明，定义函数，类，变量之类。。函数操作这种好像只能在具体对象或者函数体内部操作。。。

/*
class Enemy_picture
{
	public:
		Enemy_picture(const LPCTSTR& path, const size_t& num)//这里把动画类的读字符串路径移植到这里来，主要是开始实现一种功能分离的效果
		{
			shadow_e1 = new IMAGE;
			loadimage(shadow_e1, L"test1/shadow_p1.png");
			//加载阴影。这个IMAGE好像还要一个内存，不能就这么指针发过去加载，毕竟是缓冲区这类的东西,它也没被分配内存啊。。要先new一个IMAGE类。

			auto i = num;//size_t是定义无符号长整型。不知道为啥都用这个。
			//因为用无符号的话比普通int有两倍的数据长度定义。(因为int有正负，这个没正负了，存的东西自然比int大两倍了)
			//这是C库里面定义的东西，所以比较泛用
			for (i = 0; i < num; i++)
			{
				TCHAR path_file[256];//中间传输文件路径的东西，因为生命周期只有一个{}所以不用担心重定义。
				_stprintf_s(path_file, path, i);//传进来的文件路径是带%lu的，所以这里就可以比较好的读入图片文件了
				//这里要开内存给每个图片。
				//IMAGE * frame = (IMAGE *)malloc((size_t)(136));//开一个动态内存给一帧的图片。
				//即使按sizeof读的136分配内存，这里还是，额内存不够。。。sizeof只读静态内存，这class里恐怕有混入动态内存导致读错吧。。
				//c++的东西还是只能用c++的工具来开内存啊。。
				//c++的内存分配是基于具体的类型进行的。所以malloc这种要手动定义开的内存的东西。。就被淘汰了。。。
				IMAGE* frame = new IMAGE();//这个()里面也可以填值，就是在用new开内存初始化IMAGE时就能做的。
				//这个IMAGE()应该是IMAGE类构造函数的一个版本。
				//new就是能适配IMAGE存进去的大小，进行分配内存的调整。malloc就比较塑性了。。大小难动啊。
				if (frame == NULL)
				{
					printf("Malloc fall!\n");
					exit(-1);
				}
				enemy_p_left.push_back(frame);//把新开的动态内存的地址追加到frame_list的容器中
				loadimage(enemy_p_left[i], path_file);//这里把path_file这个路径下的图片加载到frame_list的一格一格里面。
				

				frame = NULL;//临时帧指针置空。后面再用来拷一份朝右的图片副本。

				frame = new IMAGE();

				if (frame == NULL)
				{
					printf("Malloc fall!\n");
					exit(-1);
				}

				enemy_p_right.push_back(frame);//给朝右的图片集开内存

				auto width = (*enemy_p_left[i]).getwidth();
				auto height = (*enemy_p_left[i]).getheight();

				Resize(enemy_p_right[i], width, height);

				//这个算是给这个IAMGE开一个缓冲区吧(这个开的其实是图片的内存。一开始对IMAGE定义的时候系统已经对这个类分配静态内存了，但[图片]这个数组在未用文件路径读入之前是未初始化的)
				//这里为它开了宽与高，相当于变相创建了这个图片数组的预先大小，是类似于 int a[width*height]; 这样的图片数组初定义(变量创建一类的吧)
				//这。就是所谓显示缓冲区?

				DWORD* buffer_right = GetImageBuffer(enemy_p_right[i]);
				DWORD* buffer_left = GetImageBuffer(enemy_p_left[i]);//这里取得两个图片的缓冲区指针，用来预备两个图片间的缓冲区构造。
				for (int y = 0; y < height; y++)//这里双层遍历数组来实现镜像倒置功能
				{
					for (int x = 0; x < width; x++)
					{
						//buffer_left[y][width -x-1] = buffer_right[y][x];//啊啊，这图片的像素点数组是线性的，它是个一维数组，却储存了一个二维平面的数据。。。。。
						buffer_right[y * width + width - x - 1] = buffer_left[x + y * width];
						//这个buffer_right的x是不用-1的，因为它是从0开始往后读的，它的上限已经限制了
						//这个buffer数组里的每个DWORD元素都是4个字节的结构体位变量(也就是每个点的颜色数据)。这个变量存放的是分别各自1字节的RGB颜色分量与一个Alpha通道值。
						//上面的操作就是取这个颜色点的值
					}
				}
			}
		}

		~Enemy_picture()
		{
			size_t i = 0;
			for (i = 0; i < enemy_p_left.size(); i++)
			{
				delete (enemy_p_left[i]);
				delete (enemy_p_right[i]);
			}
		}

		const vector <IMAGE *> Get_left_p()const
		{
			return enemy_p_left;
		}

		const vector <IMAGE*> Get_right_p()const
		{
			return enemy_p_right;
		}

		IMAGE* Get_shadow()const
		{
			return shadow_e1;
		}
		//三个接口。
	private:
		IMAGE *shadow_e1;

		vector <IMAGE* > enemy_p_left;
		vector <IMAGE* > enemy_p_right;
};
*/

//怪了，VC++6.0里面这个是不可以用的(&的模版在VC++6.0里面太老了吗。。。引用传参不能传常数????)
	
//初始加载图片资源，这里只要加载一次啊，之后飞指针调用即可。
	//想了想图片。。这也不用释放内存啊。。一直都在用的东西，静态变量更方便吧其实。。
	//这个东西不如当全局变量，方便调用了属于是

/*
class Player_picture
{
public:
	Player_picture(const LPCTSTR & path, const size_t& num)//这里把动画类的读字符串路径移植到这里来，主要是开始实现一种功能分离的效果
	{
		shadow_p1 = new IMAGE;
		loadimage(shadow_p1, L"test1/shadow_p1.png");
		//加载阴影。

		auto i = num;//size_t是定义无符号长整型。不知道为啥都用这个。
		//因为用无符号的话比普通int有两倍的数据长度定义。(因为int有正负，这个没正负了，存的东西自然比int大两倍了)
		//这是C库里面定义的东西，所以比较泛用
		for (i = 0; i < num; i++)
		{
			TCHAR path_file[256];//中间传输文件路径的东西，因为生命周期只有一个{}所以不用担心重定义。
			_stprintf_s(path_file, path, i);//传进来的文件路径是带%lu的，所以这里就可以比较好的读入图片文件了
			//这里要开内存给每个图片。
			//IMAGE * frame = (IMAGE *)malloc((size_t)(136));//开一个动态内存给一帧的图片。
			//即使按sizeof读的136分配内存，这里还是，额内存不够。。。sizeof只读静态内存，这class里恐怕有混入动态内存导致读错吧。。
			//c++的东西还是只能用c++的工具来开内存啊。。
			//c++的内存分配是基于具体的类型进行的。所以malloc这种要手动定义开的内存的东西。。就被淘汰了。。。
			IMAGE* frame = new IMAGE();//这个()里面也可以填值，就是在用new开内存初始化IMAGE时就能做的。
			//这个IMAGE()应该是IMAGE类构造函数的一个版本。
			//new就是能适配IMAGE存进去的大小，进行分配内存的调整。malloc就比较塑性了。。大小难动啊。
			if (frame == NULL)
			{
				printf("Malloc fall!\n");
				exit(-1);
			}
			player_p_left.push_back(frame);//把新开的动态内存的地址追加到frame_list的容器中
			loadimage(player_p_left[i], path_file);//这里把path_file这个路径下的图片加载到frame_list的一格一格里面。


			frame = NULL;//临时帧指针置空。后面再用来拷一份朝右的图片副本。

			frame = new IMAGE();

			if (frame == NULL)
			{
				printf("Malloc fall!\n");
				exit(-1);
			}

			player_p_right.push_back(frame);//给朝右的图片集开内存

			auto width = (*player_p_left[i]).getwidth();
			auto height = (*player_p_left[i]).getheight();

			Resize(player_p_right[i], width, height);

			//这个算是给这个IAMGE开一个缓冲区吧(这个开的其实是图片的内存。一开始对IMAGE定义的时候系统已经对这个类分配静态内存了，但[图片]这个数组在未用文件路径读入之前是未初始化的)
			//这里为它开了宽与高，相当于变相创建了这个图片数组的预先大小，是类似于 int a[width*height]; 这样的图片数组初定义(变量创建一类的吧)
			//这。就是所谓显示缓冲区?

			DWORD* buffer_right = GetImageBuffer(player_p_right[i]);
			DWORD* buffer_left = GetImageBuffer(player_p_left[i]);//这里取得两个图片的缓冲区指针，用来预备两个图片间的缓冲区构造。
			for (int y = 0; y < height; y++)//这里双层遍历数组来实现镜像倒置功能
			{
				for (int x = 0; x < width; x++)
				{
					//buffer_left[y][width -x-1] = buffer_right[y][x];//啊啊，这图片的像素点数组是线性的，它是个一维数组，却储存了一个二维平面的数据。。。。。
					buffer_right[y * width + width - x - 1] = buffer_left[x + y * width];
					//这个buffer_right的x是不用-1的，因为它是从0开始往后读的，它的上限已经限制了
					//这个buffer数组里的每个DWORD元素都是4个字节的结构体位变量(也就是每个点的颜色数据)。这个变量存放的是分别各自1字节的RGB颜色分量与一个Alpha通道值。
					//上面的操作就是取这个颜色点的值
				}
			}
		}
	}

	~Player_picture()
	{
		size_t i = 0;
		for (i = 0; i < player_p_left.size(); i++)
		{
			delete (player_p_left[i]);
			delete (player_p_right[i]);
		}
	}

	const vector <IMAGE*> Get_left_p()const
	{
		return player_p_left;
	}

	const vector <IMAGE*> Get_right_p()const
	{
		return player_p_right;
	}

	IMAGE* Get_shadow()const
	{
		return shadow_p1;
	}
	//三个接口。
private:
	IMAGE* shadow_p1;

	vector <IMAGE* > player_p_left;
	vector <IMAGE* > player_p_right;
};
*/


//class Animation;

//动画类的思路到这里就要改进了。
//这样每次加载一个敌人都要加载一组图片，显然很占内存。所以现在我们有一种享元模式，就是先把图片加载出来作为一个结构体或者类,在有动画加载需要的时候调用就可以了

	Animation::Animation(const  std::vector <IMAGE *>& pIM_left, const  std::vector <IMAGE*>& pIM_right, const int & interval)//定义动画帧数量在这里已经完成了。
	{//interval也就是动画固定的间隔在初始加载动画时已经定义，它在class里面是一个私有成员可以自由使用。
		interval_ms = interval;//这里在公有函数中修改这个类的动画每帧间隔时间。
		//接下来开始把图片加载进去。
		
		frame_list_left = pIM_left;//这里就是取了那个图片组容器的地址过来。
		frame_list_right = pIM_right;//这里就是取了那个图片组容器的地址过来。
		
	}

	Animation::Animation()
	{
	}
	
	void Animation::load_Animation(const  std::vector <IMAGE*>& pIM_left, const  std::vector <IMAGE*>& pIM_right, const int& interval)//定义动画帧数量在这里已经完成了。
	{//interval也就是动画固定的间隔在初始加载动画时已经定义，它在class里面是一个私有成员可以自由使用。
		interval_ms = interval;//这里在公有函数中修改这个类的动画每帧间隔时间。
		frame_list_left = pIM_left;//这里就是取了那个图片组容器的地址过来。
		frame_list_right = pIM_right;//这里就是取了那个图片组容器的地址过来。
	}

	Animation::~Animation()//这东西最后是把那些图片资源开的内存放掉，这是一个析构函数，在这个Animation类生命周期结束后自动执行。主要就是在这里释放掉这个类开的内存
	{//不过也可以来执行这个类在生命最后一刻需要执行的东西。(这是无参也无返回值的啊)
		//这里不能delete那些容器里的指针，因为它们指向的东西是图片。。删了就没图片了。。
	}
	//-----------------------------------非常神奇的索引帧迭代重置思路-------------------------------------//
	CINT Animation::Play(const int & x, const int & y, const int & delta,const bool & onto_left,bool is_recycle)//它这里的play函数是独立控制动画播放的
	{
		timer1 += delta;//这个delta可能在外部传入当前循环的运行时间，，以此实现[计时器]功能
		//printf("%d\n",timer);//一直出0。啊
		if (timer1 >= interval_ms)//如果当下距离上一次调用play来改变当前动画帧已经过去了interval_ms这么长的时间，那么就切换一帧
		{
			timer1 = 0;//更新这个动画计时器
			if ((idx_frame + 1) == (frame_list_left.size()) && !is_recycle)
			{
				idx_frame = 0;
			}//这种是直接返回最后一帧。
			else
			{
				idx_frame = (idx_frame + 1) % (frame_list_left.size());//这个操作符是从右往左走的，所以idx_frame会先加一,然后再取余后判断其保留本位还是为0，这样就可以使其一直在0-size-0这个闭环内进行				 
			}
		}

		if (onto_left == true)
		{
			putimage_alpha(x, y, frame_list_left[idx_frame]);//把当前索引帧对应的那张图片绘制出来
		}
		else
		{
			putimage_alpha(x, y, frame_list_right[idx_frame]);//这样左右的帧在切换时还能做到无缝衔接，因为共用一个帧索引。
		}

		return idx_frame;
	}

	void Animation::Play_idx(const int& x, const int& y, const bool& onto_left, CINT idx)
	{
		if (onto_left == true)
		{
			//printf("ddd\n");
			putimage_alpha(x, y, frame_list_left[idx]);//把当前索引帧对应的那张图片绘制出来
		}
		else
		{
			//printf("hhh\n");
			putimage_alpha(x, y, frame_list_right[idx]);//这样左右的帧在切换时还能做到无缝衔接，因为共用一个帧索引。
		}
		return;
	}

	void Animation::Play_glint(CINT & IDX, const bool& onto_left, const POINT& pos)
	{
		//因此没法直接对图片进行操作了(在上面用库函数画东西。。)
		/*
		if (onto_left)
		{
			SetWorkingImage(frame_list_left[IDX]);
		}
		else
		{
			SetWorkingImage(frame_list_right[IDX]);
		}
		//这么写不行，它绘图区作为主工作绘图区后，那张图片会被画完，导致其上的内容被改变，最后就啥都没有了。。。
		
		//IMAGE* pT = new IMAGE();
		//pT = frame_list_right[IDX];
		//setbkmode();
		setfillcolor(BLUE);
		//这填充色。。没体现出来???
		//画全屏时，那个扫描线是可以正常运行的。
		//猜想是不是它扫描线把原图上面东西给擦掉了???
		//经过测试，这个应该是因为它这个扫描线画在原图的每帧上面，把原来的内容覆盖了
		//又因为putimage_alpha与putimage的绘图原理不同，它覆盖的地方的Alpha通道的值被改了导致其绘制不出来。。。
		solidrectangle(0, idx_glint, frame_list_left[IDX]->getwidth(), idx_glint+3);
		
		SetWorkingImage(NULL);
		*/
		//IMAGE Img_t;
		DWORD* pSc = NULL;//获取缓冲区指针
		
		CINT PIC_WIDTH = frame_list_left[IDX]->getwidth();
		CINT PIC_HEIGHT = frame_list_left[IDX]->getheight();

		CFLOAT MIX = 0.25F;//混合比率
		CFLOAT HIGH_LIGHT = 0.50F;
		//亮度阈值,原先那个模拟冰面的是0.84F，因为图太花所以这里使用小一点的阈值

		CINT BAND_WIDTH = 4;
	
		IMAGE  pN ;//这样算是分配内存了吗???
		//不算。
		Resize(&pN,  PIC_WIDTH,PIC_HEIGHT );
		//还是要创建一个缓冲区好吧。。
		/*
		SetWorkingImage(&pN);
		setbkmode(TRANSPARENT);
		SetWorkingImage(NULL);
		*/
		DWORD* pNew = GetImageBuffer(&pN);
		//缓冲区里用RGB，但内存里用BGR
		//Resize();
		
		//这里实现的是从上到下的线性扫描。
		/*
		for (auto i = 0; i < PIC_WIDTH-1; i++)
		{
			for (auto j = 0; j < TIE_WIDTH; j++)
			{
				if (pSc[(idx_glint+j) * PIC_WIDTH + i])
				{
					BYTE R = (BYTE)GetBValue(pSc[(idx_glint + j) * PIC_WIDTH + i]);//这里取B但右移16位显然是取R。。。
					BYTE G = (BYTE)GetGValue(pSc[(idx_glint + j) * PIC_WIDTH + i]);
					BYTE B = (BYTE)GetRValue(pSc[(idx_glint + j) * PIC_WIDTH + i]);
					//DWORD COLOR = ();
					if ((R / 255.0F) * 0.2126F + (G / 255.0F) * 0.7152F + (B / 255.0F) * 0.0722F > HIGH_LIGHT)//这里头的每个小数是亮度贡献率系数
					{
						pNew[(idx_glint + j) * PIC_WIDTH + i] = 0XFF00B0FF;//这样实现了类似冰锥动态高光的效果。(有点不太明显似乎???)
					}
					//以下只是实现了简单的扫描线。
					
					pNew[idx_glint * PIC_WIDTH + i] = 0XAF00FFB0;
					//这里可以看到，缓冲区的低两位是B，说明它用的是RGB
					//这个透明通道Alpha值似乎只能写0或FF不然它就是黑色。。
					//额好吧并非。。。它这个透明度是0-255,255是全不透明，0是全透明。
					pNew[(idx_glint + 1) * PIC_WIDTH + i] = 0XAF00FFB0;
					pNew[(idx_glint+2) * PIC_WIDTH + i] = 0XAF00FFB0;
					pNew[(idx_glint+3) * PIC_WIDTH + i] = 0XAF00FFB0;
					
					//现在来实现有亮度混色的扫描线
				}
			}
		}

		idx_glint= (idx_glint++) % (PIC_HEIGHT- BAND_WIDTH);

		*/
		//现在来实现斜向扫描。
		if (onto_left)
		{
			pSc = GetImageBuffer(frame_list_left[IDX]);
			//Img_t = *frame_list_left[IDX];//这里不能共享指针。。。这样会把享元的图片给改写了hhhhh
			/*
			for (auto i = idx_glint; i >= 0; i--)//从右上角开始读取
			{
				for (auto j = 0; j < BAND_WIDTH; j++)//画横向条带
				{
					if (  (0 <= j ) && (j <= PIC_WIDTH-1) && pSc[(idx_glint + j) * PIC_WIDTH + i])
					{
						BYTE R = (BYTE)GetBValue(pSc[(idx_glint + j) * PIC_WIDTH + i]);//这里取B但右移16位显然是取R。。。
						BYTE G = (BYTE)GetGValue(pSc[(idx_glint + j) * PIC_WIDTH + i]);
						BYTE B = (BYTE)GetRValue(pSc[(idx_glint + j) * PIC_WIDTH + i]);

						if ((R / 255.0F) * 0.2126F + (G / 255.0F) * 0.7152F + (B / 255.0F) * 0.0722F > HIGH_LIGHT)//这里头的每个小数是亮度贡献率系数
						{
							pNew[(idx_glint + j) * PIC_WIDTH + i] |= 0XFFFFFFFF;//这样实现了类似冰锥动态高光的效果。(有点不太明显似乎???)
							//额条带写宽了之后就明显了
						}

					}
				}
			}
			*/
			if (idx_glint < PIC_HEIGHT / 2)
			{
				int k = 0;//这个for第一部分只能初始化一个变量
				for (int i = idx_glint * 2; (k < idx_glint * 2); i--, k++)
					//这么写，它高光是两股向中间合并。。。
					//i为x轴索引,k为y轴索引
				{//为什么走半张图就不走了????
					//i到16以上之后，k最多只能走16格导致其根本不能绘制完全图(如果for判断里写 i<PIC_WIDTH && k < idx_glint 的话)。

					for (auto j = 0; j < BAND_WIDTH; j++)//画横向条带
					{
						if ((0 <= (i + j)) && ((i + j) <= (PIC_WIDTH - 1)) && pSc[k * PIC_WIDTH + i + j])
						{
							BYTE R = (BYTE)GetBValue(pSc[k * PIC_WIDTH + i + j]);//这里取B但右移16位显然是取R。。。
							BYTE G = (BYTE)GetGValue(pSc[k * PIC_WIDTH + i + j]);
							BYTE B = (BYTE)GetRValue(pSc[k * PIC_WIDTH + i + j]);

							if ((R / 255.0F) * 0.2126F + (G / 255.0F) * 0.7152F + (B / 255.0F) * 0.0722F > HIGH_LIGHT)//这里头的每个小数是亮度贡献率系数
							{
								pNew[k * PIC_WIDTH + i + j] |= 0XFFFFFFFF;//这样实现了类似冰锥动态高光的效果。(有点不太明显似乎???)
								//额条带写宽了之后就明显了
							}

							//pNew[k * PIC_WIDTH + i + j] |= 0XFFFFFFFF;

						}
					}

					/*
					if (pSc[k * PIC_WIDTH + i] != 0)//到这儿似乎就会崩掉???不知为何
					{
						BYTE R = (BYTE)GetBValue(pSc[k * PIC_WIDTH + i]);//这里取B但右移16位显然是取R。。。
						BYTE G = (BYTE)GetGValue(pSc[k * PIC_WIDTH + i]);
						BYTE B = (BYTE)GetRValue(pSc[k * PIC_WIDTH + i]);


						if ((R / 255.0F) * 0.2126F + (G / 255.0F) * 0.7152F + (B / 255.0F) * 0.0722F > HIGH_LIGHT)//这里头的每个小数是亮度贡献率系数
						{
							pNew[k * PIC_WIDTH + i] |= 0XFFFFFFFF;//这样实现了类似冰锥动态高光的效果。(有点不太明显似乎???)
							//额条带写宽了之后就明显了
						}

						pNew[k * PIC_WIDTH + i] |= 0XFFFFFFFF;

					}
					*/
				}
				//rintf("%d\n", k);//k为什么会倒退回来????
			}
			else
			{
				int k = 2 * idx_glint - PIC_HEIGHT;//这个for第一部分只能初始化一个变量
				for (int i = PIC_WIDTH-1; (k < PIC_HEIGHT); i--, k++)
					//这么写，它高光是两股向中间合并。。。
					//i为x轴索引,k为y轴索引
				{//为什么走半张图就不走了????
					//i到16以上之后，k最多只能走16格导致其根本不能绘制完全图(如果for判断里写 i<PIC_WIDTH && k < idx_glint 的话)。

					for (auto j = 0; j < BAND_WIDTH; j++)//画横向条带
					{
						if ((0 <= (i + j)) && ((i + j) <= (PIC_WIDTH - 1)) && pSc[k * PIC_WIDTH + i + j])
						{
							BYTE R = (BYTE)GetBValue(pSc[k * PIC_WIDTH + i + j]);//这里取B但右移16位显然是取R。。。
							BYTE G = (BYTE)GetGValue(pSc[k * PIC_WIDTH + i + j]);
							BYTE B = (BYTE)GetRValue(pSc[k * PIC_WIDTH + i + j]);

							if ((R / 255.0F) * 0.2126F + (G / 255.0F) * 0.7152F + (B / 255.0F) * 0.0722F > HIGH_LIGHT)//这里头的每个小数是亮度贡献率系数
							{
								pNew[k * PIC_WIDTH + i + j] |= 0XFFFFFFFF;//这样实现了类似冰锥动态高光的效果。(有点不太明显似乎???)
								//额条带写宽了之后就明显了
							}

							//pNew[k * PIC_WIDTH + i + j] |= 0XFFFFFFFF;

						}
					}

					/*
					if (pSc[k * PIC_WIDTH + i] != 0)//到这儿似乎就会崩掉???不知为何,额现在看来是因为图像数组访问破限
					{
						BYTE R = (BYTE)GetBValue(pSc[k * PIC_WIDTH + i]);//这里取B但右移16位显然是取R。。。
						BYTE G = (BYTE)GetGValue(pSc[k * PIC_WIDTH + i]);
						BYTE B = (BYTE)GetRValue(pSc[k * PIC_WIDTH + i]);


						if ((R / 255.0F) * 0.2126F + (G / 255.0F) * 0.7152F + (B / 255.0F) * 0.0722F > HIGH_LIGHT)//这里头的每个小数是亮度贡献率系数
						{
							pNew[k * PIC_WIDTH + i] |= 0XFFFFFFFF;//这样实现了类似冰锥动态高光的效果。(有点不太明显似乎???)
							//额条带写宽了之后就明显了
						}

						pNew[k * PIC_WIDTH + i] |= 0XFFFFFFFF;

					}
					*/
				}
				//printf("%d\n", k);//k为什么会倒退回来????
			}


			//Img_t=*frame_list_right[IDX];
		
		}
		else
		{
			pSc = GetImageBuffer(frame_list_right[IDX]);
			
			if (idx_glint < PIC_HEIGHT/2)
			{
				int k = 0;//这个for第一部分只能初始化一个变量
				for (int i = PIC_WIDTH - idx_glint*2 - 1; (k < idx_glint*2); i++, k++)
					//这么写，它高光是两股向中间合并。。。
					//i为x轴索引,k为y轴索引
				{//为什么走半张图就不走了????
					//i到16以上之后，k最多只能走16格导致其根本不能绘制完全图(如果for判断里写 i<PIC_WIDTH && k < idx_glint 的话)。
					
					for (auto j = 0; j < BAND_WIDTH; j++)//画横向条带
					{
						if ((0 <= (i + j)) && ((i + j) <= (PIC_WIDTH - 1)) && pSc[k * PIC_WIDTH + i + j])
						{
							BYTE R = (BYTE)GetBValue(pSc[k * PIC_WIDTH + i + j]);//这里取B但右移16位显然是取R。。。
							BYTE G = (BYTE)GetGValue(pSc[k * PIC_WIDTH + i + j]);
							BYTE B = (BYTE)GetRValue(pSc[k * PIC_WIDTH + i + j]);

							if ((R / 255.0F) * 0.2126F + (G / 255.0F) * 0.7152F + (B / 255.0F) * 0.0722F > HIGH_LIGHT)//这里头的每个小数是亮度贡献率系数
							{
								pNew[k * PIC_WIDTH + i + j] |= 0XFFFFFFFF;//这样实现了类似冰锥动态高光的效果。(有点不太明显似乎???)
								//额条带写宽了之后就明显了
							}

							//pNew[k * PIC_WIDTH + i + j] |= 0XFFFFFFFF;

						}
					}
					
					/*
					if (pSc[k * PIC_WIDTH + i] != 0)//到这儿似乎就会崩掉???不知为何
					{
						BYTE R = (BYTE)GetBValue(pSc[k * PIC_WIDTH + i]);//这里取B但右移16位显然是取R。。。
						BYTE G = (BYTE)GetGValue(pSc[k * PIC_WIDTH + i]);
						BYTE B = (BYTE)GetRValue(pSc[k * PIC_WIDTH + i]);

						
						if ((R / 255.0F) * 0.2126F + (G / 255.0F) * 0.7152F + (B / 255.0F) * 0.0722F > HIGH_LIGHT)//这里头的每个小数是亮度贡献率系数
						{
							pNew[k * PIC_WIDTH + i] |= 0XFFFFFFFF;//这样实现了类似冰锥动态高光的效果。(有点不太明显似乎???)
							//额条带写宽了之后就明显了
						}
						
						pNew[k * PIC_WIDTH + i] |= 0XFFFFFFFF;

					}
					*/
				}
				//rintf("%d\n", k);//k为什么会倒退回来????
			}
			else
			{
				int k = 2*idx_glint-PIC_HEIGHT;//这个for第一部分只能初始化一个变量
				for (int i = 0; (k < PIC_HEIGHT); i++, k++)
					//这么写，它高光是两股向中间合并。。。
					//i为x轴索引,k为y轴索引
				{//为什么走半张图就不走了????
					//i到16以上之后，k最多只能走16格导致其根本不能绘制完全图(如果for判断里写 i<PIC_WIDTH && k < idx_glint 的话)。
					
					for (auto j = 0; j < BAND_WIDTH; j++)//画横向条带
					{
						if ((0 <= (i + j)) && ((i + j) <= (PIC_WIDTH-1)) && pSc[k * PIC_WIDTH +i + j])
						{
							BYTE R = (BYTE)GetBValue(pSc[k * PIC_WIDTH + i + j]);//这里取B但右移16位显然是取R。。。
							BYTE G = (BYTE)GetGValue(pSc[k * PIC_WIDTH + i + j]);
							BYTE B = (BYTE)GetRValue(pSc[k * PIC_WIDTH + i + j]);

							if ((R / 255.0F) * 0.2126F + (G / 255.0F) * 0.7152F + (B / 255.0F) * 0.0722F > HIGH_LIGHT)//这里头的每个小数是亮度贡献率系数
							{
								pNew[k * PIC_WIDTH + i + j] |= 0XFFFFFFFF;//这样实现了类似冰锥动态高光的效果。(有点不太明显似乎???)
								//额条带写宽了之后就明显了
							}

							//pNew[k * PIC_WIDTH + i + j] |= 0XFFFFFFFF;

						}
					}
					
					/*
					if (pSc[k * PIC_WIDTH + i] != 0)//到这儿似乎就会崩掉???不知为何,额现在看来是因为图像数组访问破限
					{
						BYTE R = (BYTE)GetBValue(pSc[k * PIC_WIDTH + i]);//这里取B但右移16位显然是取R。。。
						BYTE G = (BYTE)GetGValue(pSc[k * PIC_WIDTH + i]);
						BYTE B = (BYTE)GetRValue(pSc[k * PIC_WIDTH + i]);

						
						if ((R / 255.0F) * 0.2126F + (G / 255.0F) * 0.7152F + (B / 255.0F) * 0.0722F > HIGH_LIGHT)//这里头的每个小数是亮度贡献率系数
						{
							pNew[k * PIC_WIDTH + i] |= 0XFFFFFFFF;//这样实现了类似冰锥动态高光的效果。(有点不太明显似乎???)
							//额条带写宽了之后就明显了
						}
						
						pNew[k * PIC_WIDTH + i] |= 0XFFFFFFFF;

					}
					*/
				}
				//printf("%d\n", k);//k为什么会倒退回来????
			}

				
			//Img_t=*frame_list_right[IDX];
		}
		
		putimage_alpha(pos.x,pos.y,&pN);//这个东西要求你的图片上面的像素有alpha通道值才可以绘制。
		idx_glint= (idx_glint++) % (PIC_HEIGHT- 1);//牵引单元更新
		//printf("%d\n",idx_glint);
		//delete pT;
	}

	void Animation::Play_idx_t(const int& x, const int& y, const int& delta, const bool& onto_left, CINT idx)
	{
		timer2 += delta;//这个delta可能在外部传入当前循环的运行时间，，以此实现[计时器]功能
		//printf("%d\n",timer);//一直出0。啊
		if (timer2 >= interval_ms)//如果当下距离上一次调用play来改变当前动画帧已经过去了interval_ms这么长的时间，那么就切换一帧
		{
			timer2 = 0;//更新这个动画计时器
			//idx_frame = (idx_frame + 1) % (frame_list_left.size());//这个操作符是从右往左走的，所以idx_frame会先加一,然后再取余后判断其保留本位还是为0，这样就可以使其一直在0-size-0这个闭环内进行				 
		}

		if (onto_left == true)
		{
			putimage_alpha(x, y, frame_list_left[idx]);//把当前索引帧对应的那张图片绘制出来
		}
		else
		{
			putimage_alpha(x, y, frame_list_right[idx]);//这样左右的帧在切换时还能做到无缝衔接，因为共用一个帧索引。
		}
		return;
	}

	CINT Animation::Get_anim_num()const
	{
		return (frame_list_right.size());
	}
Scene::Scene(const LPCTSTR & bk_path, const LPCTSTR & bk_start_path)
{
	loadimage(&background,bk_path);
	loadimage(&background_start, bk_start_path);
	background_region.left = 0;
	background_region.top = 0;
	background_region.right = screen_x;
	background_region.bottom = screen_y;
}

std::vector <Bullet*>& Scene::Get_scene_bullet()
{
	return Scene_bullet_p;
}

std::vector <Bullet*>& Scene::Get_scene_bullet_enemy()
{
	return Scene_bullet_e;
}

void Scene::draw_bullet()const
{
	if (!Scene_bullet_p.empty())
	{
		size_t len = Scene_bullet_p.size();
		for (size_t i = 0; i < len; i++)
		{
			Scene_bullet_p[i]->draw();
		}
	}
	if (!Scene_bullet_e.empty())
	{
		size_t len = Scene_bullet_e.size();
		for (size_t i = 0; i < len; i++)
		{
			Scene_bullet_e[i]->draw();
		}
	}
	return;
}

void Scene::clear_bullet()
{
	for (auto i = 0; i < Scene_bullet_p.size(); i++)
	{
		bool is_out_x = (0 > Scene_bullet_p[i]->bullet_pos.x || screen_x < Scene_bullet_p[i]->bullet_pos.x);
		bool is_out_y = (0 > Scene_bullet_p[i]->bullet_pos.y || screen_y < Scene_bullet_p[i]->bullet_pos.y);
		if (is_out_y || is_out_x)
		{
			delete Scene_bullet_p[i];
			std::swap(Scene_bullet_p[i], Scene_bullet_p.back());
			Scene_bullet_p.pop_back();
		}
	}
	for (auto i = 0; i < Scene_bullet_e.size(); i++)
	{
		bool is_out_x = (0 > Scene_bullet_e[i]->bullet_pos.x || screen_x < Scene_bullet_e[i]->bullet_pos.x);
		bool is_out_y = (0 > Scene_bullet_e[i]->bullet_pos.y || screen_y < Scene_bullet_e[i]->bullet_pos.y);
		if (is_out_y || is_out_x)
		{
			delete Scene_bullet_e[i];
			std::swap(Scene_bullet_e[i], Scene_bullet_e.back());
			Scene_bullet_e.pop_back();
		}
	}
	return;
}

Scene::~Scene()
{
	for (auto i = 0; i < Scene_bullet_p.size(); i++)
		delete Scene_bullet_p[i];
	for (auto i = 0; i < Scene_bullet_e.size(); i++)
		delete Scene_bullet_e[i];
}
void Scene::draw_string(const LPCTSTR& buffer)
{
	LOGFONT F;//这东西好像动不了，要自己去当前字体形式去改。
	gettextstyle(&F);//取当前字体属性
	F.lfHeight = 28;//这值好像最小是16左右
	F.lfQuality = NONANTIALIASED_QUALITY;
	F.lfWeight = 1000;
	F.lfCharSet = GREEK_CHARSET;
	settextstyle(&F);
	settextcolor(RGB(255, 255, 255));
	//下面这个没封装完啊，有居中啊之类的文字图像处理逻辑没写啊
	//outtextxy(button_region.left+10, 5+ button_region.top, buffer);
	DrawTextW(GetImageHDC(NULL), buffer, -1, (&background_region), DT_CENTER | DT_TOP);
	//这里用了个windowsAPI来实现。
	return;
}
void Scene::Set_region()
{
	background_region ={0,0,screen_x,screen_y};
	return;
}
void Scene::draw_bk()const
{
	if (ms == MS::START )
	{
		putimage(0, 0, &background_start);//输出背景图片
	}
	else if(ms == MS::IN_GAME || ms == MS::SELECT)
	{
		putimage(0, 0, &background);//输出背景图片
	}
	return;
}
	//Bullet::Bullet() = default;//这个是默认的构造与析构函数调用，就是系统默认的无参版本。
	//这东西其实等同于Bullet(){},都是无参空函数。
	//就是有时候这个类，它不用收形参去初始化时，就可用(但是少用这个吧，都多少要带点初始化的其实)
	//Bullet(){}
	//Bullet() = delete;//这个叫删除默认构造函数
	//Bullet::Bullet(char) = delete;//这个是删除收入char类型的构造函数
	//Bullet::~Bullet() = default;
	Bullet::Bullet(DWORD color):COLOR (color)
	{
		
	}
	POINT Bullet::Get_Bullet_Position()const
	{
		return bullet_pos;//好家伙，为了让怪能锁玩家，专门封装一个函数拷贝了不能访问的私有成员player_pos的数据，开出这个接口让别人可以访问但包不能改的。
		//所以为私有成员开接口就是专门封装一个函数让别人引用是吧。。。
	}

	POINT_D Bullet::Get_vector()const
	{
		return pre_move_v;
	}

	void Bullet::Init_vector(CDOUBLE dir_x, CDOUBLE dir_y)
	{
		//double dir = sqrt(dir_x*dir_x+dir_y*dir_y);
		double dir = Get_dir(dir_x,dir_y);
		pre_move_v.x = dir_x/dir;
		pre_move_v.y = dir_y/dir;
		return;
	}

	void Bullet::move()
	{
		timer_b += Delta_t;
		if (speed <= 1000)
		{
			speed = 5;//exp(timer*0.005);//加速度hhh
		}
		double dir = sqrt(pre_move_v.x* pre_move_v.x + pre_move_v.y* pre_move_v.y);

		double dir_x = pre_move_v.x / dir;
		double dir_y = pre_move_v.y / dir;
		bullet_pos.x += (int)(speed * dir_x);
		bullet_pos.y += (int)(speed * dir_y);
		if ((p_v.x + (int)(speed * dir_x)) <= 0)
		{
			printf("x=%d,vector_x = %lf\n",  (int)(speed * dir_x), pre_move_v.x);
			printf("y=%d,vector_y = %lf\n", (int)(speed * dir_y), pre_move_v.y);
		}
		//x=-1,vector_x = -59
		//y = -4, vector_y = -257
		// 为什么会莫名其妙出来负值向量
		//这种写法是子弹的相对速度向量，
		//要得到子弹绝对速度，还要加上玩家的牵连速度进行合成方可得到真的绝对速度
		//printf("%lf\n",speed);
		return;
	}

	void Bullet::move_p()//这个是对玩家相对运动的子弹move重载版本。
	{
		if (speed == 0)
		{	
			printf("!!!\n");
			//p_v = p1->Get_vector();
		}
		timer_b += Delta_t;
		if (speed <= 7)
		{
			speed = 10;//加速度hhh
			//没有加速度，速度如果为恒定，那么玩家后退的时候子弹会向后动。。慢慢动。。这个惯性效果没了。。。。
			//有加速度会先向后冲一下再继续向前运动，有一种惯性的美(
			//用log，开始初动快可以克服初向量决定方向的缺点，后面慢可以稳定控速
			//加入相对向量之后，移动都会造成极大的偏角。。。
		}
		//double dir = sqrt(pre_move_v.x * pre_move_v.x + pre_move_v.y * pre_move_v.y);
		//printf("%lf\n",speed);
		//double dir_x = pre_move_v.x / dir;
		//double dir_y = pre_move_v.y / dir;
		/*
		if (dir_x * p_v.x < 0)//异号
		{
			p_v.x = -p_v.x;
		}
		if (dir_y * p_v.y < 0)//异号
		{
			p_v.y = -p_v.y;
		}
		*/
		bullet_pos.x += (LONG)(speed * pre_move_v.x);
		bullet_pos.y +=  (LONG)(speed * pre_move_v.y);
		//这个就是，偏移挺大的。。。
		//不如不写相对运动，直接自增效果似乎还更好?(
		//printf("%lf\n", speed);
		/*
		if (( p_v.x + (int)(speed * dir_x) )<= 0)
		{               
			printf("x=%d,pv.x = %d\n", p_v.x + (int)(speed * dir_x),p_v.x);
			printf("y=%d,pv.y = %d\n", p_v.y + (int)(speed * dir_y), p_v.y);
		}
		*/
		return;
	}

	CINT Bullet::on_hit()
	{
		if (is_pre_shoot)
		{
			damage = 0;
		}
		else
		{
			damage = 7;
		}
		return damage;
	}

	void Bullet::draw()const
	{
		if (0 <= bullet_pos.x && bullet_pos.x <= screen_x)//要限制它的绘制区域。不然它算是非法改动绘图窗口的RGB值。
		{
			if (0 <= bullet_pos.y && bullet_pos.y <= screen_y)
			{
				setfillcolor(COLOR);
				solidcircle(
					bullet_pos.x,
					bullet_pos.y,
					RADIUS
				);
			}
		}
		//setfillcolor(RGB(255, 255, 255));
		//先简单画个圆做子弹
	}


/*
class RECT_M//这个类用来储存按钮的位置与(有效)长宽信息(windows库里面有这个东西的定义。。啊啊啊,而且人家是个结构体。。。)
{
public:
	RECT_M(const int& x, const int& y,const int & height,const int & width):button_height(height),button_width(width)//这个就是在构造函数启动时把类中私有成员变量初始化。
	{
		button_pos.x = x;
		button_pos.y = y;
	}

	RECT_M()
	{
	}

	~RECT_M()
	{
	}
	const int Get_button_width()const
	{
		return button_width;
	}
	const int Get_button_height()const
	{
		return button_height;
	}
	const POINT Get_button_pos()const
	{
		return button_pos;
	}
private:
	POINT button_pos;
	int button_height;
	int button_width;
};
*/
Button::Button(const int& x, const int& y, const int& height, const int& width, const LPCTSTR& path)//也有用rect传的，但这个。。不太合适我这种架构吧。。
{
	buffer = path;
	Set_button(x,y,height,width);
}
	
Button::~Button()//不写空的构造函数类，强制用这种特定形参表的类
{
	
}

RECT Button::Get_button()const
{
	return button_region;
}

void Button ::Check_hit( ExMessage * msg )
{
	static SHORT M_x = 0;
	static SHORT M_y = 0;
	//这个函数体内的static变量就是在函数作用域内部只初始化一次，且之后就可以一直保留其值。
	if (msg->x != 0 && msg->y != 0)
	{
		M_x = (msg->x);
		M_y = (msg->y);
		//坐标值为0，那么它的鼠标操作只可能是没有操作或者是消息队列被其它消息覆盖。
	}
	//这，，M_x,M_y的值改不了？？？？
	//第一，二个语句那个算是初始化变量，它对static变量来说是只执行一次的变量
	//if里面的语句是赋值语句，它是可以重复执行的(每次if都会更新这个值。)
	bool is_in_button_x = ( ( (button_region.left) <= M_x) && (M_x <= (button_region.right) ) );
	bool is_in_button_y = ( ( (button_region.top) <= M_y)&&( M_y <= (button_region.bottom) ) );//top是左上角(小值)，bottom是右下角(大值))

	//printf(" X=%d,Y=%d ",M_x, M_y);
	if (is_in_button_x && is_in_button_y)
	{
		B_s = Button_state::HOVER;
			if (msg->message == WM_LBUTTONDOWN)//检查左键是否按下
			{
			B_s = Button_state::PRESS;
			}
			if (msg->message == WM_LBUTTONUP)
			{
				is_hit = true;
				on_hit();//触发机制放在这里就可以了嘛，只要按下并送开就算实现一次按下按钮。
				//B_s = Button_state::HOVER;
			}	 
	}
	else
	{
		is_hit = false;
		B_s = Button_state::IDLE;
			
	}
	return;
}

bool Button::Get_hit_state()const
{
	//printf("%d\n",is_hit);
	return is_hit;
}

void Button :: draw_string()
{
	setbkmode(TRANSPARENT);//还要设置文字输出时的背景为透明，不然以背景色填充。。。黑色c
	LOGFONT F;//这东西好像动不了，要自己去当前字体形式去改。
	gettextstyle(&F);//取当前字体属性
	F.lfHeight = 12;//这值好像最小是16左右
	F.lfQuality = NONANTIALIASED_QUALITY;
	F.lfWeight = 1000;
	F.lfCharSet = GREEK_CHARSET;
	settextstyle(&F);
	settextcolor(RGB(255, 255, 255));
	//下面这个没封装完啊，有居中啊之类的文字图像处理逻辑没写啊
	//outtextxy(button_region.left+10, 5+ button_region.top, buffer);
	DrawTextW(GetImageHDC(NULL), buffer, -1, (&button_region), DT_CENTER | DT_VCENTER | DT_SINGLELINE);
	//easyx的函数重载好像格式不对????用了个windows的格式化输出。还行。。吧
	//这里取了图片的上下文句柄，也行???
	//就是用这个HDC，另一个是取窗口DC进行控制，实现机制不同。
	return;
}

void Button:: draw_button()
{
	//printf("x=%d,y=%d", BUTTON_POS.x, BUTTON_POS.y);
	switch (B_s)
	{
		case(Button_state::IDLE):
		{
			//printf("x=%d,y=%d", BUTTON_POS.x, BUTTON_POS.y);
			putimage_alpha(button_region.left, button_region.top,(p_button.Get_Sci())[0]);
			draw_string();
			break;
		}
		case(Button_state::HOVER):
		{
			putimage_alpha(button_region.left, button_region.top, (p_button.Get_Sci())[1]);
			draw_string();
			break;
		}
		case(Button_state::PRESS):
		{
			putimage_alpha(button_region.left, button_region.top, (p_button.Get_Sci())[2]);
			draw_string();
			break;
		}
	}
}

void Button::Set_button(CINT x,CINT y,CINT height,CINT width)
{
	button_region = { x,y,x + width,y + height };
}


EscButton::EscButton(const int& x, const int& y, const int& height, const int& width, const LPCTSTR& path) :Button(x, y, height, width, path)
{//这样就可以实现基类的构造函数继承到子类上，在子类构造函数启动的时候去顺便启动对应的基类构造函数	

}
void EscButton ::on_hit()
{
	running = false;
}

void Entity::On_hit(CINT damage)
{
	HP -= damage;
	if (CURRENT_HP != HP)
	{
		is_injured = true;
		//printf("%d\n",is_injured);
		if (HP <= 0)
		{
			alive = false;//用函数改私有成员的值。
		}
	}
	if (is_injured || timer_e)
	{
		if (timer_e < 165)
		{
			timer_e += Delta_t;
			//printf("%d，%d\n", timer, is_injured);
			//anim_right_hit->Play_idx(pos.x, pos.y, onto_left, idx); ;
		}
		else
		{
			is_injured = false;//时间到了就停止对受击的判定。
			timer_e = 0;
		}
		//printf("%d\n",CURRENT_HP);

		//Sleep(1000);
	}
	CURRENT_HP = HP;
	return;
}

bool Entity::Check_Bullet_collision(Bullet* bullet)const //这个是检查玩家的子弹碰撞逻辑。
{
	const POINT bullet_pos = bullet->Get_Bullet_Position();

	if (pos.x + 8 <= bullet_pos.x && pos.x + 8 + WIDTH >= bullet_pos.x)
	{
		if (pos.y + 8 <= bullet_pos.y && pos.y + 8 + HEIGHT >= bullet_pos.y)
		{
			return true;
		}
	}
	return false;

	//这是符合常理的写法，但是作者。。
	/*
	bool is_in_x = (enemy_pos.x + 8 <= bullet_pos.x && enemy_pos.x + 8 + ENEMY_WIDTH >= bullet_pos.x);
	bool is_in_y = (enemy_pos.y + 8 <= bullet_pos.y && enemy_pos.y + 8 + ENEMY_HEIGHT >= bullet_pos.y);
	//这。。但这个思路确实好，并且简洁。(bool型直接做判断返回值。)
	return (is_in_x && is_in_y);
	*/
}

bool Entity::Checkalive()const//这个可以在类外部调用检查实体是否死亡(看私有成员用的)
{
	return alive;
}

bool Entity::Check_melee_attack()const
{
	return is_melee_attack;
}
const POINT Entity::Get_Position()const
{
	return pos;
}
const POINT& Entity::Get_move_vector()const
{
	return move_dir;
}

const POINT& Entity::Get_attack_vector()const
{
	return attack_dir;
}

const RECT& Entity::Get_Melee_collision()const
{
	return Melee_collision;
}
	//绘制玩家动画，贴图。
void Entity::draw()//它使用x轴的加减来判断玩家朝向。额。。。但其实用按键读入来判断是不是更好呢。。万一玩家朝向不是主动改变的呢。。
{	
	//putimage_alpha(pos.x + 8, pos.y + 24, &shadow_p1);//这个是用来画玩家脚底的阴影。	
	//static int timer = 0;//用这个，就是所有实体类共享一个static int timer...所以一个实体受击，所有实体都会刷新draw(闪一下)，如果变成成员变量就是自己用了不会干扰全局。。
	//static int idx = 0;
	idx = (anim_right->Play(pos.x, pos.y, Delta_t, onto_left,1));//这样写就有蒙了一张红色透明图到原图上的感觉(先原图再蒙处理图。)
	if (is_injured)
	{	
		anim_right_hit->Play_idx(pos.x, pos.y, onto_left, idx);			;	
		//printf("%d\n",CURRENT_HP);
	
		//Sleep(1000);
	}
	/*
	else
	{
		idx = (anim_right->Play(pos.x, pos.y, Delta_t, onto_left));
		//干脆把动画左右判断播放的功能直接移到Animation里的play算了，之后也好重用这个功能
	}
	*/
	return;
}
void Entity::draw_shadow()const
{
	putimage_alpha(pos.x + 8, pos.y + 24, &shadow_p1);
	return;
}

void Entity::draw_HP()const
{
	setfillcolor(RGB(40, 39, 42));
	solidrectangle
	(
		pos.x + 8,
		pos.y + 27,
		pos.x + 24,
		pos.y + 28
	);
	setfillcolor(RGB(0, 208, 101));
	solidrectangle
	(
		pos.x + 8,
		pos.y + 27,
		pos.x + 8 + (int)((1.0 * HP / MAX_HP) * 16),
		pos.y + 28
	);
	return;
}

void Entity::draw_attack(CINT interval)
{
	return;
}

void Entity::draw_bullet()const
{
	if (is_ranged_attack && !bullet_list.empty())
	{
		for (auto i = 0;i<bullet_list.size();i++)
		{
			bullet_list[i]->draw();
		}
	}
	return;
}

void Entity::draw_bullet_num()
{
	setfillcolor(RGB(40, 39, 42));
	solidrectangle
	(
		pos.x + 8,
		pos.y + 29,
		pos.x + 24,
		pos.y + 32
	);
	setfillcolor(RGB(63, 210, 185));
	solidrectangle
	(
		pos.x + 8,
		pos.y + 29,
		pos.x + 8 + (int)((1.0 * bullet_list.size() / MAX_BULLET_NUM) * 16),
		pos.y + 32
	);
	return;
}

void Entity::Add_bullet(CINT interval)
{
	timer_b += Delta_t;
	//printf("%lu\n",timer_p);
	if (bullet_list.size() < MAX_BULLET_NUM && timer_b >= interval)
	{
		Bullet* p = new Bullet(color);
		bullet_list.push_back(p);
		timer_b= 0;
	}
	return;
}

void Entity::clear_bullet()//这个就是在函数体外定义成员，::表示域限定符，限定它是属于哪个类内部。空::就是表示属于全局(静态变量或者静态函数。),这样它是不是还是只能类内调用。。
{
	size_t len = bullet_list.size();
	for (size_t i = len; i > 0; i--)
	{
		delete bullet_list[i - 1];//内存释放注意for的次数。。
		bullet_list.pop_back();//先释放，再直接删掉这个指针。
	}
	return;
}

//这样干，Bullet就要放到玩家前面定义了，不然编译会识别不到Bullet类。。。

//这里在类里面声明了一个成员函数，但是它是在类体外定义的。
//一般的成员函数好像都是定义到外边去的，只保留少量功能简单又重要的成员函数(如get_player_pos这种)留在类内，其它功能复杂，或是for,while太多的函数就可以定义到类外部去
//类在调用成员函数，析构函数，构造函数这种都是默认以内联形式展开的，这是在调用点直接展开代码而不是拷贝形参在传到函数再处理，那样效率会慢很多。
//函数调用似乎时间花费就是花在传递形参上面，所以很多函数这里up用引用传参就是为了把程序执行的时间压缩，优化效率。。
//如果定义体外成员函数，那调用它就和普通函数一样调用。
//写在体外的好处就是比较好辨认。。(接口在多个文件重用功能的时候可能会连不上就是)
//利于函数管理吧。。也可以inline一下手动把它设成内联。
Bullet* Entity::Get_bullet(CINT i)const//这里返回值是引用传参。应该不会启动Bullet类的拷贝构造吧。
{
	return bullet_list[i];
}

CINT& Entity::Get_bullet_num()const
{
	size_t count = 0;
	if (is_ranged_attack)//这样可以制造出一种(伪)玩家子弹数为0的效果，那受击判定就可不用执行，敌人就不会莫名其妙消失。
	{
		count = bullet_list.size();
	}
	else if (is_attack && !bullet_list.empty())
	{
		count = 1;
	}
	return count;
}

void Entity::Delete_bullet(CINT pos)
{
	if (!bullet_list.empty() && !bullet_list[pos]->is_pre_shoot)//BUG是如何产生的。JPG..这样的话当子弹在pre_shoot阶段就不可能删除掉了
	{
		delete bullet_list[pos];//删掉当前子弹
		std::swap(bullet_list[pos], bullet_list[bullet_list.size() - 1]);//交换与尾部的地址
		bullet_list.pop_back();//删掉最后一个子弹的地址
	}
	return;
}

//typedef Player* PLA;//写这个东西会让它认为这是非法基类，估计是算前置声明过于前了它读不到。。
//编译器还不知道有Player这个类呢

//Button b_esc(100, 100 ,20,60 ,L"CLEAR");

//有动画类固然方便，但现在使用更为通用的方法:直接封装玩家类与敌人类，在里面直接封装它们的所有特性。

	Player::Player(CINT max_hp, CINT bullet_num,DWORD COLOR)//这个构造函数是用来初始化加载玩家的图片，各种信息。
	{
		//anim_player_right.load_Animation(L"test1/sword%lu_right.png", 5, 100);
		//这个路径里面还不能有空格不然它空格也会识别进去，造成读取不准。。
		//初始化的时候这里动态内存就。似乎有问题了。
		
		//up主直接new出一个动画类,这样方便直接在player实体被删除是可以释放掉它所有的资源，更方便于内存节省之类的
		//所以还是要多去new一new，用这种方式来开内存么
		color = COLOR;
		MAX_HP = max_hp;//1561;
		HP = MAX_HP;
		CURRENT_HP = HP;
		MAX_BULLET_NUM = bullet_num;
		for (size_t i = 0; i < MAX_BULLET_NUM; i++)//干脆开场装子弹，玩家死亡就重置子弹(析构函数里面释放即可。)
		{
			bullet_list.push_back(new Bullet(color));
		}
		//额作者它。。直接开一个vector对象数组。。。vector <Bullet> bullet_list(3);//这。。不就是个静态数组了么。。意思是初始化了3个类。
	
		//以上加载玩家动画，贴图信息
		pos.x = 64;
		pos.y = 64;
		speed = 5;
		//Sleep(10);
	}

	Player::~Player()//释放玩家资源，那也就是调用动画资源的析构函数来释放它吧。。
	{
		delete anim_right;
		clear_bullet();
		//这样可以直接启动这个类的析构函数
		//因为析构函数不能主动调用啊啊啊啊啊c

		//anim_player_right.~Animation();
		//anim_player_left.~Animation();
		//这样不行。析构函数不能主动调用，只能在调用这个类变量结束之后自动调用。。或者用new开一个类，delete掉它开的内存时会调用这个析构函数。
	}
	
	void Player::process_event()//处理玩家输入信息，这个ExMessage是windows定义的东西，算是消息对列处理(啊不是easyx的啊？？？？)
	{
		//static int is_ranged_twice = 0;
		//while (peekmessage(msg))//读取鼠标操作或键盘输入，读到了返回true,没有就返回flase。
		//这个似乎是一种消息队列的处理方式?就是一个一个的消息在队列中被读出。(之前就出现过对列阻塞的情况，因为printf的重载太慢导致循环下不去。。)
			//ps:好像还可以用GetAsyncKeyState来做键盘输入信息处理(似乎更丝滑？)
			if (msg.message == WM_KEYDOWN)//这里用message来标识访问符，是因为ExMessage这个结构体就这一个标识符，这个message下面有个union(联合)，里头还有结构体。它是USHORT类型，这是一个16位的无符号短整型。
				//这句的意思是说switch判别：如果系统读到有按键按下则返回1。

				//看了GetAsyncKeyState，来看这个消息队列，应该是懂了这个东西的处理逻辑。

				//switch只有一个入口，进去break之后就好了，不可能有一个入口进多个入口出的可能。

				//它这个是消息队列。WM_KEYDOWN里面有多个键盘消息，每次while循环处理一个，直到全部处理完，那么这个msg就算是没有消息(按键操作全部处理完毕)，于是msg为0之类，
				//peekmessage返回0终止这个while,从而继续执行下面的语句
				//switch触发几次取决于有几个键被按下。
				//之前直接在这里面改速度，改位置造成移动不连贯也是因为队列处理的速度不均造成消息处理时快时慢，手感很差。

				//但这个消息队列的触发有其优势，它会在没有消息读入的时候返回false这样这个while可以不要一直在循环，更利于进程运行

				//这里用bool把状态标记之后，到主循环里去处理，就可以实现状态与画面实时更新，从而优化操作系统。
			{
				switch (msg.vkcode)//switch是对它后面的表达式求值然后在下面的case中找对应结果进入开关。
				{
				case(VK_SPACE):
				{
					is_move_shift = true;
					//printf("sf\n");
					break;
				}
				/*
				case(0x5A)://这个是z键的键码
				{
					is_ranged_attack = true;
					if ((is_ranged_twice += is_ranged_attack) == 2)//这样就可以实现一开，一关的效果了
					{
						is_ranged_twice = 0;
						is_ranged_attack = false;
					}
					break;
				}
				*/
				case(0x57):
				{
					is_move_up = true;
					//printf("up\n");
					break;
				}
				case(0x53):
				{
					//player_pos.y += player_speed;《1》
					is_move_down = true;
					//printf("down\n");
					break;
				}
				case(0x41)://向左
				{
					is_move_left = true;

					break;
				}
				case(0x44)://向右
				{
					is_move_right = true;
					break;
				}//《1》如果在这里直接都这样写，就会发现剑的图片移动会卡顿，就是它动起来会有移动延迟，有时动有时不动的。。就手感很奇怪。。
				}//原因是它这个消息队列(?)在处理进程时，它这个WM_KEYDOWN是的消息产生是与硬件相关的，也就是你的设备读键按下这个动作的信号频率。(是按下键的信号输出频率，这东西可能不均匀？)
			}//这会导致读键盘输入的这个循环出现异常，就是有时候读多好几个，有时候有只读一两个。。。这个好像是内循环与外面控制贴图移动的主循环异步了。这会造成贴图移动的速率不均，导致其移动手感不佳。
			//但是这也是有个问题，就是switch不是进入一个case就跳出去了吗。。。它怎么读的组合键？？？
			//所以开关这个也是读了多个？-->vkcode这个东西是按键虚拟键码，当按下多个键时，它应该是会返回多个键码，使其每个开关的情况都可以执行到。(多个case都可以执行进去。)
			//又有一个问题。当同时按下shift与上下键时玩家位置会卡死，动画不加载，位置不更新，主循环直接停滞。这时消息队列中卡了一大堆消息。但当shift放开，再随便按一个移动键，所有消息会一下子输出。。。

			if (msg.message == WM_KEYUP)//为了解决上面那个移动不连贯的问题，这里不在处理键盘输入的循环中改变玩家贴图位置，而是在里面做玩家移动状态的标记改变，而位置改变的功能放在主循环(更新画面)里执行。
				//本质上是分离控制。
			{
				switch (msg.vkcode)
				{
				case(VK_SPACE):
				{
					is_move_shift = false;
					speed = 5;
					break;
				}
				
				case(0x57):
				{
					is_move_up = false;

					break;
				}
				case(0x53):
				{
					//player_pos.y += player_speed;
					is_move_down = false;
					break;
				}
				case(0x41)://向左
				{
					is_move_left = false;

					break;
				}
				case(0x44)://向右
				{
					is_move_right = false;

					break;
				}
				}
			}

			if (GetAsyncKeyState(0x5A) & 0X1)//只要检查一次按下即可，是不是长按是不需要知道的。
			{
				is_ranged_attack ^= true;
				//这样切开关状态不就好了么(异或之用处)
				//这种写法做一次性开关很好。
				//printf("%d\n", is_ranged_twice);
				/*
				if ( (is_ranged_twice += is_ranged_attack) == 2)//hhh这里有运算优先级。。。==的优先级比+=高的多。。is_ranged_attack这一直加0了属于是
				{
					is_ranged_twice = 0;
					is_ranged_attack = false;
				}
				*/
				//printf("%d\n", is_ranged_twice);
				//按键中断读取太灵敏了。。按一次它都能返回好多次，这个twice的标记值早就归0了
			}
			
			RECT ESC_region = pEsc->Get_button();

			
			if (((GetAsyncKeyState(VK_LBUTTON) & 0x8000) == 0x8000) && !bullet_list.empty())//要检查长按。//还要检查是否子弹数为空不然又会数组破限访问
			{
				if (!is_attack)//屏蔽掉了攻击中又再次点击鼠标触发攻击但动画没播完的情况
				{
					is_pre_attack = true;
				}
				//printf("%d\n", is_ranged_twice);
				/*
				if ((is_ranged_twice += is_ranged_attack) == 2)//hhh这里有运算优先级。。。==的优先级比+=高的多。。is_ranged_attack这一直加0了属于是
				{
					is_ranged_twice = 0;
					is_ranged_attack = false;
				}
				*/
				//printf("%d\n", is_ranged_twice);
				//按键中断读取太灵敏了。。按一次它都能返回好多次，这个twice的标记值早就归0了
			}
			else
			{
				is_pre_attack = false;
			}
			
		
		//while (peekmessage(msg))//读取鼠标操作或键盘输入，读到了返回true,没有就返回flase。

		/*
		for (int i = 0; i < 10;i++);
		{
			//ps:好像还可以用GetAsyncKeyState来做键盘输入信息处理(似乎更丝滑？)
			if (GetAsyncKeyState(VK_SHIFT) & 0X8000)//怪了，按A就可以了不会阻塞，所以果然是shift的某种特性让输入流卡住了吧!
			{//shift键有点不灵。。for10次太少了么(太傻了这个for10次读键盘输入。。)额实际上是printf太多了导致进程反应变慢。。。不过那个读输入流的有个问题。
				//一但玩家死亡，在重置敌人的时候，玩家会一直读那个死前长按的键，也就是那个残余的，一大段的消息输入流。。
				//读硬件中断就没这个问题，断了就是断了，开关自动关闭。
				//那个消息队列在玩家死亡之后，因为is_move_<方向>的bool有几个还是true的，就导致它。。会推着玩家一直按原键位运行，知道玩家再次触发那个键(其实是要再读一次弹起。。它才会关闭)
				//直接new一个player，在重置时delete再new一个就能达到重置的目的了。

				is_move_shift = true;
				//printf("shift\n");//没错了。这下printf多挂几个都没事了。就是shift自己的原因导致其卡住了。。那这。。
				//也就稍微影响键位调试，问题不大。
			}
			else
			{
				is_move_shift = false;
				player_speed = 5;
			}
			if (GetAsyncKeyState(VK_UP) & 0X8000)
			{
				is_move_up = true;
				//printf("up\n");//不知道为啥，出了这个东西，消息队列就卡死了。。是不是
				//putchar('1');//这也不行。估计是光标(系统判定更新的活动窗口在控制台上了，于是键盘输入都到那个屏幕上了。。然后消息队列就中断了，要下一次弹起才能正常处理完全部积压的消息)

				//用for来循环而非消息队列的peek也是如此。。。这。。应该是取按键状态与那个程序窗口的输入输出冲突了还是什么的。。。
				// 组合键加上shift之后就会阻塞。。上加左右都没事。。shift本身有什么问题还是???
				//额其实也不很懂吧。。这个。。到底是什么原因呢
			}
			else
			{
				is_move_up = false;
				
			}
			if (GetAsyncKeyState(VK_DOWN) & 0X8000)
			{
				is_move_down = true;
			}
			else
			{
				is_move_down = false;
				
			}
			if (GetAsyncKeyState(VK_LEFT) & 0X8000)
			{
				is_move_left = true;
			}
			else
			{
				is_move_left = false;
				
			}
			if (GetAsyncKeyState(VK_RIGHT) & 0X8000)
			{
				is_move_right = true;
			}
			else
			{
				is_move_right = false;
				
			}
			if (GetAsyncKeyState(0x5A) & 0X8000)
			{
				is_ranged_attack = true;
			}
			else
			{
				is_ranged_attack = false;

			}
		}
		*/
		//清空消息缓冲区
	}

	void Enemy::pre_attack()
	{
		attack_dir = { p1->Get_Position().x - pos.x,p1->Get_Position().y - pos.y };
		if (RA >= (sqrt(attack_dir.x * attack_dir.x + attack_dir.y * attack_dir.y)))//判定玩家进入攻击范围
		{
			is_pre_attack = true;
		}
		else
		{
			is_pre_attack = false;
		}
	}
	
	void Enemy::attack()
	{ 
		if (is_pre_attack && (bullet_list.size() > 2))
		{
			pre_timer_attack += Delta_t;
			if (pre_timer_attack >= FPS * 50)
			{
				is_pre_attack = false;
				is_attack = true;
				pBu = bullet_list[0];

				//pBu->is_pre_shoot = true;
				pBu->bullet_pos.x = pos.x + 15;
				pBu->bullet_pos.y = pos.y + 15;

				pBu->Init_vector((CDOUBLE)(attack_dir.x), (CDOUBLE)attack_dir.y);//确定最终的发射方向

				//printf("Attack up\n");
				pre_timer_attack = 0;
			}
		}
		if (is_attack)
		{//子弹加入场景。
			(s1->Get_scene_bullet_enemy()).push_back(pBu);
			std::swap(bullet_list[0], bullet_list.back());
			bullet_list.pop_back();
			is_attack = false;
			timer_attack = 0;
		}
		return;
	}

	void Player::attack()
	{
		if (is_ranged_attack)
		{
			const int PLAYER_X = 15;
			const int PLAYER_Y = 15;
			/*
			if (!is_ranged_attack && !bullet_list.empty())//这个还是必要的，不让子弹在玩家未开启攻击的时候运动。(不然敌人会莫名其妙的消失掉。。隐形子弹仍在运动c)
				//好吧其实不是子弹在运动，是因为子弹在被关闭的时候坐标停在上次调用的位置，造成敌人只要经过这几个坐标就会判定击杀。。
			{
				size_t len = bullet_list.size();
				for (size_t i = 0; i < len; i++)
				{
					bullet_list[i]->bullet_pos.x = -11;
					bullet_list[i]->bullet_pos.y = -11;
				}

			}
			*/
			//要优化的一个点 * 再次执行is_ranged_attack时，子弹要从玩家中心坐标向外发散 *
			const double RAD_SPEED = 0.004;//径向速度,用来做伸缩用的
			const double TANG_SPEED = 0.15;//切向速度,啊这，这个是切向速度不是加速度。。。

			const int RAD = 30;

			DWORD t = GetTickCount();//取一下当前时间即可，三角函数自己会转其为合适的值去计算。

			//t += GetTickCount();
			auto Radin = RAD * (sin((RAD_SPEED)*t) + 2);//半径会以sin函数的长度来回变化


			if (is_ranged_attack && !bullet_list.empty())//检查弹夹是否为空，就怕它清空了但是这里还去读，就有破限访问了
			{
				size_t len = bullet_list.size();
				double Rad_initial_interval = 2 * PI / len;//三个子弹的间隔。
				//t %= 360;
				//printf("t=%d\n", t);
				for (size_t i = 0; i < len; i++)
				{
					bullet_list[i]->bullet_pos.x = pos.x + PLAYER_X + (int)(Radin * cos(t * TANG_SPEED / RAD + Rad_initial_interval * i));//在这里加上它的初相
					bullet_list[i]->bullet_pos.y = pos.y + PLAYER_Y + (int)(Radin * sin(t * TANG_SPEED / RAD + Rad_initial_interval * i));
				}

			}
		}
		
		return;
	}

	void Player::draw_attack(CINT interval)
	{
		if (is_pre_attack)
		{
			/*
			static int M_X = 0;
			static int M_Y = 0;//用size_t会出现奇怪的大值。。。。
			
			if ((0 != msg.x) && (0 != msg.y))
			{
				M_X = msg.x;
				M_Y = msg.y;
			}
			*/
			//attack_dir.x= M_X - pos.x;
			//attack_dir.y = M_Y - pos.y;
			//printf("%lf.........................%lf\n", dir_x,dir_y);

			double dir =Get_dir((double)attack_dir.x, (double)attack_dir.y);
			
			if (pre_timer_attack >= interval)
			{
				setlinecolor(RGB(63, 210, 185));
				//printf("hh\n");
			}
			else
			{
				setlinecolor(RGB(255,255,255));
				//printf("%d\n",timer_attack);
			}
			line(
				pos.x + 16 ,
				pos.y + 16 ,
				pos.x + 16 + (int)((32 * attack_dir.x)/ dir),
				pos.y + 16 + (int)((32 * attack_dir.y)/ dir)
			);
			//printf("%lu,%lu\n", M_X,M_Y);
		}
		return;
	}

	//这样干，Bullet就要放到玩家前面定义了，不然编译会识别不到Bullet类。。。
	
	//这里在类里面声明了一个成员函数，但是它是在类体外定义的。
	//一般的成员函数好像都是定义到外边去的，只保留少量功能简单又重要的成员函数(如get_player_pos这种)留在类内，其它功能复杂，或是for,while太多的函数就可以定义到类外部去
	//类在调用成员函数，析构函数，构造函数这种都是默认以内联形式展开的，这是在调用点直接展开代码而不是拷贝形参在传到函数再处理，那样效率会慢很多。
	//函数调用似乎时间花费就是花在传递形参上面，所以很多函数这里up用引用传参就是为了把程序执行的时间压缩，优化效率。。
	//如果定义体外成员函数，那调用它就和普通函数一样调用。
	//写在体外的好处就是比较好辨认。。(接口在多个文件重用功能的时候可能会连不上就是)
	//利于函数管理吧。。也可以inline一下手动把它设成内联。

	void Player::move()//处理玩家移动
	{
		speed = 5;
		if (is_move_up)
		{

			if (is_move_shift)
			{
				speed = 2;
				//printf("sf_up\n");
			}

		}

		if (is_move_down)
		{
			if (is_move_shift)
			{
				speed = 2;
				//printf("sf_down\n");
			}

		}

		if (is_move_left)
		{
			onto_left = true;
			if (is_move_shift)
			{
				speed = 2;
				//printf("sf_left\n");
			}
		}

		if (is_move_right)
		{
			onto_left = false;
			if (is_move_shift)
			{
				speed = 2;
				//printf("sf_right\n");
				//在这里重载printf()函数会导致读入键盘队列的速度变慢，去掉之后这些测试用的printf，shift与其他键同时按下就不会出问题(它就会流畅了)。所以这就是性能优化的方面了嘛。
				//所以printf()这种函数调用也是会占消息队列读入的速度么。(会导致队列堵死??)
				//确实，这个printf()会严重拖慢进程速度，导致队列卡死。。
			}
		}
		//现在有一个更。灵活的处理办法来解决斜向加速的问题。[向量分解的办法。]

		int px = is_move_right - is_move_left;
		int py = is_move_down - is_move_up;//用Bool做触发。。(这个可以用来看玩家左右上下移动情况，双键位组合也可以通过这个判断)	

		double pv = sqrt(px * px + py * py);//这个是单位向量。sqrt(1+1)=1
		//这个单位向量处理还有好处，如果只读入一个x轴或y轴输入，它的值也会为1，方便下面处理。
		if (pv != 0)//pv不为0说明这个时候玩家有移动。
		{
			double normalized_speed_px = speed / pv;
			double normalized_speed_py = speed / pv;
			move_dir.x = px * (int)normalized_speed_px;
			move_dir.y = py * (int)normalized_speed_py;
			pos.x += move_dir.x;
			pos.y += move_dir.y;//这个px,py乘上去主要是来看它正负，判断其运动方向
		}
		else
		{
			//printf("%d\n",dir);
			move_dir = {0,0};
		}
		//这里直接用这个来更新玩家位置。

		//现在来限制玩家移动位置(不要走出地图)。
		if (((pos.x)) <= -8)
			pos.x = -8;
		if ((pos.x + 24) >= screen_x)
			pos.x = screen_x - 24;
		if (pos.y <= -8)
			pos.y = -8;
		if ( (pos.y + 24 + (shadow_p1).getheight() ) >= screen_y)
			pos.y = screen_y - 24 - (shadow_p1).getheight();
	}

	//绘制玩家动画，贴图。

	Sword::Sword(CINT max_hp, CINT bullet_num, DWORD COLOR):Player(max_hp,bullet_num,COLOR)
	{
		anim_right_attack = new Animation(sword_p_sweep.Get_Flip_Sci(), sword_p_sweep.Get_Sci(), FPS);
		anim_right = new Animation(sword_p.Get_Flip_Sci(), sword_p.Get_Sci(), 100);//这第三个值就是本动画的帧间隔了。
		anim_right_hit = new Animation(sword_p.Get_Flip_Sci_hit(), sword_p.Get_Sci_hit(),100);
		anim_right_glint = new Animation(sword_p.Get_Flip_Sci_glint(), sword_p.Get_Sci_glint(), 100);
	}
	Sword::~Sword()
	{
		delete anim_right_attack ;
		//delete anim_right ;//这第三个值就是本动画的帧间隔了。
		delete anim_right_hit ;
		delete anim_right_glint ;
	}

	RECT & Sword::melee_attack()
	{
		const int Radin = 16;
		double dir = Get_dir((double)attack_dir.x, (double)attack_dir.y);
		//printf("%lf\n",attack_dir.x / dir);
		if (dir != 0 && (is_melee_attack))
		{
			Melee_collision.left =  (int)(pos.x + Radin * (attack_dir.x / dir));
			Melee_collision.top =  (int)(pos.y + Radin * (attack_dir.y / dir));
			Melee_collision.bottom = Melee_collision.top + 32;
			Melee_collision.right = Melee_collision.left + 32;
			//printf("top=%lu\n", Melee_collision.top);
			//printf("bottom=%lu\n", Melee_collision.bottom);
			//printf("left=%lu\n", Melee_collision.left);
			//printf("right=%lu\n", Melee_collision.right);
		}
		else
		{
			Melee_collision = { 0,0,0,0 };
		}
		return Melee_collision;
	}

	void Sword::attack()//这种散射属于奇数狙
		//其实可以写奇偶混用的逻辑。也是行的
	{
		size_t i = 0;
		const int PLAYER_X = 15;
		const int PLAYER_Y = 15;
		const int PRE_SHOOT_NUM = 5;
		//static POINT dir_t = {0,0};
		if (is_pre_attack || pre_timer_attack)
		{
			setcapture();
			if (attack_dir.x < 0)
			{
				onto_left = true;
			}
			else
			{
				onto_left = false;
			}
			if (msg.x != 0 && msg.y != 0)
			{
				MSG.x = msg.x;
				MSG.y = msg.y;
			}//在这里直接处理发射向量
			attack_dir = { MSG.x - (pos.x + PLAYER_X) ,MSG.y - (pos.y + PLAYER_Y) };
			//还是要缓冲区来防止硬件的延迟对操作信息造成的异常
			if ((pre_timer_attack >= FPS*10) && (bullet_list.size() > (1 + PRE_SHOOT_NUM)))
			{
				//printf("%d\n", timer_attack);
				pBu = bullet_list[0];
				//dir_t = { pos.x + PLAYER_X ,pos.y + PLAYER_Y };
				//这里存下要发射时的向量，防止动画播放过程中鼠标漂移造成它的读取坐标与发射时的角度不一致。
				pBu->Init_vector((CDOUBLE)(attack_dir.x), (CDOUBLE)attack_dir.y);//确定最终的发射方向
				//pBu->is_pre_shoot = false;
				//第一个子弹作为待发射的子弹
				if (!is_pre_attack)
				{
					
					is_attack = true;
					//printf("Attack up\n");
					pre_timer_attack = 0;
					//len--;//长度炸了。。
				}
			}
			else
			{
				pre_timer_attack += Delta_t;
				if (!is_pre_attack)
				{
					//printf("Attack cancel\n");
					//pBu->is_pre_shoot ^= 1;
					pre_timer_attack = 0;
				}
			}
		}
		else
		{
			releasecapture();
		}

		if (is_attack)
		{

			//printf("%lu\n",dir_t.x);

			timer_attack += Delta_t;
			is_melee_attack = true;
			if (timer_attack <= 6 * FPS)
			{

			}
			else if(timer_attack <= (FPS * 10))
			{
				if (timer_attack == (FPS * 10))
				{
					i++;//跳过对第一个子弹的读取
					pBu->bullet_pos.x = pos.x + PLAYER_X;
					pBu->bullet_pos.y = pos.y + PLAYER_Y;
					//pBu->is_pre_shoot = true;//第一个子弹存下所有预发射的信息,它作为引导发射的向量来控制后面子弹偏移的方向
					melee_attack();
					//double dir = Get_dir((CDOUBLE)(MSG.x - (pBu->bullet_pos.x)), (CDOUBLE)(MSG.y - (pBu->bullet_pos.y)));
						//POINT_D move_v = { (CDOUBLE)(MSG.x - (pBu->bullet_pos.x)) / dir, (CDOUBLE)(MSG.y - (pBu->bullet_pos.y) ) / dir };
						//printf("%lf,%lf,%lf\n",dir,move_v.x,move_v.y);

					//pBu->is_pre_shoot ^= 1;
					POINT_D move_v = pBu->Get_vector();//这里传入处理过的方向向量

					//是不是有时候读取来不及导致它的坐标更新有延迟
					//if (msg.x <= 0)
						//printf("%d\n",msg.x);//是的有时候延迟就会这样。。
					for (i = 1; i < (PRE_SHOOT_NUM + 1) / 2; i++)//一次对称处理两个子弹
					{
						//printf("%d\n",i);
						bullet_list[i]->bullet_pos.x = pos.x + PLAYER_X;
						bullet_list[i]->bullet_pos.y = pos.y + PLAYER_Y;
						bullet_list[PRE_SHOOT_NUM - i]->bullet_pos.x = pos.x + PLAYER_X;
						bullet_list[PRE_SHOOT_NUM - i]->bullet_pos.y = pos.y + PLAYER_Y;

						//bullet_list[i]->Init_vector(move_v.x*cos(PI/6) + move_v.y * sin(PI / 6), move_v.y *cos(PI / 6) - move_v.x * sin(PI / 6));
						//bullet_list[PRE_SHOOT_NUM - i]->Init_vector(move_v.x * cos(PI / 6) + move_v.y * sin(PI / 6), move_v.y * cos(PI / 6) - move_v.x * sin(PI / 6));

						bullet_list[i]->Init_vector(move_v.x * cos((PI / 6) / i) - move_v.y * sin((PI / 6) / i), move_v.y * cos((PI / 6) / i) + move_v.x * sin((PI / 6) / i));
						bullet_list[PRE_SHOOT_NUM - i]->Init_vector(move_v.x * cos((PI / 6) / i) + move_v.y * sin((PI / 6) / i), move_v.y * cos((PI / 6) / i) - move_v.x * sin((PI / 6) / i));
						//printf("%lf,%lf\n", bullet_list[i]->Get_vector().x, bullet_list[i]->Get_vector().y);
						//printf("!!!1111\n");
						(s1->Get_scene_bullet()).push_back(bullet_list[i]);
						(s1->Get_scene_bullet()).push_back(bullet_list[PRE_SHOOT_NUM - i]);
						std::swap(bullet_list[i], bullet_list.back());
						bullet_list.pop_back();
						std::swap(bullet_list[PRE_SHOOT_NUM - i], bullet_list.back());
						bullet_list.pop_back();
					}
					//把子弹从玩家弹夹中删除，放入场景的子弹夹中。

					(s1->Get_scene_bullet()).push_back(bullet_list[0]);
					std::swap(bullet_list[0], bullet_list.back());
					bullet_list.pop_back();
					pBu = NULL;//引导子弹清空

				}
				
			}
			else if (timer_attack > (FPS*22))
			{
				timer_attack =  -FPS;
				is_attack = false;
			}
			if (is_melee_attack && (timer_attack == (FPS * 11)))//向下写一帧,这样才好判定(碰撞箱坐标发的出去。。)
			{
				is_melee_attack = false;
				melee_attack();
			}
		}
		return;
	}

	void Sword::draw()
	{
		static int IDX = 0;
		/*
		if (is_attack)
		{
			line(Melee_collision.left, Melee_collision.top, Melee_collision.left, Melee_collision.bottom);
			line(Melee_collision.left, Melee_collision.top, Melee_collision.right, Melee_collision.top);
			line(Melee_collision.right, Melee_collision.bottom, Melee_collision.left, Melee_collision.bottom);
			line(Melee_collision.right, Melee_collision.bottom, Melee_collision.right, Melee_collision.top);
			//IDX = (IDX + 1) % ((sword_p_sweep.Get_Sci()).size());

			if (timer_attack <= FPS*7)
			{
				printf("IDX=%d\n", IDX);
				IDX = anim_right_attack->Play(pos.x, pos.y, Delta_t, onto_left, 0);
				if (IDX >= ((sword_p_sweep.Get_Sci()).size() - 3))//读末一帧,有点闪太快了，这里多读3帧，可以视觉暂留久一点?
				{
					//printf("IDX=%d\n",IDX);
					if (onto_left)
					{
						putimage_alpha(pos.x, pos.y, &sweep_left);
						//putchar('1');
					}
					else
					{
						putimage_alpha(pos.x, pos.y, &sweep_right);
					}
					//putimage_alpha(32,32,);
				}
				//printf("IDX=%d,timer_attack=%d\n", IDX, timer_attack);	
				
			}
			else
			{
				if (timer_attack == FPS * 8)
				{
					IDX = ((sword_p_sweep.Get_Sci()).size()-1);
				}
				//printf("%d\n", IDX);
				//if ((timer_attack / FPS)%2 == 0)//偶数帧则切换。(取余的用途)
				//if (timer_attack / FPS)//这里倒回去读取。
				if(timer_attack < 15*FPS )//&& !(timer_attack /3))//延时，每3帧播放一次
				{
					//printf("%d\n",IDX);
					IDX--;
					//printf("%d\n",IDX);
				}
				else
				{
					IDX++;
					printf("%d\n",IDX);
				}
				anim_right_attack->Play_idx_t(pos.x, pos.y, Delta_t, onto_left, IDX);
			}
				//if(IDX % (sword_p_sweep.size()))
		}
		else if (pre_timer_attack >= FPS*10)
		{
			idx = (anim_right_glint->Play(pos.x, pos.y, Delta_t, onto_left, 1));
			anim_right_glint->Play_glint(idx, onto_left,pos);
		}
		else
		{
			idx = (anim_right->Play(pos.x, pos.y, Delta_t, onto_left,1));
		}
		*/
		if (is_attack)
		{
			line(Melee_collision.left, Melee_collision.top, Melee_collision.left, Melee_collision.bottom);
			line(Melee_collision.left, Melee_collision.top, Melee_collision.right, Melee_collision.top);
			line(Melee_collision.right, Melee_collision.bottom, Melee_collision.left, Melee_collision.bottom);
			line(Melee_collision.right, Melee_collision.bottom, Melee_collision.right, Melee_collision.top);
			//IDX = (IDX + 1) % ((sword_p_sweep.Get_Sci()).size());
			if ((timer_attack <= FPS * 6) && !((timer_attack / FPS) % 2))
			{
				//printf("IDX=%d\n", IDX);
				IDX = anim_right_attack->Play(pos.x, pos.y, Delta_t, onto_left, 0);
			}//预攻击蓄力段
			else
			{
				anim_right_attack->Play_idx_t(pos.x, pos.y, Delta_t, onto_left, IDX);
			}
			if ((timer_attack > FPS * 6) && timer_attack <= FPS * 10)
			{
				printf("IDX=%d\n", IDX);
				IDX = anim_right_attack->Play(pos.x, pos.y, Delta_t, onto_left, 0);
				if (IDX >= ((sword_p_sweep.Get_Sci()).size() - 3))//读末一帧,有点闪太快了，这里多读3帧，可以视觉暂留久一点?
				{
					//printf("IDX=%d\n",IDX);
					if (onto_left)
					{
						putimage_alpha(pos.x, pos.y, &sweep_left);
						//putchar('1');
					}
					else
					{
						putimage_alpha(pos.x, pos.y, &sweep_right);
					}
					//putimage_alpha(32,32,);
				}
				//printf("IDX=%d,timer_attack=%d\n", IDX, timer_attack);	

			}//攻击段
			else if (timer_attack > FPS * 10)
			{
				if (timer_attack == FPS * 11)
				{
					IDX = ((sword_p_sweep.Get_Sci()).size() - 1);

				}
				//printf("%d\n", IDX);
				//if ((timer_attack / FPS)%2 == 0)//偶数帧则切换。(取余的用途)
				//if (timer_attack / FPS)//这里倒回去读取。
				if (timer_attack < 23 * FPS)//延时，每2帧播放一次
				{
					//printf("%d\n",IDX);
					if (!((timer_attack / FPS+1) % 3))
					{
						IDX--;
					}
					//printf("%d\n",IDX);
				}
				if (IDX == 3)
				{
					(anim_right->Play(pos.x, pos.y, Delta_t, onto_left, 1));
				}
				else
				{
					anim_right_attack->Play_idx_t(pos.x, pos.y, Delta_t, onto_left, IDX);
				}
		}
			//if(IDX % (sword_p_sweep.size()))
		}
		else if (pre_timer_attack >= FPS * 10)
		{
			idx = (anim_right_glint->Play(pos.x, pos.y, Delta_t, onto_left, 1));
			anim_right_glint->Play_glint(idx, onto_left, pos);
		}
		else
		{
			idx = (anim_right->Play(pos.x, pos.y, Delta_t, onto_left, 1));
		}
		if (is_injured && !is_attack)
		{
			anim_right_hit->Play_idx(pos.x, pos.y, onto_left, idx);
			//anim_right_glint->Play_idx(pos.x, pos.y, onto_left, idx); 
			//printf("%d\n",idx);
			//printf("%d\n",CURRENT_HP);

			//Sleep(1000);
		}
		return;
	}

	Bow:: Bow(CINT max_hp, CINT bullet_num ,DWORD COLOR):Player(max_hp,bullet_num,COLOR)
	{
		//MAX_HP = 384;
		anim_right = new Animation(bow_p.Get_Sci(), bow_p.Get_Flip_Sci(), 100);//这第三个值就是本动画的帧间隔了。
		anim_right_hit = new Animation(bow_p.Get_Sci_hit(), bow_p.Get_Flip_Sci_hit(), 100);
	}
	Bow::~Bow()
	{
		delete anim_right_hit ;
	
	}

	void Bow::attack()
	{
		size_t i = 0;
		
		const int PLAYER_X = 15;
		const int PLAYER_Y = 15;
		if (is_pre_attack || pre_timer_attack )
		{
			setcapture();
			if (attack_dir.x < 0)
			{
				onto_left = true;
			}
			else
			{
				onto_left = false;
			}
			//printf("%d\n", timer_attack);
			if (msg.x != 0 && msg.y != 0)
			{
				MSG.x = msg.x;
				MSG.y = msg.y;
			}
			attack_dir = { MSG.x - (pos.x + PLAYER_X) ,MSG.y - (pos.y + PLAYER_Y) };//这里存下要发射时的向量，防止动画播放过程中鼠标漂移造成它的读取坐标与发射时的角度不一致。
			//还是要缓冲区来防止硬件的延迟对操作信息造成的异常
			if (pre_timer_attack >= 330 && !bullet_list.empty())
			{
				//pBu->is_pre_shoot = false;
				//第一个子弹作为待发射的子弹
				if (!is_pre_attack)
				{
					i++;//跳过对第一个子弹的读取
						pBu = bullet_list[0];

					//pBu->is_pre_shoot = true;
					pBu->bullet_pos.x = pos.x + PLAYER_X;
					pBu->bullet_pos.y = pos.y + PLAYER_Y;
					
					//pBu->is_pre_shoot ^= 1;
					is_attack = true;
					//是不是有时候读取来不及导致它的坐标更新有延迟
					//if (msg.x <= 0)
						//printf("%d\n",msg.x);//是的有时候延迟就会这样。。

					pBu->Init_vector((CDOUBLE)(attack_dir.x), (CDOUBLE)attack_dir.y);//确定最终的发射方向
					
					//printf("Attack up\n");
					pre_timer_attack = 0;
					//len--;//长度炸了。。
				}
			}
			else
			{
				pre_timer_attack += Delta_t;
				if (!is_pre_attack)
				{
					//printf("Attack cancel\n");
					//pBu->is_pre_shoot ^= 1;
					pre_timer_attack = 0;
				}
			}
			
		}
		else
		{
			releasecapture();
		}
		if (is_attack)
		{
			timer_attack += Delta_t;
			if (timer_attack == FPS)
			{
				//把子弹从玩家弹夹中删除，放入场景的子弹夹中。
				(s1->Get_scene_bullet()).push_back(pBu);
				std::swap(bullet_list[0], bullet_list.back());
				bullet_list.pop_back();
				is_attack = false;
				timer_attack = 0;
			}
		}
		
		size_t len = bullet_list.size();
		if (is_ranged_attack)
		{
			/*
			if (!is_ranged_attack && !bullet_list.empty())//这个还是必要的，不让子弹在玩家未开启攻击的时候运动。(不然敌人会莫名其妙的消失掉。。隐形子弹仍在运动c)
				//好吧其实不是子弹在运动，是因为子弹在被关闭的时候坐标停在上次调用的位置，造成敌人只要经过这几个坐标就会判定击杀。。
			{
				size_t len = bullet_list.size();
				for (size_t i = 0; i < len; i++)
				{
					bullet_list[i]->bullet_pos.x = -11;
					bullet_list[i]->bullet_pos.y = -11;
				}

			}
			*/
			//要优化的一个点 * 再次执行is_ranged_attack时，子弹要从玩家中心坐标向外发散 *
			const double RAD_SPEED = 0.004;//径向速度,用来做伸缩用的
			const double TANG_SPEED = 0.15;//切向速度,啊这，这个是切向速度不是加速度。。。

			const int RAD = 30;

			DWORD t = GetTickCount();//取一下当前时间即可，三角函数自己会转其为合适的值去计算。

			//t += GetTickCount();
			auto Radin = RAD * (sin((RAD_SPEED)*t) + 2);//半径会以sin函数的长度来回变化


			if (is_ranged_attack && !bullet_list.empty())//检查弹夹是否为空，就怕它清空了但是这里还去读，就有破限访问了
			{
			
				double Rad_initial_interval = 2 * PI / (len-i);//三个子弹的间隔。
				//t %= 360;
				//printf("t=%d\n", t);
				for (; i < len; i++)
				{
					bullet_list[i]->bullet_pos.x = pos.x + PLAYER_X + (int)(Radin * cos(t * TANG_SPEED / RAD + Rad_initial_interval * i));//在这里加上它的初相
					bullet_list[i]->bullet_pos.y = pos.y + PLAYER_Y + (int)(Radin * sin(t * TANG_SPEED / RAD + Rad_initial_interval * i));
				}

			}
		}
		
		return;
	}


Inventory::Inventory(const int& x, const int& y, const int& height, const int& width, const LPCTSTR& path) :Button(x, y, height, width, path),idx(0)
{//这样就可以实现基类的构造函数继承到子类上，在子类构造函数启动的时候去顺便启动对应的基类构造函数	
	loadimage(&inventory,L"test1/inventory_line.png");
	loadimage(&inventory_idx, L"test1/inventory_idx.png");
		
	//先追加的东西在第二个?????
	//Get_store(p1,0);
}

Inventory::~Inventory()
{
}
void Inventory::Check_hit(ExMessage* msg)
{
	static SHORT M_x = 0;
	static SHORT M_y = 0;
	//这个函数体内的static变量就是在函数作用域内部只初始化一次，且之后就可以一直保留其值。
	if (msg->x != 0 && msg->y != 0)
	{
		M_x = (msg->x);
		M_y = (msg->y);
		//坐标值为0，那么它的鼠标操作只可能是没有操作或者是消息队列被其它消息覆盖。
	}
	//这，，M_x,M_y的值改不了？？？？
	//第一，二个语句那个算是初始化变量，它对static变量来说是只执行一次的变量
	//if里面的语句是赋值语句，它是可以重复执行的(每次if都会更新这个值。)
	bool is_in_button_x = (((button_region.left) <= M_x) && (M_x <= (button_region.right)));
	bool is_in_button_y = (((button_region.top) <= M_y) && (M_y <= (button_region.bottom)));//top是左上角(小值)，bottom是右下角(大值))

	//printf(" X=%d,Y=%d ",M_x, M_y);
	if (is_in_button_x && is_in_button_y)
	{		
		if (msg->message == WM_LBUTTONUP)
		{
			idx = (M_x - button_region.left) / 20;
			is_hit = true;
			on_hit();//触发机制放在这里就可以了嘛，只要按下并送开就算实现一次按下按钮。
			//B_s = Button_state::HOVER;
		}
	}
	else
	{
		is_hit = false;
	}
	return;
}
void Inventory :: draw_button()
{
	putimage_alpha(button_region.left, button_region.top,&inventory);
	putimage_alpha(button_region.left + 20*idx, button_region.top, &inventory_idx);
	putimage_alpha(button_region.left -4, button_region.top -4, (sword_p.Get_Sci())[0]);
	putimage_alpha(button_region.left +16, button_region.top - 4, (bow_p.Get_Sci())[0]);
	return;
}
void Inventory ::on_hit()
{
	//printf("idx = %d, size = %d\n",idx,pSto.size());
	//printf("s=%#X,b=%#X\n", (int)pSto[0], (int)pSto[1]);
	if(idx<pSto.size())
		p1 = pSto[idx];//命中就是指向这个选择了。
}
void Inventory :: add_item(PLA & p)
{
	pSto.push_back(p);
	return;
}
void Inventory :: refresh_store(PLA p,CINT num)
{
	pSto[num] = p;
	return;
}
void Inventory :: Get_store(PLA & p1,CINT num)
{
	idx = num;
	p1 = pSto[num];
	return;
}


//Inventory* i1 = NULL; 

CountineButton::CountineButton(const int& x, const int& y, const int& height, const int& width, const LPCTSTR& path) :Button(x, y, height, width, path)
{//这样就可以实现基类的构造函数继承到子类上，在子类构造函数启动的时候去顺便启动对应的基类构造函数	

}

void CountineButton::on_hit()
{
	ms = MS::IN_GAME;
	return;
}

StartButton::StartButton(const int& x, const int& y, const int& height, const int& width, const LPCTSTR& path) :Button(x, y, height, width, path)
{//这样就可以实现基类的构造函数继承到子类上，在子类构造函数启动的时候去顺便启动对应的基类构造函数	

}
void StartButton:: on_hit()
{
	ms = MS::SELECT;
	pEsc->Set_button(screen_x - 65, 5, 20, 60);
	pCot->Set_button(screen_x / 2 - 30, screen_y -60, 20, 60);
	i1->Set_button(screen_x / 2 - 90, screen_y - 29, 24, 180);
	return;
}

SizeButton::SizeButton(const int& x, const int& y, const int& height, const int& width, const LPCTSTR& path, CINT s_x, CINT s_y) :Button(x, y, height, width, path), sx(s_x), sy(s_y)
{//这样就可以实现基类的构造函数继承到子类上，在子类构造函数启动的时候去顺便启动对应的基类构造函数	

}
void SizeButton::on_hit()
{
	screen_x = sx;
	screen_y = sy;
	closegraph();
	mciSendString(_T("play bgm repeat from 0"), NULL, 0, NULL);
	pStr->Set_button(sx / 2 - 30, sy / 2 - 10, 20, 60);
	pEsc->Set_button(sx / 2 - 30, sy / 2 + 20, 20, 60);
	s1->Set_region();
	initgraph(screen_x, screen_y, 1);//重开一个新的窗口
	ms = MS::START;
}


Enemy::Enemy()//这个构造函数是用来初始化加载玩家的图片，各种信息。
	{//构造函数这东西特性是在类定义开始时执行一次之后都不会执行，与析构函数相反。
		anim_right_hit = new Animation(ep1.Get_Flip_Sci_hit(), ep1.Get_Sci_hit(), 100);
		anim_right = new Animation(ep1.Get_Flip_Sci(),ep1.Get_Sci(), 100);
		//这个路径里面还不能有空格不然它空格也会识别进去，造成读取不准。。
		//初始化的时候这里动态内存就。似乎有问题了。
		MAX_HP = 32;
		HP = MAX_HP;
		CURRENT_HP = HP;
		color = 0X66F6F3;
		MAX_BULLET_NUM = 5;
		for (size_t i = 0; i < MAX_BULLET_NUM; i++)//干脆开场装子弹，玩家死亡就重置子弹(析构函数里面释放即可。)
		{
			bullet_list.push_back(new Bullet(color));
		}
		//以上加载动画，贴图信息
		speed = 2;
		//alive = true;//生成时标记活着(废话
		spwan_enemy();
		//不是它怎么先做敌人刷新逻辑啊??????
		Sleep(10);
	}

Enemy::~Enemy()
	{
		delete anim_right;
		delete anim_right_hit;
		clear_bullet();
	}

	void Enemy::spwan_enemy()//它们这里开始用引用传参了。const保证它不能被修改，&保证它是那个传入的变量的别名，就是说它完全就是在用那个传入的变量。
		//这样可以使传入参数更高效，又更保险
	{
		
		//先随机抽4个边中的一个边来生成。
		srand((unsigned)time(NULL));//(unsigned)是对tiem函数的整型返回值转换为无符号型，time(NULL)，这个NULL算是默认当前机器时间应该

		/*
		int rand_num = rand()%100;
		if (100 > rand_num && rand_num >= 75)//up
		{
			enemy_pos.x = (int)(screen_x * ( (double)rand_num/100 ) );
			enemy_pos.y = 0;
		}
		else if (75 > rand_num && rand_num >= 50)//right
		{
			enemy_pos.x = screen_x-24;
			enemy_pos.y = (int)(screen_y * ((double)rand_num / 100));
		}
		else if (50 > rand_num && rand_num >=25)//down
		{
			enemy_pos.x = (int)(screen_x * ((double)rand_num / 100));
			enemy_pos.y = screen_y-24;
		}
		else //left
		{
			enemy_pos.x = 0;
			enemy_pos.y = (int)(screen_y * ((double)rand_num / 100));
		}
		*/
		//up主的思路也太。。离谱但是很简洁又很有可读性了

		//作者爱用开关呐。。和'%'符。这样确实可以让程序更有可读性。就是这思路也太抽象了。这种enum标记方法真是。。

		//取模运算的特性就是取完模之后的值一定比取模数小，这样可以用来锁限定范围。。这个还是很有用又很灵活的。
		enum side
		{
			UP = 0,
			DOWN,
			LEFT,
			RIGHT
		};
		int rand_num = rand() ;
		switch (rand_num % 4)
		{
			case(UP)://额，枚举里面的成员是可以直接拿出来引用的，也不是只用来赋值
			{
				pos.x = rand_num % screen_x ;//随机数对边长取余，结果只会比这个值小。就可以模拟边缘随机出怪的原理了。zhe。。。
				pos.y = 0;
				break;
			}
			case(DOWN):
			{
				pos.x = rand_num % screen_x;
				pos.y = screen_y-HEIGHT*2;
				break;
			}
			case(LEFT):
			{
				pos.x = 0;
				pos.y = rand_num % screen_y;
				break;
			}
			case(RIGHT):
			{
				pos.x = screen_x- WIDTH * 2;
				pos.y = rand_num % screen_y;
				break;
			}
		}
		//printf("x=%d,y=%d\n", enemy_pos.x, enemy_pos.y);
		return;
	}

	bool Enemy::Check_Player_melee_collision(const RECT & rect)const
	{
		bool is_left_in = (pos.x + 9 >= rect.left && pos.x+9 <= rect.right);//围绕玩家攻击碰撞区域的一条轴进行讨论
		bool is_right_in = (pos.x + 22 <= rect.right && pos.x + 22 >= rect.left);//额，还是判定敌人的边处于攻击碰撞区域内更好吧
		bool is_up_in = (pos.y + 9 >= rect.top && pos.y + 9 <= rect.bottom);
		bool is_down_in = (pos.y + 22 <= rect.bottom && pos.y +22 >= rect.top);//复制的时候注意x,y的区分!
		//printf("is_left_in=%d\n", is_left_in);
		//printf("is_right_in=%d\n", is_right_in);
		//printf("is_up_in=%d\n", is_up_in);
		//printf("is_down_in=%d\n", is_down_in);
		//printf("%d\n",(is_left_in || is_right_in) && (is_up_in || is_down_in));
		/*
		if ((is_left_in || is_right_in) && (is_up_in || is_down_in))
		{
			printf("on_hit\n");//又触发不了。。。
		}
		*/
		return (is_left_in || is_right_in) && (is_up_in || is_down_in);
	}

	bool Enemy::Check_Player_collision()const//检查玩家与敌人接触，则把玩家删除。(用bool型把结果返回main函数，让其处理结果，而不是在函数里直接删除玩家。)
		//这也是很遵循函数的功能单一化与模块化的设计思想了
	{
		POINT player_pos = p1->Get_Position();//这p1东西挂上const之后不能访问成员函数???额重启了VS怎么能用了啊???
		//可以解释了。这里形参是一个[常量对象(类)]，对这东西只能操作它的常量成员函数。(就是有const修饰的函数)
		//const成员函数必不会改动这个常量对象的成员变量值，这样，[const]的形参限定符才真的有效(不然这个class里的值就可能会被改掉。。。)

		//刚才对Get_Player_Position()挂上了const修饰，这样它就可以被作为const成员函数调用了。

		//原来它是个non const函数所以编译器认为它不安全，就报错。
		//VS真智能啊啊。
		bool is_left_in = (pos.x+10 <= player_pos.x+10 && pos.x + 17 >= player_pos.x + 10);
		bool is_right_in = (pos.x + 10 <= player_pos.x + 17 && pos.x + 17 >= player_pos.x + 17);
		bool is_up_in = (pos.y + 14 <= player_pos.y + 14 && pos.y + 21 >= player_pos.y + 14);
		bool is_down_in = (pos.y + 14 <= player_pos.y + 21 && pos.y + 21 >= player_pos.y + 21);//复制的时候注意x,y的区分!
		/*
		if ((is_left_in || is_right_in) && (is_up_in || is_down_in))
		{
			printf("is_left_in=%d\n", is_left_in);
			printf("is_right_in=%d\n", is_right_in);
			printf("is_up_in=%d\n", is_up_in);
			printf("is_dwon_in=%d\n", is_down_in);
		}
		*/
		return (is_left_in || is_right_in)&&(is_up_in || is_down_in);//这里做受击判定返回Bool型，主要是方便后面在main中检查玩家受击逻辑。
	}

	void Enemy::draw_attack(CINT)
	{
		if (is_pre_attack || is_attack)
		{
			setlinecolor(WHITE);
			//circle(pos.x, pos.y, RA);
		}
		return;
	}

	void Enemy::move()//现在这里如果要传入确定不动的参数，就可用const <数据类型> & <变量名> 来传参了(在传大数时更高效)
		//敌人坐标是根据玩家位置实时计算的，所以传这个。。。
	{
		const POINT player_pos = p1->Get_Position();
		int delta_x = player_pos.x-pos.x;
		int delta_y = player_pos.y- pos.y;//这里作差的时候正负号已经有了

		//这里有个问题。一但玩家和敌人重叠过久，这个些个dalta就会为0
		//其实一直叠着也行，就是有点鬼畜(
		//但关键是玩家之后一但移动，敌人图层就消失了
		double dim = sqrt(delta_x * delta_x + delta_y * delta_y);//那个斜向的值

		
		if (dim != 0)//和up主的就差这个判断。有了这个判断，它就不会再玩家与敌人重叠过久之后消失。(啊why。。。)
		{
			pos.x += (int)(delta_x * ((double)speed / dim));
			pos.y += (int)(delta_y * ((double)speed / dim));
		}
		
		/*
		enemy_pos.x += (int)(delta_x * ((double)enemy_speed / dim));
		enemy_pos.y += (int)(delta_y * ((double)enemy_speed / dim));
		if (dim == 0)
		{
			printf("enemy_pos.x=%#X,%6lf\n", enemy_pos.x,((double)enemy_speed / dim));
			printf("enemy_pos.y=%#X,%6lf\n", enemy_pos.y, ((double)enemy_speed / dim));//>>inf，不是这个浮点型出的值是啥，好好好是无穷大是吧c
			//额对哦，dim这里可是为0.。除数为0，被除数是常数，那这个是c比0型，结果为无穷。。。。。浮点型溢出了属于是。。。
			//那难怪会直接消失。。。一但这个dim为0，这个坐标直接加/减无穷，那早飞出世界了hhhh
			printf("player_pos.x=%d\n", player_pos.x);
			printf("player_pos.y=%d\n", player_pos.y);
			
		}
		*/
		//所以要把方向向量为0的情况排除掉啊。。。(重合那就位置不改变啊，这不是很好理解么)
		/*
				enemy_pos.x=-2147483486
				enemy_pos.y=-2147483426
				player_pos.x=162
				player_pos.y=222
				enemy_pos.x=162
				enemy_pos.y=222
				player_pos.x=162
				player_pos.y=222
				enemy_pos.x=-2147483486
				enemy_pos.y=-2147483426
				player_pos.x=162
				player_pos.y=222
				//好家伙直接传到外星去(这算直接tp虚空是吧)
				//这种值到底是怎么溢出的啊。。是因为浮点转整型时出现阶码移动问题了吗。。
			*/  
		//这里是调试结果。。。
		if (delta_x > 0)
		{				
			onto_left = false;
		}
		else if (delta_x < 0)
		{	
			onto_left = true;
		}
		
		return;
	}

//vector <int> vint{1};//哦？VS里这个容器可以初始化时赋值？？？？



//int idx_current_anim = 0;//当前动画帧索引
//在认识完动画加载函数之后，这个索引帧就可以退役了，现在加载一个动画直接在动画类里面即可。

//const int PLAYER_ANIM_NUM = 5;//这是玩家贴图动画数，其实后面算的时候写5就行，定义一个常量主要是为了方便理解解释程序吧
//而const这个修饰符是定义一个常量变量，就是它的数据值不可改变，不过这种常量是占内存的。
//但之后每次引用这个常量时都不占内存了。（不会多次分配内存）const的优势在于它有数据类型。
//常量定义用大写字母哦。（比较好看一些。）

//IMAGE sword_left[PLAYER_ANIM_NUM];//定义左右朝向玩家的动画帧类数组。
//IMAGE sword_right[PLAYER_ANIM_NUM];



/*
class POINT 
{
	public:
		int x;
		int y;
};
//好像没有POINT这个数据类型？？？自己装一个？
*/

//static POINT player_pos = {64,64};//好家伙这东西弄的和个正经数据类型似的。。。
//额，这个POINT是windowsAPI自带的结构，用于表示屏幕上的一个点。。。c
//所以结构体储值用花括号？？？	答：是的
//struct学过应该就知道这是什么了吧。？
/*
	typedef struct tagPOINT {
	LONG x; // 点的横坐标
	LONG y; // 点的纵坐标
	} POINT, *PPOINT, *NPPOINT, *LPPOINT;//ok啊，学完struct来看这个，这后面4个都是tagPOINT的别名。。
	这个是POINT。用到了typedef这个别名标识。
*/


/*
void LoadingAnimation()//用来加载每一帧的动画。
{
	for (size_t i =0;i<PLAYER_ANIM_NUM;i++)//size_t是一个数据类型（C中原生），它和sizeof()取到的字节长度的数据类型一致。不过它是一个整型类的东西，可以与int转换。
	//类似的还有wchar_t(记录宽字符的)应该就是UNICODE码，ptrdiff_t,存的指针间距。
	{
		std::wstring path1 = L"test1/sword"+std::to_wstring(i)+L"_left.png";//这个std::wstring是用于储存UTF-16码的数据类型，宽字符串吧。这个16是双字节吧
		//L是个强制转制符，L"X",指把L后面那个字符串中的东西转为UNICODE码。
		//之前有个TCHAR是定义UNICODE宏的，用了这个就算用了UNICODE编码环境了，默认是ANSI好像。
		// ------------不对，TCHAR也是一种宽字节单字节转换类型，就是它。。更具适应性。
		//那个_T是个宏定义，未引用UNICODE宏，_T("X")等效于"X"，应用后_T("X")等效于L"X"，也就是根据编译环境调整转制类型。
		//这个to_wstring()是把输入的整型转化为宽字节字符串形式。在这了是把i的这个整型数据转化为UNICODE格式。(格式化符)
		//'+'是串联字符串。通过这种方法可以来拼凑一个文件路径。	
		loadimage(&sword_left[i],path1.c_str());
		//注意这里“path1”后面有个'.'结构成员操作符，说明path1是个类变量，它内置成员函数。而c_str()可以把path1这个变量存下的字符串转化为C中的string,就是在字符串末尾加“\0”。
		//确实，这个loadimage函数是读c类字符串的。
	}
	for (size_t i = 0; i <PLAYER_ANIM_NUM; i++)//这里在<后加了个'=',它数组取到第六个，破数组下标上限，破坏数组后面那个内存
	{
		std::wstring path2 = L"test1/sword" + std::to_wstring(i) + L"_right.png";
		loadimage(&sword_right[i], path2.c_str());//于是这里就显示访问异常。它这个就算是访问了一个不属于本程序的内存，还去加载（读写？），然后就报错。
		//这个c_str()是格式转换函数。（里面返回一个指向C字符串的常量指针，指进去可以把C++中string类字符串对应内容转为c格式的字符串。）
		//vc6.0里好像这个下标破限没事？？破限确实没事，但要是去访问就出事了。
	}
}//这个函数是初始化动画帧数组。（正常用一次就够了）
*/
//这个加载动画的函数功能已移植到Animation类中。

void clear_enemy(std::vector <Enemy*>& enemy_list)
{
	size_t len = enemy_list.size();
	for (size_t i = 0; i < len; i++)
	{
		//putchar('A');
		delete enemy_list[i];//移除所有敌人。
		//在移除所有敌人之后，这个东西会在释放两个类的内存之后出现读入失败的东西。于是猜想它是否与下面一直在用的size()有关。这样访问可能导致越界访问
	}
	enemy_list.clear();//先清空vector试试看看它是否大小变成0
	//printf("size=%u\n",enemy_list.size());//>>可以了，元素个数为0
	//printf("size=%lu\n", enemy_list.capacity());
	return;
}
//Player :: public: int a;//额不能体外定义成员变量???

bool spwan_enemy(CINT interval, std::vector <Enemy*>& enemy_list)
{
	static auto timer = 0;
	timer += Delta_t;
	if ((timer > interval) && (MAX_MOB_NUM > enemy_list.size()))
	{
		timer = 0;
		Enemy * pNew = new Enemy();
		enemy_list.push_back(pNew);
		return true;
	}
	else
	{
		return false;
	}
}
/*
void printf_special(const int mmm)
{
	printf("HHHHHHHHH,x=%d\n",mmm);
}
*/

class Logic_in_game
{
	Logic_in_game()
	{
	}
	~Logic_in_game()
	{
	}
	void draw_start()
	{
	}
	void draw_game()
	{
	}
};