#include "Bobber.h"

Bobber::Bobber()

{
	cout << "Bobber rod has been created\n";
	rodkind = "Unknown kind\n";
	bobberkind = "Unknown bobberkind";
	reelkind = "Unknown reelkind";
}

Bobber::~Bobber()
{
	cout << "Bobber rod has been deleted";
}

string Bobber::get_rodkind() {
	return rodkind;
}
vector<string> Bobber::get_details()
{
	return details;
}
string Bobber::get_detail(int index)
{
	if (index < 0 || index >= details.size())
	{
		cout << "Введён неверный индекс.";
		return 0;
	}
	return details[index];
}
string Bobber::get_bobberkind()
{
	return bobberkind;
}
string Bobber::get_reelkind()
{
	return reelkind;
}

void Bobber::set_rodkind(string newrodkind)
{
	if (newrodkind == "" or newrodkind == " ")
	{
		cout << "The rod kind cannot be empty.";
		return;
	}
	rodkind = newrodkind;
}
void Bobber::set_details(vector<string> newdetails)
{
	details.clear();
	details = newdetails;
}
void Bobber::set_bobberkind(string newbobberkind)
{
	if (newbobberkind == "" or newbobberkind == " ")
	{
		cout << "The bobber kind cannot be empty.";
		return;
	}
	bobberkind = newbobberkind;
}
void Bobber::set_reelkind(string newreelkind)
{
	if (newreelkind == "" or newreelkind == " ") {
		cout << "The reel kind cannot be empty.";
		return;
	}
	reelkind = newreelkind;
}

void Bobber::add_detail(string newdetail)
{
	if (newdetail == "" or newdetail == " ") {
		cout << "The detail cannot be empty.";
		return;
	}
	details.push_back(newdetail);
}
void Bobber::delete_detail(int index) {
	if (index < 0 or index >= details.size())
	{
		cout << "The index is wrong.";
		return;
	}
	details.erase(details.begin() + index);
}

void Bobber::print()
{
	cout << "Название поплавочного удилища: " << name << "\n";
	cout << "Тип поплавочного удилища: " << rodkind << endl;
	if (details.empty()) cout << "The details list is empty!!";
	else
	{
		cout << "Детали: " << endl;
		for (int i = 0; i < details.size(); i++) cout << details[i] << endl;
	}
	cout << "Тип поплавка: " << bobberkind << endl;
	cout << "Тип катушки: " << reelkind << endl;
	if (species.empty()) cout << "Список видов пуст" << "\n";
	else
	{
		cout << "Виды рыб: \n";
		for (int i = 0; i < species.size(); i++) cout << species[i] << "\n";
	}
	cout << "Максимальный вес: " << max_weight << "\n";
	cout << "Название водоёма: " << reservoir << "\n";
	cout << "Уровень навыка: " << skill_level << "\n";
	if (shop.empty()) cout << "Список магазинов пуст";
	else
	{
		cout << "Список магазинов: \n";
		for (int i = 0; i < shop.size(); i++) cout << shop[i] << "\n";
	}
}
void Bobber::fill() {
	string buff;
	int intbuff;
	cout << "Введите название снасти: ";
	getline(cin, buff);
	set_name(buff);
	cout << "Введите тип поплавочного удилища: ";
	getline(cin, buff);
	set_rodkind(buff);
	cout << "Введите список деталей (введите 0, чтобы завершить)\n";
	while (true)
	{
		getline(cin, buff);
		if (buff == "0")
			break;
		add_detail(buff);
	}
	cout << "Введите тип поплавка: ";
	getline(cin, buff);
	set_bobberkind(buff);
	cout << "Введите тип катушки: ";
	getline(cin, buff);
	set_reelkind(buff);
	cout << "Введите виды рыб (введите 0, чтобы завершить): ";
	while (true)
	{
		getline(cin, buff);
		if (buff == "0")
			break;
		add_species(buff);
	}
	cout << "Введите максимальный вес рыбы: ";
	cin >> intbuff;
	set_weight(intbuff);
	cout << "Введите вид водоёма: ";
	cin.ignore();
	getline(cin, buff);
	set_reservoir(buff);
	cout << "Введите необходимый уровень навыка (от 0 до 3): ";
	cin >> intbuff;
	set_level(intbuff);
	cout << "Введите магазины (введите 0 чтобы закончить): ";
	cin.ignore();
	while (true)
	{
		getline(cin, buff);
		if (buff == "0")
			break;
		add_shop(buff);
	};
};

