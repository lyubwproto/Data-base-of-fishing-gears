#include "Bobber.h"
#include "Spinning.h"
#include <fstream>

class main_menu
{
public:
	main_menu();
	~main_menu();
private:
	vector<Gear*> gears;
	void print_all();
public:
	void friend_test();
	void run();
	void edit_menu();
	void sort_menu();
	void filter_menu();
	void filterandsort_menu();
	void save_all();
	void save_current(vector<Gear*>, string adress);
	void load_all();
	void add_Gear();
	
	void add_class_Gear();
	void add_class_Bobber();//класс поплавочных удочек
	void add_class_Spinning();

	void edit_Gear();
	void delete_Gear();

	void sort_byName(vector<Gear*>);
	void sort_byWeight(vector<Gear*>);

	void filter_bySpecies();
	void filter_byReservoir();
	void filter_bySkill();
	void filter_byShop();
	void filter_byClass();

};

