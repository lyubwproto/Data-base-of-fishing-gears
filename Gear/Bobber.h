//heir
#pragma once
#include "Gear.h"
class Bobber :public Gear
{
	friend class main_menu;
public:
	Bobber();
	~Bobber();
private:
	string rodkind;
	vector<string> details;
	string bobberkind;
	string reelkind;
public:
	string get_rodkind();
	vector<string> get_details();
	string get_detail(int index);
	string get_bobberkind();
	string get_reelkind();

	void set_rodkind(string newrodkind);
	void set_details(vector <string> newdetails);
	void set_bobberkind(string newbobberkind);
	void set_reelkind(string newreelkind);

	void add_detail(string new_detail);
	void delete_detail(int index);

	virtual void print();
	virtual void fill();
	virtual void edit();
	virtual string tostring();
	virtual string save();
	virtual int load(vector<string>);

	void edit_rodkind();
	void access_details();
	void edit_details();
	void edit_detail(string newdetail, int index);
	void edit_bobberkind();
	void edit_reelkind();

	void user_add_detail();
	void user_delete_detail();
};
