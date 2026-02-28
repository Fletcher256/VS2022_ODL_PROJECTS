#pragma once
#ifndef ITEMS_H_
#define ITEMS_H_

#include "resourses.h"

#define _CRT_SECURE_NO_WARNINGS //这个好像没有用

#pragma warning(disable:4996) //规避返回值【scanf】,这个有效。

typedef enum class meun_state
{
	PRE = 0,
	START,
	SELECT,
	IN_GAME
}MS;

typedef struct POINT_D
{
	double x;
	double y;
};

inline double Get_dir(CDOUBLE , CDOUBLE );

class Bullet
{
public:
	//Bullet() = default;//这个是默认的构造与析构函数调用，就是系统默认的无参版本。
	Bullet(DWORD);
	//这东西其实等同于Bullet(){},都是无参空函数。
	//就是有时候这个类，它不用收形参去初始化时，就可用(但是少用这个吧，都多少要带点初始化的其实)
	//Bullet(){}
	//Bullet() = delete;//这个叫删除默认构造函数
	Bullet(char) = delete;//这个是删除收入char类型的构造函数
	~Bullet() = default;
	POINT Get_Bullet_Position()const;

	void draw()const;

	void move();

	void move_p();

	void Init_vector(CDOUBLE, CDOUBLE);

	POINT_D Get_vector()const;

	CINT on_hit();

public:
	POINT bullet_pos{ 0,0 };//结构体可以直接初始化。
	POINT p_v = { 0,0 };
	bool is_pre_shoot = false;
private:
	double speed = 0;
	const int RADIUS = 5;

	//int vector_x = 0;
	//int vector_y = 0;
	POINT_D pre_move_v = { 0,0 };
	//两个方向向量
	int damage = 0;
	DWORD timer_b = 0;
	DWORD COLOR;
};

class Entity//使用虚类成为虚函数吧
{
public:
	virtual void attack() = 0;

	virtual void On_hit(CINT);

	virtual bool Checkalive()const;//这个可以在类外部调用检查实体是否死亡(看私有成员用的)

	virtual const POINT Get_Position()const;

	virtual const POINT& Get_move_vector()const;

	virtual const POINT& Get_attack_vector()const;

	virtual const RECT& Get_Melee_collision()const;

	virtual bool Check_melee_attack()const;

	virtual bool Check_Bullet_collision(Bullet* bullet)const;

	virtual void move() = 0;//现在这里如果要传入确定不动的参数，就可用const <数据类型> & <变量名> 来传参了(在传大数时更高效)

	//绘制玩家动画，贴图。
	virtual void draw();//它使用x轴的加减来判断玩家朝向。额。。。但其实用按键读入来判断是不是更好呢。。万一玩家朝向不是主动改变的呢。。

	virtual void draw_shadow()const;

	virtual void draw_HP()const;

	virtual void clear_bullet();
	//这样干，Bullet就要放到玩家前面定义了，不然编译会识别不到Bullet类。。。

	//这里在类里面声明了一个成员函数，但是它是在类体外定义的。
	//一般的成员函数好像都是定义到外边去的，只保留少量功能简单又重要的成员函数(如get_player_pos这种)留在类内，其它功能复杂，或是for,while太多的函数就可以定义到类外部去
	//类在调用成员函数，析构函数，构造函数这种都是默认以内联形式展开的，这是在调用点直接展开代码而不是拷贝形参在传到函数再处理，那样效率会慢很多。
	//函数调用似乎时间花费就是花在传递形参上面，所以很多函数这里up用引用传参就是为了把程序执行的时间压缩，优化效率。。
	//如果定义体外成员函数，那调用它就和普通函数一样调用。
	//写在体外的好处就是比较好辨认。。(接口在多个文件重用功能的时候可能会连不上就是)
	//利于函数管理吧。。也可以inline一下手动把它设成内联。
	virtual Bullet* Get_bullet(CINT)const;//这里返回值是引用传参。应该不会启动Bullet类的拷贝构造吧。

	virtual void Delete_bullet(CINT);

	virtual CINT& Get_bullet_num()const;

