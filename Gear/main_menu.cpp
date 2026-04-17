#include "main_menu.h"

main_menu::main_menu()
{
	cout << "Main menu has been created\n";
};

void main_menu::run()
{
	string buff;
	int intbuff;
	load_all();
	cout << "Данные были загружены.\n";
	//friend_test();
	while (1) {
		cout << "1. Print all \n2. Edit \n3. Sort menu\n4. Filter \n5. Filter + sort. \n6. Save \n7. Load \n0. Exit \n";
		getline(cin, buff);
		intbuff = cast_to_int(buff);
		switch (intbuff)
		{
		case 1:
			print_all();
			break;
		case 2:
			edit_menu();
			break;
		case 3:
			sort_menu();
			break;
		case 4:
			filter_menu();
			break;
		case 5:
			filterandsort_menu();
			break;
		case 6:
			save_all();
			break;
		case 7:
			load_all();
			break;
		case 0:
			return;
		default:
			cout << "\nIncorrect input!!!\n";
		}
	}
};

void main_menu::print_all()
{
	if (gears.empty())
		cout << "Список рыболовных снастей пуст\n";
	else
	{
		cout << "Список рыболовных снастей: \n";
		for (int i = 0; i < gears.size(); i++)
		{
			cout << i + 1 << ". ";
			gears[i]->print();
		}
	}
};

void main_menu::save_all()
{
	ofstream save;
	save.open("Gears DB.txt");

	if (gears.empty())
		cout << "Список рыболовных снастей пуст\n";
	else
	{
		for (int i = 0; i < gears.size(); i++)
		{
			save << gears[i]->save();
		}
	}
	cout << "Сохранено\n";
}

void main_menu::save_current(vector<Gear*> current_list, string adress)
{
	ofstream save;
	save.open(adress);

	if (current_list.empty())
		save << "Список рыболовных снастей пуст\n";
	else
	{
		for (int i = 0; i < current_list.size(); i++)
		{
			save << current_list[i]->save();
		}
	}
	cout << "Сохранено.\n";
}

void main_menu::load_all()
{
	ifstream load;
	string buffer;
	vector<string> tokens;
	load.open("Gears DB.txt");
	while (getline(load, buffer))
	{
		tokens.clear();
		if (buffer == "<Gear>")
		{
			Gear* new_gear = new Gear();
			while (getline(load, buffer))
			{
				if (buffer == "</Gear>")
					break;
				tokens.push_back(buffer);
			}
			new_gear->load(tokens);
			gears.push_back(new_gear);
		}
		if (buffer == "<Bobber>")
		{
			Bobber* new_gear = new Bobber();
			while (getline(load, buffer))
			{
				if (buffer == "</Bobber>")
					break;
				tokens.push_back(buffer);
			}
			new_gear->load(tokens);
			gears.push_back(new_gear);
		}
		if (buffer == "<Spinning>")
		{
			Spinning* new_gear = new Spinning();
			while (getline(load, buffer))
			{
				if (buffer == "</Spinning>")
					break;
				tokens.push_back(buffer);
			}
			new_gear->load(tokens);
			gears.push_back(new_gear);
		}	
	}
}

void main_menu::edit_menu()
{
	string buff;
	int intbuff;

	while (1)
	{
		cout << "Edit menu\n1. Add gear\n2. Edit gear\n3. Delete gear\n0. Exit\n";
		getline(cin, buff);
		intbuff = cast_to_int(buff);
		switch (intbuff)
		{
		case 1:
			add_Gear();
			break;
		case 2:
			edit_Gear();
			break;
		case 3:
			delete_Gear();
			break;
		case 0:
			return;
		default:
			cout << "\nIncorrect input!!!\n";
		}
	}
}

void main_menu::add_Gear()
{
	string buff;
	int intbuff;

	while (1)
	{
		cout << "Добавление новой рыболовной снасти. Выберите тип: \n1. Удилище \n2. Поплавочное удилище \n3. Спиннинг \n0. Выход в главное меню.\n";
		getline(cin, buff);
		intbuff = cast_to_int(buff);
		switch (intbuff)
		{
		case 1:
			add_class_Gear();
			break;
		case 2:
			add_class_Bobber();
			break;
		case 3:
			add_class_Spinning();
			break;
		case 0:
			return;
		default:
			cout << "\nIncorrect input!!!\n";
		}
	}
}

