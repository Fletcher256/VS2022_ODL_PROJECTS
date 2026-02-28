#include "Scene.h"

inline void draw_score(CINT score)
{
	setbkmode(TRANSPARENT);//还要设置文字输出时的背景为透明，不让以背景色填充。。。黑色c
	LOGFONT F;//这东西好像动不了，要自己去当前字体形式去改。	
	gettextstyle(&F);//取当前字体属性
	F.lfHeight = 20;//这值好像最小是16左右
	F.lfQuality = NONANTIALIASED_QUALITY;
	F.lfWeight = 1000;
	F.lfCharSet = GREEK_CHARSET;
	//F.lfCharSet = GREEK_CHARSET;
	settextstyle(&F);

	/*
	settextstyle(
		12,
		0,
		GB2312_CHARSET,
		0,
		0,
		FW_BLACK,
		false,
		false,
		false,
		GB2312_CHARSET,
		OUT_TT_PRECIS,
		CLIP_DEFAULT_PRECIS,
		NONANTIALIASED_QUALITY,
		DEFAULT_PITCH | FF_DONTCARE
	);
	//额最后一个参数不会填。。。
	*/
	//settextstyle(12,0,L"F");
	settextcolor(RGB(19, 19, 19));
	TCHAR buffer[256];
	_stprintf_s(buffer, L"ENEMY DEAD :%d", score);
	outtextxy(5, 5, buffer);
	return;
}