	//void move()override;//处理玩家移动

	virtual void draw_bullet_num();

	virtual void draw_attack(CINT);

	//friend void Enemy::damage_player(PLA &);

	//void Check_injury();

	//const int CheckHP()const;//这个可以在类外部调用检查实体是否死亡(看私有成员用的)

	//绘制玩家动画，贴图。
	virtual void draw_bullet()const;//它使用x轴的加减来判断玩家朝向。额。。。但其实用按键读入来判断是不是更好呢。。万一玩家朝向不是主动改变的呢。。

	virtual void Add_bullet(CINT);
protected:
	Animation* anim_right;

	Animation* anim_right_hit;

	Animation *	anim_right_attack;

	Animation* anim_right_glint;

	bool onto_left = false;//初始化玩家面朝左，后面在移动逻辑中改变其状态来实现贴图转向。

	POINT pos = { 64,64 };//static修饰的话不让使用初始化，但这个普通结构体是允许初始化的

	POINT move_dir = {0,0};//为了处理玩家与子弹的相对运动，需要传入玩家的当前移动向量。

	POINT attack_dir = {0,0};

	int RA = 200;

	int speed;//这里用static前缀处理，VS不会直接报错，但编译会说这是未知的符号，无法处理，直接生成不了程序。hhhc。。

	bool alive = true;

	bool is_attack = false;

	bool is_melee_attack = false;

	bool is_injured = false;

	int HP;
	int MAX_HP;
	int CURRENT_HP;

	DWORD timer_e = 0;
	DWORD color;
	int timer_attack =  -FPS;
	DWORD pre_timer_attack = 0;
	int timer_b = 0;

	int idx = 0;

	RECT Collision;

	RECT Melee_collision;

	const int WIDTH = 16;
	const int HEIGHT = 16;
	int MAX_BULLET_NUM = 0;

	bool is_move_shift = false;

	bool is_pre_attack = false;

	bool is_ranged_attack = false;

	//这里定义四个布尔型来标记玩家的移动状态。

	//int MAX_BULLET_NUM = 0;
	std::vector <Bullet*> bullet_list;//初始加载子弹
	Bullet* pBu = NULL;
};
//暂时这个实体父类先不弄，因为这下又要动更多架构。



class Player;
typedef class Player* PLA;

class Enemy:public Entity
{
public:
	Enemy();//这个构造函数是用来初始化加载玩家的图片，各种信息。

	~Enemy();

	void spwan_enemy();//它们这里开始用引用传参了。const保证它不能被修改，&保证它是那个传入的变量的别名，就是说它完全就是在用那个传入的变量。

	bool Check_Player_collision()const;//检查玩家与敌人接触，则把玩家删除。(用bool型把结果返回main函数，让其处理结果，而不是在函数里直接删除玩家。)

	//bool Check_Bullet_collision(Bullet * bullet)const override;//这个是检查玩家的子弹碰撞逻辑。

	bool Check_Player_melee_collision(const RECT &)const;

	//void On_hit()override;

	void draw_attack(CINT)override;

	//void Add_bullet(CINT)override;

	void attack()override;

	void pre_attack();

	//bool Checkalive()const override;//这个可以在类外部调用检查实体是否死亡(看私有成员用的)

	void move()override;//现在这里如果要传入确定不动的参数，就可用const <数据类型> & <变量名> 来传参了(在传大数时更高效)


	//绘制玩家动画，贴图。
	//void draw()override;//它使用x轴的加减来判断玩家朝向。额。。。但其实用按键读入来判断是不是更好呢。。万一玩家朝向不是主动改变的呢。。

	//void draw_shadow()const;

	//void damage_player(PLA&);

private:
	//bool is_pre_attack = false;

	DWORD timer_et = 0;

};

