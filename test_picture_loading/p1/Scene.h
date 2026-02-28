#pragma once
#ifndef SCENE_H_
#define SCENE_H_

#include "items.h"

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

//inline void draw_score(CINT);

typedef class Button//按钮。。现在，让它成为基类。
	//作者把检查受击之后触发的事件写在纯虚函数内部，这样就可以把按钮触发之后的事件封装在特定子类内部。不过这里。。额我是直接标记的是否受击hhh
{
public:
	Button(const int& x, const int& y, const int& height, const int& width, const LPCTSTR& path);//也有用rect传的，但这个。。不太合适我这种架构吧。。

	~Button();//不写空的构造函数类，强制用这种特定形参表的类
	virtual void Check_hit(ExMessage* msg);

	bool Get_hit_state()const;

	virtual void draw_string();

	virtual void draw_button();
	
	virtual void Set_button(CINT x, CINT y, CINT height, CINT width);

	virtual RECT Get_button()const;

public:
	enum class Button_state//用枚举标记按钮状态
		//不过作者用的enum class类，这东西它就是不会把枚举变量的操作域开放到全局去，这样就不会使命名空间重用导致混乱了
	{
		IDLE = 0,
		HOVER,
		PRESS
	};
protected:
	virtual void on_hit() = 0;
protected:

	RECT button_region;

	LPCTSTR buffer;

	bool is_hit = false;

	Button_state B_s = Button_state::IDLE;//这个东西用了enum class类之后只能动用原来枚举类内部元素的特定值
}*PBUT;

class Inventory :public Button
{
public:
	Inventory(const int& x, const int& y, const int& height, const int& width, const LPCTSTR& path);

	~Inventory();

	void Check_hit(ExMessage* msg)override;

	void draw_button()override;

	void on_hit()override;

	void add_item(PLA& p);

	void refresh_store(PLA p, CINT num);

	void Get_store(PLA& p1, CINT num);
private:

	IMAGE inventory;
	IMAGE inventory_idx;
	int idx;
	std::vector <Player*> pSto;
};

class CountineButton :public Button
{
public:

	CountineButton(const int& x, const int& y, const int& height, const int& width, const LPCTSTR& path);

	void on_hit()override;
};

class StartButton :public Button
{
public:

	StartButton(const int& x, const int& y, const int& height, const int& width, const LPCTSTR& path);

	void on_hit()override;
};

class EscButton :public Button
{
public:

	EscButton(const int& x, const int& y, const int& height, const int& width, const LPCTSTR& path);

	void on_hit()override;

};
class SizeButton :public Button
{
public:

	SizeButton(const int& x, const int& y, const int& height, const int& width, const LPCTSTR& path, CINT s_x, CINT s_y);

	void on_hit()override;
private:
	int sx;
	int sy;
};

class Scene
{
public:
	Scene(const LPCTSTR& bk_path, const LPCTSTR& bk_start_path);

	~Scene();

	void draw_string(const LPCTSTR& buffer);

	void Set_region();

	void draw_bk()const;

	void draw_bullet()const;

	void clear_bullet();

	std::vector <Bullet*>& Get_scene_bullet();

	std::vector <Bullet*>& Get_scene_bullet_enemy();
public:
	
private:
	IMAGE background;//定义一个图片对象,注意这个test1是那个放图片文件夹的名字,background1是那个图片的名字。
	IMAGE background_start;
	RECT background_region;
	std::vector <Bullet*> Scene_bullet_p;
	std::vector <Bullet*> Scene_bullet_e;
};

extern Inventory* i1 ;

extern Button* pEsc;

extern Button* pStr;

extern Button* pCot ;

extern Scene* s1 ;

#endif