void main_menu::add_class_Gear()
{
	Gear* newGear = new Gear();
	newGear->fill();
	gears.push_back(newGear);
	cout << "Рыболовная снасть успешно добавлена:)\n";
}
void main_menu::add_class_Bobber()
{
	Bobber* newGear = new Bobber();
	newGear->fill();
	gears.push_back(newGear);
	cout << "Поплавочное удилище успешно добавлено.\n";
}
void main_menu::add_class_Spinning()
{
	Spinning* newGear = new Spinning();
	newGear->fill();
	gears.push_back(newGear);
	cout << "Спиннинг успешно добавлен.\n";
}

void main_menu::edit_Gear()
{
	print_all();
	string buff;
	int intbuff;
	cout << "Выберите номер рыболовной снасти для редактирования: ";
	getline(cin, buff);
	intbuff = cast_to_int(buff);
	if ((intbuff < 1) or (intbuff > gears.size()))
	{
		cout << "\nIncorrect number!!!\n";
		return;
	}
	gears[intbuff - 1]->edit();
}
void main_menu::delete_Gear()
{
	print_all();
	string buff;
	int intbuff;
	cout << "Выберите номер рыболовной снасти для удаления\n";
	getline(cin, buff);
	intbuff = cast_to_int(buff);
	if ((intbuff < 1) or (intbuff > gears.size()))
	{
		cout << "\nIncorrect number!!!\n";
		return;
	}
	cout << "Вы действительно хотите удалить рыболовную снасть? нажмите +\n";
	getline(cin, buff);
	if (buff == "+")
		gears.erase(gears.begin() + (intbuff - 1));
}

void main_menu::sort_menu()
{
	string buff;
	int intbuff;
	if (gears.empty())
	{
		cout << "Список пуст.\n";
		return;
	}
	while (1)
	{
		cout << "Сортировка по: \n1. Названию\n2. Весу \n0. Exit\n";
		getline(cin, buff);
		intbuff = cast_to_int(buff);
		switch(intbuff)
		{
		case 1:
			sort_byName(gears);
			break;
		case 2:
			sort_byWeight(gears);
			break;
		case 0:
			return;
		default:
			cout << "\nIncorrect input!!!\n";
		}
	}
}
void main_menu::sort_byName(vector<Gear*> unsorted_gears)
{
	vector<Gear*> sorted_gears;
	string buff;
	int j;
	cout << "Сортировать по возрастанию или убыванию? (V/U)" << endl;
	sorted_gears.push_back(unsorted_gears[0]);
	getline(cin, buff);
	if (buff == "V")
	{
		for (int i = 1; i < unsorted_gears.size(); i++)
		{
			for (j = 0; j < sorted_gears.size(); j++)
				if (unsorted_gears[i]->get_name() < sorted_gears[j]->get_name())
					break;
			sorted_gears.insert(sorted_gears.begin() + j, gears[i]);

		}
	}
	else if (buff == "U")
	{
		for (int i = 1; i < unsorted_gears.size(); i++)
		{
			for (j = 0; j < sorted_gears.size(); j++)
				if (unsorted_gears[i]->get_name() > sorted_gears[j]->get_name())
					break;
			sorted_gears.insert(sorted_gears.begin() + j, unsorted_gears[i]);
		}
	}
	else
	{
		cout << "Incorrect input!!!\n";
		return;
	}
	cout << "Отсортированный по имени список: \n";
	for (int i = 0; i < sorted_gears.size(); i++)
	{
		cout << i + 1 << ". ";
		sorted_gears[i]->print();
	};
	cout << "Сохранить отсортированный список? (yes/no) \n";
	getline(cin, buff);
	if (buff == "yes")
		save_current(sorted_gears, "Sorted_by_name.txt");
}
void main_menu::sort_byWeight(vector<Gear*> unsorted_gears)
{
	vector<Gear*> sorted_gears;
	string buff;
	int j;
	cout << "Сортировать по возрастанию или убыванию? (V/U)" << endl;
	sorted_gears.push_back(unsorted_gears[0]);
	getline(cin, buff);
	if (buff == "V")
	{
		for (int i = 1; i < unsorted_gears.size(); i++)
		{
			for (j = 0; j < sorted_gears.size(); j++)
				if (unsorted_gears[i]->get_weight() < sorted_gears[j]->get_weight())
					break;
			sorted_gears.insert(sorted_gears.begin() + j, gears[i]);

		}
	}
	else if (buff == "U")
	{
		for (int i = 1; i < unsorted_gears.size(); i++)
		{
			for (j = 0; j < sorted_gears.size(); j++)
				if (unsorted_gears[i]->get_weight() > sorted_gears[j]->get_weight())
					break;
			sorted_gears.insert(sorted_gears.begin() + j, unsorted_gears[i]);
		}
	}
	else
	{
		cout << "Incorrect input!!!\n";
		return;
	}
	cout << "Отсортированный по максимальному весу список: \n";
	for (int i = 0; i < sorted_gears.size(); i++)
	{
		cout << i + 1 << ". ";
		sorted_gears[i]->print();
	};
	cout << "Сохранить отсортированный список? (yes/no) \n";
	getline(cin, buff);
	if (buff == "yes")
		save_current(sorted_gears, "Sorted_by_weight.txt");

}

