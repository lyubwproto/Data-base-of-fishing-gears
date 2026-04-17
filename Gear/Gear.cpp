#include "Gear.h"

Gear::Gear()
{
	cout << "Gear has been created\n";
	minimal_length = 6;
	name = "unknown name";
	max_weight = -1;
	reservoir = "unknown reservoir";
	skill_level = -1;

};

Gear ::~Gear() {
	cout << "Gear has been destroyed.\n";
}
string Gear::get_name()
{
	return name;
}
vector<string> Gear::get_speciesy() {
	return species;
}
string Gear::get_species(int index)
{
	if (index < 0 || index >= species.size())
	{
		cout << "Введён неверный индекс.";
		return 0;
	}
	return species[index];
}
int Gear::get_weight()
{
	return max_weight;
}
string Gear::get_reservoir()
{
	return reservoir;
}
int Gear::get_level() {
	return skill_level;
}
vector<string> Gear::get_shops() {
	return shop;
}
string Gear::get_shop(int index) {
	if (index < 0 || index >= shop.size())
	{
		cout << "Введён неверный индекс.";
		return 0;
	}
	return shop[index];
}

void Gear::set_name(string newname)
{
	if (newname == "" or newname == " ") {
		cout << "Имя не может быть пустым\n";
		return;
	}
	name = newname;
};
void Gear::set_species(vector<string> newspecies)
{
	species.clear();
	species = newspecies;
}
void Gear::set_weight(int newweight) {
	if (newweight < -1)
	{
		cout << "Неверный максимальный вес\n";
		return;
	}
	max_weight = newweight;
};
void Gear::set_reservoir(string newreservoir)
{
	if (newreservoir == "" or newreservoir == " ")
	{
		cout << "Поле водоёма не может быть пустым\n";
		return;
	}
	reservoir = newreservoir;
}
void Gear::set_level(int newlevel) {
	if (newlevel < -1)
	{
		cout << "Неверный уровень навыка\n";
		return;
	}
	skill_level = newlevel;
};
void Gear::set_shop(vector<string> newshop)
{
	shop.clear();
	shop = newshop;
};

void Gear::add_species(string newspecies)
{
	species.push_back(newspecies);
};
void Gear::add_shop(string newshop)
{
	shop.push_back(newshop);
};
void Gear::print()
{
	cout << "Название удилища: " << name << "\n";
	if (species.empty()) cout << "Список видов пуст" << "\n";
	else
	{
		cout << "Виды рыб: \n";
		for (int i = 0; i < species.size(); i++) cout << species[i] << "\n";
	}
	cout << "Максимальный вес: " << max_weight << "\n";
	cout << "Название водоёма: " << reservoir << "\n";
	cout << "Уровень навыка: " << skill_level << "\n";
	if (shop.empty()) cout << "Список магазинов пуст\n";
	else
	{
		cout << "Список магазинов: \n";
		for (int i = 0; i < shop.size(); i++) cout << shop[i] << "\n";
	}
};
void Gear::fill()
{
	string buff;
	int intbuff;
	cout << "Введите название рыболовной снасти: ";
	getline(cin, buff);
	set_name(buff);
	cout << "\nВведите виды рыб (введите 0, чтобы завершить): ";
	while (true)
	{
		getline(cin, buff);
		if (buff == "0")
			break;
		add_species(buff);
	}
	cout << "\nВведите максимальный вес рыбы: ";
	cin >> intbuff;
	set_weight(intbuff);
	cout << "Введите вид водоёма: ";
	cin.ignore();
	getline(cin, buff);
	set_reservoir(buff);
	cout << "\nВведите необходимый уровень навыка (от 0 до 3): ";
	cin >> intbuff;
	set_level(intbuff);
	cout << "\nВведите известные магазины (введите 0 чтобы закончить): ";
	cin.ignore();
	while (true)
	{
		getline(cin, buff);
		if (buff == "0")
			break;
		add_shop(buff);
	};

};

