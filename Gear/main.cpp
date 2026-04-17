#include "main_menu.h"

int main()
{
	system("chcp 1251");
	main_menu* menu = new main_menu();
	menu->run();
	/*Gear* testGear = new Gear();
	testGear->fill();
	testGear->print();*/
}