int main(void)
{
	//int x = button::Button_state::IDLE;
	//这个东西是class域内的枚举元素，它在全局范围内是有标识的，但是它没办法引用。(就是这个东西它的作用域还是在class内)
	//但是编译器的全局范围内还是能读到这个枚举变量的

	//只要用域操作符一直套娃也是可以引用的

	//enum test1 {k=0,l,j};
	//auto k = 8.9;//可以用啊。。说好的枚举量的命名空间泄露呢。。
	//int y = k;//也行?????这。。VC++6.0里面会说它这个变量类型不匹配啊(额其实不会)
	//额其实这里会出编译不通过的的报错在程序生成时。。。
	//RECT i;//这东西是个结构体。。。保存左上右下的值(结构体的四个参数按顺序分别是。)
	//这些值是左上的x,y坐标(left,top)，右下的x,y坐标(right,bottom)。
	//int y = 98;
	//printf_special(y);

	loadimage(&shadow_p1, L"test1/shadow_p1.png");
	loadimage(&sweep_right, L"test1/sweep_right.png");
	loadimage(&sweep_left, L"test1/sweep_left.png");
	ep1.Flip_pic();
	sword_p.Flip_pic();
	sword_p_sweep.Flip_pic();
	bow_p.Flip_pic();
	//上面在操作全局变量里面声明好的类内部的函数与其它的加载资源用的函数。。。。

	//auto d = 9.9;//这儿就直接帮助d初始化为double了，也就是说auto可以匹配用于初始化变量的类型，并让加了auto关键字的变量变成那种类型。自动匹配类型，初始化变量。

	pEsc = new EscButton(screen_x - 65, 5, 20, 60, L"EXIT");
	pStr = new StartButton(screen_x / 2 - 30, screen_y / 2 - 10, 20, 60, L"PLAY");
	pCot = new CountineButton(screen_x / 2 - 30, screen_y - 60, 20, 60, L"COUNTINE");
	s1 = new Scene(L"test1/background2.png", L"test1/background2_start.png");

	Button* pSz1 = new SizeButton(5, 5, 20, 60, L"256*256", 256, 256);
	Button* pSz2 = new SizeButton(5, 30, 20, 60, L"400*600", 600, 400);

	//Enemy e1(screen_x, screen_y);//初始加载敌人
	PLA pSwd = new Sword(1561, 15, 0XB8D03C);//这里输入DWORD的话，写入的是RGB，它会读成BGR所以要反过来写
	PLA pBow = new Bow(384, 5, 0X969696);
	//这个默认版本的delete释放之后不会把原pBow给置空的。。。

	//printf("s=%#X,b=%#X\n",(int)pSwd,(int)pBow);

	i1 = new Inventory(screen_x / 2 - 90, screen_y - 29, 24, 180, L"Inventory");
	i1->add_item(pSwd);
	i1->add_item(pBow);
	i1->Get_store(p1, 0);
	initgraph(screen_x, screen_y, 1);

	//printf("%d\n",mciSendString(_T("open BGM/Game1.mp3 alias bgm"), NULL, 0, NULL));//>>0
	//用了这个之后，帧率会变高。。。60帧得调下40帧才能保持原有的帧数。。这。。
	//printf("%d\n", mciSendString(_T("open BGM/hit4.mp3 alias hit"), NULL, 0, NULL));//>>296,打开失败才会返回非0
	//测试结果是，它必须为mp3格式才能打开。
	//且网易云下的这种要转一下格式才能用。
	//这个手机录的不知道为什么也用不了。。
	//就LMMS的能用。。。

	mciSendString(_T("open BGM/Game1.mp3 alias bgm"), NULL, 0, NULL);
	mciSendString(_T("open BGM/hit4.mp3 alias hit"), NULL, 0, NULL);

	mciSendString(_T("setaudio bgm volume to 0"), NULL, 0, NULL);//把BGM声音调到0
	/*
	printf("Please input the screen size (S or L):");
	char vc = '0';
	scanf("%c", &vc);
	if (vc == 'S')
	{
		initgraph(screen_x, screen_y, EX_SHOWCONSOLE);
		//initgraph(screen_x, screen_y);

		loadimage(&t1_background1, _T("test1/background1.png"));//这个是图片文件路径，即xx/xxx/xxx..
		loadimage(&t1_back_start1, _T("test1/background1_start.png"));
		//printf("sizeof(t1_background1)=%lu\n",sizeof(t1_background1));
		//>>sizeof(t1_background1)=136,啊啊啊？？？？？
		//难怪之前用malloc申请sizeof(IMAGE)大小的内存不够用，这个加载的图片这么大吗。。。

	}
	else if (vc == 'L')
	{
		screen_x = 600;
		screen_y = 400;
		initgraph(screen_x, screen_y, EX_SHOWCONSOLE);
		//initgraph(screen_x, screen_y);

		loadimage(&t1_background2, _T("test1/background2.png"));
		loadimage(&t1_back_start2, _T("test1/background2_start.png"));
	}
	*/

	//还有就是网易云下的怎么播不了。。。。

	std::vector <Enemy* > enemy_list;//初始加载敌人

	//它是一个类（class），类似结构体的东西。好像不一样。
	//结构体它是变量的一个集合，用'.'来引用其中成员。这是C里面的自定义数据类型。
	//而类是C++里的特有类型。它里面可以封装内部函数
	//比如下面第27，28行的sword.getwidth()，sword.getheight()，这两个都是IMAGE的成员函数
	//IMAGE sword;
	//IMAGE sword_1;//这个东西用来存放转动的剑图片（下一帧）

	/*
	int sword_width, sword_height;
	sword_width = sword.getwidth();
	sword_height = sword.getheight();//这些是在取“sword”这个地址对应图片的长与宽，而长与宽好像是IMAGE这个类的成员变量。
	*/

	//所以sword相当于单个变量指针，test1_background1相当于文件夹地址取值指针？
	/*
	loadimage(&sword,//这个东西是对象指针，也就是那个图片对象的地址。它是要访问它的地址。
		_T("test1/sword1.png")//这样操作有种把图片“赋给”图片对象（IMAGE）的感觉
		 sword_width = 16,			// 图片的拉伸宽度
		 sword_height = 16,		// 图片的拉伸高度
		 bResize = true);//这样也可以实现图片局部显示。
		 //将文档中图片加载到ab这个“图片变量”上。
	*/
	//loadimage(&sword,_T("test1/sword2.png"));//将文档中图片加载到ab这个“图片变量”上。现在可以说，就是[类]上了，图片的长与宽应该是自动保存到“sword”这个类变量中的width 与 height上，后面可以被它的成员函数调用了。

	/*
	 Resize(
		&sword,
		 sword_width =64,
		 sword_height =128
	);//这里在拉伸图片。（实际上是在局部显示图片而非缩放。。。）
	*/

	int score = 0;


	size_t a = 0;
	size_t& i = a;//直接用引用传参，来加快i值的分配
	BeginBatchDraw();//创建一个缓冲区画布,东西都画这上面

	while (running)
	{
		DWORD start_time = GetTickCount();
		//------------------------------------玩家操作部分-------------------------------------------//
		while (peekmessage(&msg))
		{
			if (ms == MS::PRE)
			{
				pSz1->Check_hit(&msg);
				pSz2->Check_hit(&msg);
			}
			else if (ms == MS::START)
			{
				pEsc->Check_hit(&msg);
				pStr->Check_hit(&msg);
			}
			else if (ms == MS::SELECT)
			{
				pCot->Check_hit(&msg);
				i1->Check_hit(&msg);
				pEsc->Check_hit(&msg);
			}
			else
			{
				p1->process_event();
				pEsc->Check_hit(&msg);
			}
		}

		/*
		if (b_esc.Get_hit_state())
		{
			clear_enemy(enemy_list);
			//running =false;
		}
		//按钮的功能是封装起来的，这样写在主循环里不合适
		*/
		//pEsc->on_hit();
		//这个protected与private都是在类的作用域外无效。(使用本继承体系下所有指针都是如此，它只在继承体系内部可见(可使用。))
		if (ms == MS::IN_GAME)
		{
			spwan_enemy(2000,enemy_list);
			p1->Add_bullet(FPS * 10);
			p1->move();
			//e1.move(p1);

			p1->attack();

			for (auto i = 0; i < (s1->Get_scene_bullet()).size(); i++)
			{
				(s1->Get_scene_bullet())[i]->move_p();
			}
			for (auto i = 0; i < (s1->Get_scene_bullet_enemy()).size(); i++)
			{
				(s1->Get_scene_bullet_enemy())[i]->move_p();
			}
			//Bullet* pB = NULL;
			//pB = p1->attack();
			for (i = 0; i < enemy_list.size(); i++)//敌人受击检测
			{
				enemy_list[i]->On_hit(0);
				if ((enemy_list[i]->Check_Player_melee_collision((p1->Get_Melee_collision()))) && (p1->Check_melee_attack()))
				{
					printf("HIT\n");
					enemy_list[i]->On_hit(7);
				}
				for (size_t j = 0; j < p1->Get_bullet_num(); j++)
				{
					if (enemy_list[i]->Check_Bullet_collision((p1->Get_bullet(j))))//每一个子弹都检查过去。。
					{
						mciSendString(_T("play hit from 0"), NULL, 0, NULL);
						//???现在放这个音效怎么会卡一下？？？
						//好像如果把bgm同时与这个音效开启，这个卡顿感就会消失。(好像是因为bgm的播放会拐帧率)
						//这。。单独只放这个hit音效，它触发时会卡一下，但是即使帧率上去了，它hit时还是会卡一下。。。
						enemy_list[i]->On_hit((p1->Get_bullet(j))->on_hit());//先让敌人alive为false
						//if()
						p1->Delete_bullet(j);
						break;
						//播放受击音效
						/*
						if (!enemy_list[i]->Checkalive())
						{
							Enemy* pE = enemy_list[i];//存下来这个要删除的敌人的地址(之后容器内部大调整，这个地址怕是不保，先存下)
							//这个思路是可以的。先把要动的容器内部元素值存下，(它一般是指针)之后再决定是否delete(这个操作意味着这个地址作废，所以它的位置要慎重决定。)

							//现在要考虑如何删除这个敌人，并在容器中做出合理的善后事宜了。
							delete pE;//先释放似乎也行hh

							for (size_t k = i; k < (enemy_list.size() - 1); k++)//原来这里用的j。。估计是有读取重复了导致冲突
							{
								enemy_list[k] = enemy_list[k + 1];//所有值前移
							}

							//这，这个内存似乎还是会有溢出的风险。。
							//如果一次大量击杀敌人，就会出现内存泄露。。。(确实，如果一次秒掉，这个enemy_list会读出来-1，那这样它就for不出来了)
							//杀太快好像会出现内存泄露似乎
							//杀的慢，这个for运行似乎还是良好的
							//还有就是那个400，400大小的图老会出问题。会出现RGB绘图异常，估计是子弹绘制出绘图窗口多次出问题。

							//swap(enemy_list[i],enemy_list.back());//先将要删掉的元素移到末尾,作者这个思路快又好，但是会让敌人次序变得无序。

							enemy_list.pop_back();//删除最后一个值

							score++;//加分。
							break;
							//额，这次怎么稳定了????（优化之后。）

							//delete pE;//最后释放这个敌人的内存。

							//作者那个思路是先把那个要删除的元素与最后一个元素交换，再把最后一个元素删掉。(也不用迭代器hhh)
							//不过这个会导致敌人次序乱掉。。。
							//还有一个。。作者它是把子弹碰撞和敌人删除分开(两个for)写的。。额这个也许有其必要。。
							//之后就是有血条的，碰撞不一定死亡啊。。
						}
						*/
					}

				}
				for (size_t k = 0; k < (s1->Get_scene_bullet()).size(); k++)
				{
					if (enemy_list[i]->Check_Bullet_collision((s1->Get_scene_bullet())[k]))//每一个子弹都检查过去。。
					{
						mciSendString(_T("play hit from 0"), NULL, 0, NULL);
						//???现在放这个音效怎么会卡一下？？？
						//好像如果把bgm同时与这个音效开启，这个卡顿感就会消失。(好像是因为bgm的播放会拐帧率)
						//这。。单独只放这个hit音效，它触发时会卡一下，但是即使帧率上去了，它hit时还是会卡一下。。。
						enemy_list[i]->On_hit((s1->Get_scene_bullet())[k]->on_hit());//先让敌人alive为false
						//if()
						std::swap((s1->Get_scene_bullet())[k], (s1->Get_scene_bullet()).back());//和尾部子弹交换位置
						delete (s1->Get_scene_bullet()).back();
						(s1->Get_scene_bullet()).pop_back();//释放尾部子弹内存
						break;

					}

				}
				///if(!(p1->Get_player_bullet_num()))

			}


			for (i = 0; i < enemy_list.size(); i++)//这里尝试把受击判定与死亡判定分开写。
				//这样可以了。果然两个东西不能放在一起写吗。。受击之后先上标记，再在死亡判定这里来判断是否死亡
				//可能是内部修改容器的有效元素个数导致外面某个地方破限访问
				//先标记是否受击，再回到这里来集中处理死亡的结果，显然更为从容。
			{
				if (!enemy_list[i]->Checkalive())
				{
					Enemy* pE = enemy_list[i];//存下来这个要删除的敌人的地址(之后容器内部大调整，这个地址怕是不保，先存下)
					//这个思路是可以的。先把要动的容器内部元素值存下，(它一般是指针)之后再决定是否delete(这个操作意味着这个地址作废，所以它的位置要慎重决定。)

					//现在要考虑如何删除这个敌人，并在容器中做出合理的善后事宜了。
					delete pE;//先释放似乎也行hh
					/*
					for (size_t k = i; k < (enemy_list.size() - 1); k++)
					{
						enemy_list[k] = enemy_list[k + 1];//所有值前移
					}
					*/
					//这，这个内存似乎还是会有溢出的风险。。
					//如果一次大量击杀敌人，就会出现内存泄露。。。(确实，如果一次秒掉，这个enemy_list会读出来-1，那这样它就for不出来了)
					//杀太快好像会出现内存泄露似乎
					//杀的慢，这个for运行似乎还是良好的
					//还有就是那个400，400大小的图老会出问题。会出现RGB绘图异常，估计是子弹绘制出绘图窗口多次出问题。

					score++;//加分。
					std::swap(enemy_list[i], enemy_list.back());
					enemy_list.pop_back();//删除最后一个值	
					//delete pE;//最后释放这个敌人的内存。

					//作者那个思路是先把那个要删除的元素与最后一个元素交换，再把最后一个元素删掉。(也不用迭代器hhh)
					//不过这个会导致敌人次序乱掉。。。
					//还有一个。。作者它是把子弹碰撞和敌人删除分开(两个for)写的。。额这个也许有其必要。。
					//之后就是有血条的，碰撞不一定死亡啊。。
				}
			}


			for (i = 0; i < enemy_list.size(); i++)
			{
				enemy_list[a]->move();
				enemy_list[a]->pre_attack();
				enemy_list[a]->attack();
				//putchar('2');
			}
			p1->On_hit(0);
			for (i = 0; i < enemy_list.size(); i++)
			{
				if (enemy_list[i]->Check_Player_collision())
				{
					p1->On_hit(5);
				}
			}
			for (i = 0; i < s1->Get_scene_bullet_enemy().size(); i++)
			{
				if (p1->Check_Bullet_collision((s1->Get_scene_bullet_enemy())[i]))//每一个子弹都检查过去。。
				{
					mciSendString(_T("play hit from 0"), NULL, 0, NULL);
					//???现在放这个音效怎么会卡一下？？？
					//好像如果把bgm同时与这个音效开启，这个卡顿感就会消失。(好像是因为bgm的播放会拐帧率)
					//这。。单独只放这个hit音效，它触发时会卡一下，但是即使帧率上去了，它hit时还是会卡一下。。。
					p1->On_hit((s1->Get_scene_bullet_enemy())[i]->on_hit());//先让敌人alive为false
					//if()
					std::swap((s1->Get_scene_bullet_enemy())[i], (s1->Get_scene_bullet_enemy()).back());//和尾部子弹交换位置
					delete (s1->Get_scene_bullet_enemy()).back();
					(s1->Get_scene_bullet_enemy()).pop_back();//释放尾部子弹内存
					break;

				}
			}
		}
		s1->clear_bullet();

		//printf("spwan successful,enemy_list.size()=%u\n", enemy_list.size());
	//>>spwan successful,enemy_list.size()=0,一直这样。?????
	//明明追加都成功了呀。。。大小咋还是0。。

		/*
		static int counter = 0;//计数器,但为什么要在循环中写变量定义。。（。。疑惑）
		//static修饰符在编译时只执行一次，也就是分配一次内存后同类这种语句不再执行了[永远静态]
		if (++counter % 5 == 0)//这个是若循环主循环执行五次（屏幕每5帧运行更新一帧）
			++idx_current_anim;//自增一次引导帧
		//printf("counter=%d\n",counter);
		idx_current_anim = idx_current_anim % PLAYER_ANIM_NUM;
		*/
		//这个/**/内的东西意思是当循环进行5次时将索引帧向下加一，即更新一帧。当索引帧值达到最后一帧时（这里是5帧，所以玩家动画数为5），比如这个值为5.它会返回0，也就是重置动画（重新播放动画），
		//不过这个东西已经弃用，现在使用Animation类来控制播放所有类型的动画。
		//p1.player_speed = 5;//不重置这个玩家speed会自己除到0，然后。。就没了。。

		/*
		if (is_move_up)
		{

			if (is_move_shift)
			{
				player_speed = 2;
				//printf("sf_up\n");
			}
			player_pos.y -= player_speed;
		}

		if (is_move_down)
		{

			if (is_move_shift)
			{
				player_speed = 2;
				//printf("sf_down\n");
			}
			player_pos.y += player_speed;
		}

		if (is_move_left)
		{

			onto_left = true;
			if (is_move_shift)
			{
				player_speed = 2;
				//printf("sf_left\n");
			}

			if (is_move_up)
			{
					player_speed /= 1.414;
			}
			else if (is_move_down)
			{
				player_speed /= 1.414;
			}
			player_pos.x -= player_speed;
		}

		if (is_move_right)
		{

			onto_left = false;
			if (is_move_shift)
			{
				player_speed = 2;
				//printf("sf_right\n");
				//在这里重载printf()函数会导致读入键盘队列的速度变慢，去掉之后这些测试用的printf，shift与其他键同时按下就不会出问题(它就会流畅了)。所以这就是性能优化的方面了嘛。
				//所以printf()这种函数调用也是会占消息队列读入的速度么。(会导致队列堵死??)
				//确实，这个printf()会严重拖慢进程速度，导致队列卡死。。
			}

			if (is_move_up)
			{
				player_speed /= 1.414;
			}
			else if (is_move_down)
			{
				player_speed /= 1.414;
			}//这里使用if-else语句会比较繁杂。
			player_pos.x += player_speed;
		}//在主循环中来根据上面读取输入的循环的标记结果来在下面写4个if判断来真正改变玩家位置，实现每帧更新位置。
		//printf("idx_current_anim = %d\n", idx_current_anim );
		*/



		//--------------------------------------------以上是玩家操作处理部分-------------------------------------------------//

		//--------------------------------------------以下是画面绘制部分-----------------------------------------------------// 

		cleardevice();//清空当前画布，即这个窗口画面（上一次绘图）
		// 没cleardevice好像也行，就是敌人阴影好像会重叠//
		// 额是图层的原因。。次序。。
		//中间应该是绘图。绘图在缓冲区画布上

		//LoadingAnimation();//加载动画函数引用
		//-----------------------绘制画面-----------------------------//

		/*
		if (vc == 'S')//小窗口
		{
			putimage(0, 0, &t1_background1);//输出背景图片
		}
		else if (vc == 'L')//大窗口
		{
			putimage(0, 0, &t1_background2);//输出背景图片
		}
		*/
		//DWORD end_time_t = GetTickCount();
		//Delta_t = start_time - end_time_t;
		//不用上面这两个东西，这个Delta_t它每次循环都会更新，放在全局变量里面这是可以读到的。



		//e1.draw(Delta_t);
		//顺便一说，这个for的遍历速度好像还不是最快的，因为它还要每次实时计算enemy_list的容器长度
		if (ms == MS::PRE)
		{
			pSz1->draw_button();
			pSz2->draw_button();
		}
		else if (ms == MS::START)
		{
			s1->draw_bk();
			s1->draw_string(L"ITEM WARS");
			pEsc->draw_button();
			pStr->draw_button();
		}
		else if (ms == MS::SELECT)
		{
			s1->draw_bk();
			pEsc->draw_button();
			pCot->draw_button();
			i1->draw_button();
		}
		else
		{
			s1->draw_bk();

			p1->draw_shadow();

			p1->draw_attack(330);

			p1->draw_bullet();

			s1->draw_bullet();

			for (i = 0; i < enemy_list.size(); i++)
			{
				enemy_list[i]->draw_shadow();//阴影绘制与敌人贴图绘制要分开啊。。不然就会图层重叠。。。
				enemy_list[i]->draw();
				enemy_list[i]->draw_HP();
				enemy_list[i]->draw_bullet_num();
				enemy_list[i]->draw_attack(3);
				enemy_list[i]->Add_bullet(FPS * 80);
				//putchar('2');
			}

			p1->draw_HP();
			p1->draw_bullet_num();

			p1->draw();

			pEsc->draw_button();

			if (!(p1->Checkalive()))
			{
				TCHAR buffer[256];
				_stprintf_s(buffer, L"失败了\n击杀敌人数:%d", score);
				int msgboxID1 = MessageBox//这里开始涉及基本的弹窗交互了
				(
					GetHWnd(),//获得窗口句柄，使用windowsAPI编辑窗口
					buffer,//窗口内文本,使用字符串格式
					_T("Game over"),//窗口头标题
					MB_RETRYCANCEL | MB_ICONQUESTION | MB_DEFBUTTON1//第一个显示retry与cancel两个键,第二个显示弹窗样式为一个?的图标，第三个显示默认选项提示，即着重强调第一个键即retry这个键

					//这个东西可以自定义那个按钮按下去之后的返回值，对返回值进行处理可以实现弹窗交互
				);
				switch (msgboxID1)
				{
				case (IDRETRY):
				{
					clear_enemy(enemy_list);
					flushmessage();//键盘操作流(消息对列)要清了，不然挂了下次重开时残留的输出流还在处理。。。。。
					//不清不行。。。会残留啊果然
					//Sleep(1000);
					//不愧是动态内存，重置数组就是方便。。。循环重开功能成功实现(by_malloc)
					score = 0;
					if (p1 == pSwd)
					{
						pSwd = new Sword(1561, 15, 0XB8D03C);
						i1->refresh_store(pSwd, 0);
					}
					else
					{
						pBow = new Bow(384, 5, 0X969696);
						i1->refresh_store(pBow, 1);//要更新格子啊
					}
					delete p1;
					i1->Get_store(p1, 0);
					ms = MS::SELECT;
					break;
				}
				case (IDCANCEL):
				{
					running = false;//开关。比如游戏结束，'x'玩家胜利，程序返回false，窗口关闭
					break;
				}
				}
				//break;//谁写的break????
			}
			draw_score(score);
		}

		/*
		int len = enemy_list.size();//如果不是个循环的话，那这个其实会更快(单独对这个for来说的话。)
		for (unsigned int i = 0; i < len; i++)
		{
			enemy_list[i]->draw(Delta_t);
			//putchar('2');
		}
		*/
		//up主这里还用了一个c++11的新特性来直接迭代。。
	/*
		for ( Enemy * e : enemy_list)//这个for不是传统的三个式子，它是直接可以遍历vector中的每个元素，对其直接可以进行操作
		{
			e->draw(Delta_t);//这个语句里面可以对vector中的每个元素从高到低依次操作一遍同样的式子。
		}//也是挺不错的。。
	*/


	//这。。玩家和敌人重叠一小会儿之后敌人的图像就渲染消失了。。。
	//额这个delta到底是什么

	//printf("Delta_t=%lu\n",Delta_t);
	//这个delta应该是主循环更新的单次间隔时间，传进去是用来给Play函数算时间用的
	//注意这个输出图像,这个就是所谓的图像绘制，和那些画圆一个性质。

	/*
	if (onto_left)
	{
		putimage_alpha(player_pos.x, player_pos.y, &sword_left[idx_current_anim]);//在屏幕（64，64）坐标处读取动画的每一帧，每一次循环读一次
	}
	else
		putimage_alpha(player_pos.x, player_pos.y, &sword_right[idx_current_anim]);
	*/
	//这是一个弃用的对玩家移动朝向的判断(if)与输出语句

	/*
	rotateimage(
		&sword_1,//存放旋转后的图片
		&sword,//原图片
		PI/180,//转动角度
		 true,
		false);//这里控制它为false，即不使用高质量旋转，这样图片就不会扩大了。
	//像这种函数，里面只要填那个对应形参的数据类型即可。

	sword = sword_1;//把sword_1图像内的内容复制到sword上
	//但是这样有一个问题。每次复制图像，它的清晰度就会下降一些，就会出现一直转一直转然后图像就没了（没为一个点），它是慢慢边旋转，边变形（也能用来做个动画嘛）
	//就是它复制会丢失精确度。。。
	//这是原图库函数工具的局限性。所以动画只能靠多个关键帧拼接。。最为合适。
	//即[序列帧]动画
	//关键帧动画就是molang控制的那个骨骼模型动画。
	putimage(16, 16, &sword_1);//这个坐标(200,200)是图片加载的左上角坐标，函数作用是取ab地址输出图片于制定坐标上
	*/
	//上面/**/这是一个rotateimage的简单测试。


		FlushBatchDraw();//将缓冲区与当前画布（已清空）交换，来进行一次画面更新。
		//Sleep(10);
		//以上为更新一次画面

		//以下语句是在锁帧率为60帧
		DWORD end_time = GetTickCount();


		Delta_t = end_time - start_time;//末减初啊啊啊
		//printf("%lu\n",Delta_t);//这里的值一直为0原因是每次运行都是以毫秒计算的，这个long int它根本存不下来。。。。只好锁帧了。。
		if (Delta_t < FPS)
			Sleep(FPS - Delta_t);//这个是补帧用的
		Delta_t = (FPS);//有这一条才可以稳定控速率。想要依靠那设备不稳定的Delta_t是不现实的，还是直接指定60帧最好，让动画切换稳定。	
		//播放bgm之后，这个帧率会被提到原来的两倍。。。。
	}

	EndBatchDraw();

	clear_enemy(enemy_list);

	delete pStr;
	delete pEsc;
	delete pCot;
	delete pSwd;
	delete pBow;
	delete pSz2;
	delete pSz1;
	delete s1;
	delete pGlint;

	closegraph();

	return 0;
}