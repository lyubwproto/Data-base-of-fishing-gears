#pragma once
#include "Gear.h"

class Spinning :public Gear
{
public:
	Spinning();
	~Spinning();
private:
	int spinlength;
	pair<int, int> spintest;
	string spinclass;
	string elasticity;
public:
	int get_spinlength();
	pair<int, int> get_spintest();//хочу получать спинкласс из спинтеста вычислениями
	string get_spinclass();
	string get_elasticity();

	void set_spinlength(int);
	void set_spintest(pair<int, int>);
	string deduce_spinclass(pair<int, int>);
	void set_spinclass(string);
	void set_elasticity(string);

	virtual void print();
	virtual void fill();
	virtual void edit();
	virtual string tostring();
	virtual string save();
	virtual int load(vector<string>);

	void edit_spinlength();
	void edit_spintest();
	void edit_spinclass();
	void edit_elasticity();
};
