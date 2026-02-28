#pragma once
#ifndef RESOURSES_H_
#define RESOURSES_H_

#include <graphics.h>

#include <stdio.h>
#include <math.h>
#include <time.h>
#include <stdlib.h>

#include <wchar.h>
#include <windows.h>

#include <string>
#include <vector>

#pragma comment(lib,"MSIMG32.LIB")//所以这个预编译指令的意思是包含这个静态库(一次)
//这东西是让AlphaBlend可以被支持使用。(之前有一次直接把putimage_aphla粘到另一个源码了，老说用不了原来少了这个)
//#pragma comment是主向机发送特定指令的一个指令(编译器指令好像叫)，让他对编译器开放特定的功能，便于其使用
#pragma comment(lib,"Winmm.LIB")

#define PI 3.1415926535//宏定义是一种预处理操作，它是全局使用的，并且不占内存，不过在之后每次引用到这个宏时，它都会分配一次内存。这东西算预处理，会延长编译时间。。。

#define MAX_MOB_NUM 1

typedef const int& CINT;

typedef const double& CDOUBLE;

typedef const float& CFLOAT;

extern const int FPS;

inline void putimage_alpha(int x, int y, IMAGE* img);

class Atlas
{
public:
	Atlas(const LPCTSTR& path, const LPCTSTR& glint_path, const size_t& num, bool damageable, bool enchantable);//这里把动画类的读字符串路径移植到这里来，主要是开始实现一种功能分离的效果

	Atlas(const LPCTSTR& path, const size_t& num,bool damageable,bool enchantable);

	~Atlas();

	void Flip_pic();

	IMAGE * & Hit_pic(IMAGE* &);

	IMAGE*& Glint_pic(IMAGE*&);

	const std::vector <IMAGE*> Get_Sci()const;

	const std::vector <IMAGE*> Get_Flip_Sci()const;

	const std::vector <IMAGE*> Get_Sci_hit()const;

	const std::vector <IMAGE*> Get_Flip_Sci_hit()const;

	const std::vector <IMAGE*> Get_Sci_glint()const;

	const std::vector <IMAGE*> Get_Flip_Sci_glint()const;
	
	//两个接口。
protected:
	//IMAGE* shadow_e1;
	bool is_flipped;
	//static IMAGE GLINT;//这东西一直解析不了。。

	std::vector <IMAGE* > Sci;
	std::vector <IMAGE* > Flip_Sci;
	std::vector <IMAGE* > Sci_hit;
	std::vector <IMAGE* > Flip_Sci_hit;
	std::vector <IMAGE* > Sci_glint;
	std::vector <IMAGE* > Flip_Sci_glint;
};

class Animation
{
public:
	Animation(const  std::vector <IMAGE*>& pIM_left, const  std::vector <IMAGE*>& pIM_right, const int& interval);//定义动画帧数量在这里已经完成了。
	Animation();//一个空置类，用于应对无法初始化的情况。
	void load_Animation(const  std::vector <IMAGE*>& pIM_left, const  std::vector <IMAGE*>& pIM_right, const int& interval);//定义动画帧数量在这里已经完成了。

	~Animation();//这东西最后是把那些图片资源开的内存放掉，这是一个析构函数，在这个Animation类生命周期结束后自动执行。主要就是在这里释放掉这个类开的内存

	//-----------------------------------非常神奇的索引帧迭代重置思路-------------------------------------//
	CINT Play(const int& x, const int& y, const int& delta, const bool& onto_left,bool is_recycle);//它这里的play函数是独立控制动画播放的


	//CINT Play_inversion(const int& x, const int& y, const int& delta, const bool& onto_left);

	void Play_idx(const int& x, const int& y, const bool& onto_left,CINT idx);//它这里的play函数是独立控制动画播放的

	void Play_idx_t(const int& x, const int& y, const int& delta, const bool& onto_left, CINT idx);

	void Play_glint(CINT &, const bool& ,const POINT &);

	CINT Get_anim_num()const;
private:
	int timer1 = 0;//这个是计时器
	int timer2 = 0;
	int interval_ms = 0;//私有成员每帧动画的间隔时间，单位为ms
	int idx_frame = 0;//索引帧
	//bool is_recycle = false;
	int idx_glint = 0;

	std::vector <IMAGE*> frame_list_left;
	std::vector <IMAGE*> frame_list_right;
};

extern Atlas ep1;

extern Atlas sword_p;

//Atlas sword_p(L"test1/sword_right%lu.png", 5, 1, 1);

extern Atlas sword_p_sweep;

extern Atlas bow_p;

extern Atlas p_button;

#endif 