void Gear::edit() {
	string buff;
	int intbuff;

	while (1)
	{
		cout << "Выберите, что будете редактировать. \n1. Название. \n2. Виды рыб.\n3. Максимальный вес\n4. Водоём.\n5. Необходимый уровень навыка.\n6. Популярныe магазины.\n";
		cout << "0. Exit\n";
		getline(cin, buff);
		intbuff = cast_to_int(buff);
		switch (intbuff)
		{
		case 1:
			edit_name();
			break;
		case 2:
			access_speciesy();
			break;
		case 3:
			edit_weight();
			break;
		case 4:
			edit_reservoir();
			break;
		case 5:
			edit_level();
			break;
		case 6:
			access_shops();
			break;
		case 0:
			return;
		default:
			cout << "\nНекорректный ввод!!!\n";
		}
	}
	
}

void Gear::edit_name()
{
	string buff;
	cout << "Введите новое название: ";
	cin.ignore();
	getline(cin, buff);
	set_name(buff);
}

void Gear::edit_weight() {
	string buff;
	int intbuff;
	cout << "Введите новый вес: ";
	getline(cin, buff);
	intbuff = cast_to_int(buff);
	set_weight(intbuff);
}
 
void Gear::edit_reservoir() {
	string buff;
	cout << "Введите новый водоём: ";
	cin.ignore();
	getline(cin, buff);
	set_reservoir(buff);
}

void Gear::edit_level() {
	string buff;
	int intbuff;
	cout << "Введите новый необходимый уровень навыка: ";
	getline(cin, buff);
	intbuff = cast_to_int(buff);
	set_level(intbuff);
}

void Gear::access_speciesy()
{
	int intbuff;
	string buff;
	if (species.size() == 0)
	{
		cout << "Список видов рыб пуст.\nВыберите действие \n1. Добавить \n";
		getline(cin, buff);
		if (buff == "1")
			user_add_species();
		else
			cout << "\nНекорректный ввод!!!\n";
		return;

	}
	while (1)
	{
		cout << "Виды рыб: \n" << "Выберите действие \n1. Добавить \n2. Редактировать\n3. Удалить \n0. Exit \n";
		cin.ignore();
		getline(cin, buff);
		intbuff = cast_to_int(buff);
		switch (intbuff)
		{
		case 1:
			user_add_species();
			break;
		case 2:
			edit_speciesy();
			break;
		case 3:
			user_delete_species();
			break;
		case 0:
			return;
		default:
			cout << "\nIncorrecrt input!!!\n";
		}
	}
}	

void Gear::user_add_species()
{
	string buff;
	cout << "Введите новый вид ";
	getline(cin, buff);
	add_species(buff);
}

void Gear::user_delete_species()
{
	int intbuff;
	cout << "Виды рыб: \n";
	for (int i = 0; i < species.size(); i++)
	{
		cout << i + 1 << ". " << species[i] << "\n";
	}
	cout << "Введите номер вида, который хотите удалить.\n";
	cin >> intbuff;
	delete_species(intbuff - 1);
}

void Gear::edit_speciesy()
{
	string buff;
	int intbuff;
	cout << "Виды рыб: \n";
	for (int i = 0; i < species.size(); i++)
	{
		cout << i + 1 << ". " << species[i] << endl;
	}
	cout << "Введите номер вида, который хотите изменить ";
	cin >> intbuff;
	if (intbuff < 0 or intbuff >= species.size()) {
		cout << "Incorrect input";
		return;
	}
	cout << "Введите вид заместо того: ";
	getline(cin, buff);
	edit_species(buff, intbuff);
}

void Gear::access_shops()
{
	string buff;
	int intbuff;
	if (shop.size() == 0)
	{
		cout << "Список магазинов пуст.\n";
		cin >> intbuff;
		if (intbuff == 1)
			user_add_shop();
		else
			cout << "\nIncorrect input!!!\n";
	}
	while (1)
	{
		cout << "Mагазины.\nВыберите действие: \n1. Добавить. \n2. Редактировать. \n3. Удалить. \n0. Выйти \n";
		cin >> intbuff;
		switch (intbuff)
		{
		case 1:
			user_add_shop();
			break;
		case 2:
			edit_shops();
			break;
		case 3:
			user_delete_shop();
			break;
		case 0: 
			return;
		default:
			cout << "\nIncorrect input!!!\n";
		}
	}
}