typedef class Player:public Entity
{
public:
	Player(CINT max_hp,CINT bullet_num,DWORD);//这个构造函数是用来初始化加载玩家的图片，各种信息。]

	//Player(CINT);

	~Player();//释放玩家资源，那也就是调用动画资源的析构函数来释放它吧。。
	
	virtual void process_event();//处理玩家输入信息，这个ExMessage是windows定义的东西，算是消息对列处理(啊不是easyx的啊？？？？)
	
	//void ranged_attack();//这里收子弹列表进来加载与处理位置信息

	void attack()override;
	
	//void clear_bullet();
	//这样干，Bullet就要放到玩家前面定义了，不然编译会识别不到Bullet类。。。

	//这里在类里面声明了一个成员函数，但是它是在类体外定义的。
	//一般的成员函数好像都是定义到外边去的，只保留少量功能简单又重要的成员函数(如get_player_pos这种)留在类内，其它功能复杂，或是for,while太多的函数就可以定义到类外部去
	//类在调用成员函数，析构函数，构造函数这种都是默认以内联形式展开的，这是在调用点直接展开代码而不是拷贝形参在传到函数再处理，那样效率会慢很多。
	//函数调用似乎时间花费就是花在传递形参上面，所以很多函数这里up用引用传参就是为了把程序执行的时间压缩，优化效率。。
	//如果定义体外成员函数，那调用它就和普通函数一样调用。
	//写在体外的好处就是比较好辨认。。(接口在多个文件重用功能的时候可能会连不上就是)
	//利于函数管理吧。。也可以inline一下手动把它设成内联。
	//Bullet * Get_player_bullet(const int& i)const;//这里返回值是引用传参。应该不会启动Bullet类的拷贝构造吧。

	//void Delete_bullet(CINT);
	
	//const int& Get__bullet_num()const;
	
	void move()override;//处理玩家移动

	//void draw_bullet_num();

	void draw_attack(CINT)override;

	//friend void Enemy::damage_player(PLA &);

	//void Check_injury();

	//const int CheckHP()const;//这个可以在类外部调用检查实体是否死亡(看私有成员用的)

	//绘制玩家动画，贴图。
	//void draw_bullet();//它使用x轴的加减来判断玩家朝向。额。。。但其实用按键读入来判断是不是更好呢。。万一玩家朝向不是主动改变的呢。。

	//void Add_bullet();
protected:

	//Animation anim_player_right;//这里这样用运行时会提示报错，说player类用了未初始化的类Animation。。。这东西不能用吗???
	//它那边的解决办法是定义Animation *去new内存出来直接初始化。。
	//额，把Animation类声明放在Player上面这个问题就解决了。。它这个是从上到下编译的。。额所以他。。编译的时候没读到就认为你没有定义这个类了。。
	//但还是说吧，因为class里面的析构函数不能直接调用，这就会造成资源放不掉。。必须进程结束才可释放。。啊啊啊啊啊啊。。。。
	//所以在类里操作类的时候，还是去new一块内存处理私有成员类class最好。 

	POINT MSG = { 0,0 };
	//Animation anim_player_right;
	//up主还定义玩家图片的长与宽，这个。暂时用不到，现在还是用手算的长宽高hh

	bool is_move_up = false;
	bool is_move_down = false;
	bool is_move_left = false;
	bool is_move_right = false;

	DWORD timer_p = 0;
}*PLA;

class Sword :public Player
{
public:
	Sword(CINT max_hp, CINT bullet_num, DWORD COLOR);

	~Sword();

	void attack()override;

	RECT & melee_attack();
	//void melee_attack();

	void draw()override;
private:
	//bool is_melee_attack = false;
};

class Bow :public Player
{
public:
	Bow(CINT max_hp, CINT bullet_num, DWORD COLOR);

	~Bow();

	void attack()override;
	//Bullet * remote_attack();
private:
	//bool is_remote_attack = false;

};

extern int screen_x;

extern 	int screen_y;

extern 	bool running;

extern 	DWORD Delta_t;

extern 	IMAGE shadow_p1;

extern 	IMAGE sweep_right;

extern 	IMAGE sweep_left;

extern 	IMAGE* pGlint;

extern 	MS ms;

extern 	Player* p1;

extern 	ExMessage msg;

bool spwan_enemy(CINT interval, std::vector <Enemy*>& enemy_list);

void clear_enemy(std::vector <Enemy*>& enemy_list);

#endif