void main_menu::filter_menu()
{
	string buff;
	int intbuff;
	if (gears.empty())
	{
		cout << "Список рыболовных снастей пуст.\n";
		return;
	}
	while (1)
	{
		cout << "Фильтрация по:\n1. Виду рыб \n2. Водоёму\n3. Уровню навыка\n4. магазинам\n5. По классу\n0. Exit" << endl;
		getline(cin, buff);
		intbuff = cast_to_int(buff);
		switch (intbuff)
		{
		case 1:
			filter_bySpecies();
			break;
		case 2:
			filter_byReservoir();
			break;
		case 3:
			filter_bySkill();
			break;
		case 4:
			filter_byShop();
			break;
		case 5:
			filter_byClass();
			break;
		case 0:
			return;
		default:
			cout << "\nIncorrect input!!!\n";
		}
	}
}
void main_menu::filter_bySpecies()
{
	string buff;
	cout << "Введите вид рыбы: \n";
	getline(cin, buff);
	vector<Gear*> filtered_gears;
	int i, j;
	for (i = 0; i < gears.size(); i++)
	{
		for (j = 0; j < gears[i]->get_speciesy().size(); j++)
		{
			if (gears[i]->get_speciesy()[j] == buff)
				break;
		}
		if (j != gears[i]->get_speciesy().size())
		{
			filtered_gears.push_back(gears[i]);
		}
	}
	if (filtered_gears.empty())
	{
		cout << "По вашим данным ничего не найдено.\n";
		return;
	}
	cout << "Отфильтрованный по виду список снастей: " << endl;
	for (int i = 0; i < filtered_gears.size(); i++)
	{
		cout << i + 1 << ". ";
		filtered_gears[i]->print();
	}
	cout << "Сохранить отфильтрованный список? (yes/no) \n";
	getline(cin, buff);
	if (buff == "yes")
		save_current(filtered_gears, "Filtered_by_species.txt");

}
void main_menu::filter_byReservoir()
{
	string buff;
	cout << "Введите водоём: \n";
	getline(cin, buff);
	vector<Gear*> filtered_gears;
	for (int i = 0; i < gears.size(); i++)
	{
		if (gears[i]->get_reservoir() == buff)
			filtered_gears.push_back(gears[i]);
	}
	if (filtered_gears.empty())
	{
		cout << "По вашим данным ничего не найдено.\n";
		return;
	}
	cout << "Отфильтрованный по водоёму список снастей: " << endl;
	for (int i = 0; i < filtered_gears.size(); i++)
	{
		cout << i + 1 << ". ";
		filtered_gears[i]->print();
	}
	cout << "Сохранить отфильтрованный список? (yes/no) \n";
	getline(cin, buff);
	if (buff == "yes")
		save_current(filtered_gears, "Filtered_by_reservoir.txt");
}
void main_menu::filter_bySkill()
{
	string buff;
	int intbuff;
	cout << "Введите уровень навыка от 1 до 3: \n";
	getline(cin, buff);
	intbuff = cast_to_int(buff);
	vector<Gear*> filtered_gears;
	for (int i = 0; i < gears.size(); i++)
	{
		if (gears[i]->get_level() == intbuff)
			filtered_gears.push_back(gears[i]);
	}
	if (filtered_gears.empty())
	{
		cout << "По вашим данным ничего не найдено.\n";
		return;
	}
	cout << "Отфильтрованный по уровню навыка список снастей: " << endl;
	for (int i = 0; i < filtered_gears.size(); i++)
	{
		cout << i + 1 << ". ";
		filtered_gears[i]->print();
	}
	cout << "Сохранить отфильтрованный список? (yes/no) \n";
	getline(cin, buff);
	if (buff == "yes")
		save_current(filtered_gears, "Filtered_by_skill.txt");
}
void main_menu::filter_byShop()
{
	string buff;
	cout << "Введите магазин: \n";
	getline(cin, buff);
	vector<Gear*> filtered_gears;
	int i, j;
	for (i = 0; i < gears.size(); i++)
	{
		for (j = 0; j < gears[i]->get_shops().size(); j++)
		{
			if (gears[i]->get_shops()[j] == buff)
				break;
		}
		if (j != gears[i]->get_shops().size())
		{
			filtered_gears.push_back(gears[i]);
		}
	}
	if (filtered_gears.empty())
	{
		cout << "По вашим данным ничего не найдено.\n";
		return;
	}
	cout << "Отфильтрованный по магазину список снастей: " << endl;
	for (int i = 0; i < filtered_gears.size(); i++)
	{
		cout << i + 1 << ". ";
		filtered_gears[i]->print();
	}
	cout << "Сохранить отфильтрованный список? (yes/no) \n";
	getline(cin, buff);
	if (buff == "yes")
		save_current(filtered_gears, "Filtered_by_shop.txt");
}
void main_menu::filter_byClass() {
	string buff, s;
	cout << "Введите класс снастей для фильтрации: \n";
	getline(cin, buff);
	vector<Gear*> filtered_gears;
	for (int i = 0; i < gears.size(); i++)
	{
		s = typeid(*gears[i]).name();
		//bool b = s == "class " + buff;
		if (s == "class " + buff)
			filtered_gears.push_back(gears[i]);
	}
	if (filtered_gears.empty())
	{
		cout << "По данным критериям ничего не найдено\n";
		return;
	}
	cout << "Отфильтрованный по классу список снастей: \n";
	for (int i = 0; i < filtered_gears.size(); i++)
	{
		cout << i + 1 << ". ";
		filtered_gears[i]->print();
	}
	cout << "Сохранить отфильтрованный список? (yes/no) \n";
	getline(cin, buff);
	if (buff == "yes")
		save_current(filtered_gears, "Filtered_by_class.txt");
}
void main_menu::filterandsort_menu()
{
	string buff;
	string s;
	int intbuff;
	if (gears.empty())
	{
		cout << "Список пуст.\n";
		return;
	}
	cout << "Введите класс снастей для фильтрации: \n";
	getline(cin, buff);
	vector<Gear*> filtered_gears;
	for (int i = 0; i < gears.size(); i++)
	{
		s = typeid(*gears[i]).name();
		if (s == "class " + buff)
			filtered_gears.push_back(gears[i]);
	}
	if (filtered_gears.empty())
	{
		cout << "Список пуст.\n";
		return;
	}
	
	while (1)
	{
		cout << "Сортировка по: \n1. Названию\n2. Весу \n0. Exit\n";
		getline(cin, buff);
		intbuff = cast_to_int(buff);
		switch(intbuff)
		{
		case 1:
			sort_byName(filtered_gears);
			break;
		case 2:
			sort_byWeight(filtered_gears);
			break;
		case 0:
			return;
		default:
			cout << "\nIncorrect input!!!\n";
		}
	}
}

void main_menu::friend_test()
{
	string s;
	for (int i = 0; i < gears.size(); i++)
	{
		s = typeid(*gears[i]).name();
		if (s == "class Bobber")
		{
			Bobber* converted = dynamic_cast<Bobber*>(gears[i]);
			cout << converted->rodkind + " ";
		}
		//else
			//cout << bobber[i]->bobberkind;
	}
	cout << "\n";
}