void Gear::edit_species(string newspecies, int index)
{
	if (newspecies == "" or newspecies == " ")
	{
		cout << "Incorrect input";
		return;
	}
	species[index] = newspecies;
}

void Gear::user_add_shop()
{
	string buff;
	cout << "Введите новый магазин ";
	getline(cin, buff);
	add_shop(buff);
}

void Gear::user_delete_shop() {
	string buff;
	int intbuff;
	cout << "Shops: \n";
	for (int i = 0; i < shop.size(); i++)
		cout << i + 1 << ". " << shop[i];
	cout << "\nВведите номер магазина для удаления: ";
	cin >> intbuff;
	delete_shop(intbuff - 1);
}

void Gear::edit_shops() {
	string buff;
	int intbuff;
	cout << "Shops: \n";
	for (int i = 0; i < shop.size(); i++)
	{
		cout << i + 1 << ". " << shop[i] << endl;
	}
	cout << "Введите номер магазина, который хотите изменить. \n";
	cin >> intbuff;
	intbuff = intbuff - 1;
	if (intbuff < 0 or intbuff >= shop.size())
	{
		cout << "\nIncorrect input!!!\n";
		return;
	}
	cout << "Введите новый магазин: ";
	getline(cin, buff);
	edit_shop(buff, intbuff);
}

void Gear::edit_shop(string newshop, int index) {
	if (newshop == "" or newshop == " ") {
		cout << "\nIncorrect input!!!\n";
		return;
	}
	shop[index] = newshop;
}

string Gear::tostring() {
	string totalstring = "";
	totalstring += name + "\n";
	if (species.empty())
		totalstring += "The species list is empty.\n";
	else
	{
		totalstring += "<Species>\n";
		for (int i = 0; i < species.size(); i++)
		{
			totalstring += species[i] + "\n";
		}
		totalstring += "</Species>\n";
	};
	totalstring += to_string(max_weight);
	totalstring += "\n";
	totalstring += reservoir + "\n";
	totalstring += to_string(skill_level) + "\n";

	if (shop.empty())
		totalstring += "The shops list is empty.\n";
	else
	{
		totalstring += "<Shop>\n";
		for (auto& company : shop)
			totalstring += company + "\n";
		totalstring += "</Shop>\n";
	}
	return totalstring;
}
string Gear::save()
{
	string totalstring = "<Gear>\n";
	totalstring += tostring();
	totalstring += "</Gear>\n";
	return totalstring;
}

int Gear::load(vector<string> tokens)
{
	if (tokens.size() < minimal_length)
	{
		cout << "некорректная загрузка\n";
		return 0;
	}
	
	int k = 0;
	int t = 0;
	set_name(tokens[k++]);
	if (tokens[k++] == "<Species>")
	{
		while (tokens[k] != "</Species>") {
			add_species(tokens[k++]);
		}
		k++;
	}
	t = cast_to_int(tokens[k++]);
	set_weight(t);
	set_reservoir(tokens[k++]);
	t = cast_to_int(tokens[k++]);
	set_level(t);
	if (tokens[k++] == "<Shop>")
	{
		while (tokens[k] != "</Shop>")
		{
			add_shop(tokens[k++]);
		}
		k++;
	}
	string s = typeid(*this).name();
	bool b = s == "class Gear";
	if (k != tokens.size() && b)
		cout << "Некорректная загрузка\n";
	return k;
}

void Gear::delete_species(int index)
{
	if (index < 0 or index >= species.size())
	{
		cout << "Введён неверный индекс.\n";
		return;
	}
	species.erase(species.begin() + index);
}

void Gear::delete_shop(int index)
{
	if (index < 0 or index >= shop.size())
	{
		cout << "Введён неверный индекс.\n";
		return;
	}
	shop.erase(shop.begin() + index);
}