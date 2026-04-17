#pragma once
#include "Functions.h"

class Gear
{
public:
	Gear();
	~Gear();
protected:
	int minimal_length;
	string name;
	vector<string> species;
	int max_weight;
	string reservoir; //дл€ какого водоЄмa
	int skill_level; //сложность 1-3
	vector<string> shop; //попул€рные/лучшие магазины
public:
	string get_name();
	vector<string> get_speciesy();
	string get_species(int index);
	int get_weight();
	string get_reservoir();
	int get_level();
	vector<string> get_shops();
	string get_shop(int index);

	void set_name(string newname);
	void set_species(vector<string> newspecies);
	void set_weight(int newweight);
	void set_reservoir(string newreservoir);
	void set_level(int newlevel);
	void set_shop(vector<string> newshop);

	void add_species(string newspecies);
	void add_shop(string newshop);
	void delete_species(int index);
	void delete_shop(int index);
	void edit_species(string newspecies, int index);
	void edit_shop(string newshop, int index);

	void edit_name();
	void edit_speciesy();
	void edit_weight();
	void edit_reservoir();
	void edit_level();
	void edit_shops();
	void access_speciesy();
	void access_shops();

	void user_add_species();
	void user_delete_species();
	void user_add_shop();
	void user_delete_shop();

	virtual void print();
	virtual void fill();
	virtual void edit();
	virtual int load(vector<string>);
	virtual string tostring();
	virtual string save();
};