string Bobber::tostring()
{
	string totalstring = Gear::tostring();
	totalstring += rodkind + "\n";
	if (details.empty())
		totalstring += "Список деталей пуст\n";
	else
	{
		totalstring += "<Details>\n";
		for (int i = 0; i < details.size(); i++)
		{
			totalstring += details[i] + "\n";
		}
		totalstring += "</Details>\n";
	}
	totalstring += bobberkind + "\n";
	totalstring += reelkind + "\n";
	return totalstring;
}

string Bobber::save()
{
	string totalstring = "<Bobber>\n";
	totalstring += tostring();
	totalstring += "</Bobber>\n";
	return totalstring;
}

int Bobber::load(vector<string> tokens)
{
	int k = Gear::load(tokens);
	int t = 0;
	set_rodkind(tokens[k++]);
	if (tokens[k++] == "<Details>")
	{
		while (tokens[k] != "</Details>")
		{
			add_detail(tokens[k++]);
		}
		k++;
	}
	set_bobberkind(tokens[k++]);
	set_reelkind(tokens[k++]);
	return k;
}

void Bobber::edit()
{
	string buff;
	int intbuff;
	while (1)
	{
		cout << "Выберите, что будете редактировать. \n1. Название.\n2. Тип удилища.\n3. Детали. \n4. Тип поплавка.\n5. Тип катушки.\n6. Виды.\n7. Максимальный вес. \n8. Водоём.\n9. Навык.\n10. Магазины.\n0. Exit\n";
		getline(cin, buff);
		intbuff = cast_to_int(buff);
		switch (intbuff)
		{
		case 1:
			edit_name();
			break;
		case 2:
			edit_rodkind();
			break;
		case 3:
			access_details();
			break;
		case 4:
			edit_bobberkind();
			break;
		case 5:
			edit_reelkind();
			break;
		case 6:
			access_speciesy();
			break;
		case 7:
			edit_weight();
			break;
		case 8:
			edit_reservoir();
			break;
		case 9:
			edit_level();
			break;
		case 10:
			access_shops();
			break;
		case 0:
			return;
		default:
			cout << "\nIncorrect input!!!\n";
		}
	}
}
void Bobber::edit_rodkind()
{
	string buff;
	cout << "Введите новый тип удилища";
	getline(cin, buff);
	set_rodkind(buff);
}
void Bobber::access_details()
{
	string buff;
	int intbuff;
	if (details.size() == 0)
	{
		cout << "Список деталей пуст. \nВыберите действие \n1. Добавить \n";
		getline(cin, buff);
		if (buff == "1")
			user_add_detail();
		else
			cout << "\nIncorrect input!!!\n";
		return;
	}
	while (1)
	{
		cout << "Выберите действие: \n1. Добавить \n2. Редактировать\n3. Удалить \n0. Exit \n";
		cin >> intbuff;
		switch (intbuff)
		{
		case 1:
			user_add_detail();
			break;
		case 2:
			edit_details();
			break;
		case 3:
			user_delete_detail();
			break;
		case 0:
			return;
		default:
			cout << "\nIncorrect input!!!\n";
		}
	}
}
void Bobber::user_add_detail()
{
	string buff;
	cout << "Введите деталь, введите 0, чтобы выйти: \n";
	getline(cin, buff);
	if (buff == "0")
		return;
	add_detail(buff);
}
void Bobber::edit_details()
{
	string buff;
	int intbuff;
	cout << "Детали: \n";
	for (int i = 0; i < details.size(); i++)
	{
		cout << i + 1 << ". " << details[i] << "\n";
	}
	cout << "Введите номер детали, которую хотите изменить.";
	cin >> intbuff;
	intbuff = intbuff - 1;
	if (intbuff < 0 or intbuff >= details.size())
	{
		cout << "\nIncorrect inout!!!\n";
		return;
	}
	cout << "Введите новую деталь.";
	getline(cin, buff);
	edit_detail(buff, intbuff);
}
void Bobber::edit_detail(string newdetail, int index)
{
	if (newdetail == "" or newdetail == " ")
	{
		cout << "Название детали не может быть пустым.\n";
		return;
	}
	details[index] = newdetail;
}
void Bobber::user_delete_detail()
{
	string buff;
	int intbuff;
	cout << "Детали: \n";
	for (int i = 0; i < details.size(); i++)
	{
		cout << i + 1 << ". " << details[i] << "\n";
	}
	cout << "Введите номер детали, которую хотите удалить.";
	cin >> intbuff;
	intbuff = intbuff - 1;
	details.erase(details.begin() + intbuff);
}
void Bobber::edit_bobberkind()
{
	string buff;
	cout << "Введите новый тип поплавка";
	getline(cin, buff);
	set_bobberkind(buff);
}
void Bobber::edit_reelkind()
{
	string buff;
	cout << "Введите новый тип катушки";
	getline(cin, buff);
	set_reelkind(buff);
}