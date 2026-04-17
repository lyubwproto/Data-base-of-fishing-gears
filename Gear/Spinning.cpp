#include "Spinning.h"

Spinning::Spinning()
{
	cout << "Spinning class has been created.\n";
	spinlength = -1;
	spintest = { -1, -1 };
	spinclass = "Unknown spinning class";
	elasticity = "Unknown spinning elasticity";

}
Spinning::~Spinning()
{
	cout << "Spinning class has been deleted.\n";
}

int Spinning::get_spinlength()
{
	return spinlength;
}
pair<int, int> Spinning::get_spintest()
{
	return spintest;
}
string Spinning::get_spinclass()
{
	return spinclass;
}
string Spinning::get_elasticity()
{
	return elasticity;
}

void Spinning::set_spinlength(int newspinlength)
{
	if (newspinlength < 0)
	{
		cout << "Некорректное значение длины.\n";
		return;
	}
	spinlength = newspinlength;
}
void Spinning::set_spintest(pair<int, int> newspintest)
{
	spintest = newspintest;
}
string Spinning::deduce_spinclass(pair<int, int> spintest) {
	cout << "\nВычисляем класс спиннинга... ";
	if (spintest.second <= 5) spinclass = "Ultra Light";
	else if (spintest.second <= 15) spinclass = "Light";
	else if (spintest.second <= 20) spinclass = "Medium Light";
	else if (spintest.second <= 30) spinclass = "Medium";
	else if (spintest.second <= 40) spinclass = "Medium Heavy";
	else if (spintest.second <= 60) spinclass = "Heavy";
	else spinclass = "Extra Heavy";
	return spinclass;
}
void Spinning::set_spinclass(string newspinclass)
{
	spinclass = newspinclass;
}
void Spinning::set_elasticity(string newelasticity)
{
	if (newelasticity == "" or newelasticity == " ")
	{
		cout << "Поле строя не может быть пустым\n";
		return;
	}
	elasticity = newelasticity;
}

void Spinning::print()
{
	cout << "Название спиннинга: " << name << endl;
	cout << "Длина спиннинга: " << spinlength << endl;
	if (spintest.second == -1 or spintest.first == -1) cout << "Unknown spinning test\n";
	else cout << "Тест спиннинга: " << spintest.first << "г - " << spintest.second << "г" << endl;
	cout << "Класс спиннинга: " << spinclass << endl;
	cout << "Строй спиннинга: " << elasticity << endl;
	if (species.empty()) cout << "Список видов пуст" << "\n";
	else
	{
		cout << "Виды рыб: \n";
		for (int i = 0; i < species.size(); i++) cout << species[i] << "\n";
	}
	cout << "Максимальный вес: " << max_weight << "\n";
	cout << "Названиe водоёмa: " << reservoir << "\n";
	cout << "Уровень навыка: " << skill_level << "\n";
	if (shop.empty()) cout << "Список магазинов пуст\n";
	else
	{
		cout << "Список магазинов: \n";
		for (int i = 0; i < shop.size(); i++) cout << shop[i] << "\n";
	}
}
void Spinning::fill()
{
	string buff;
	int intbuff;
	cout << "Введите название снасти: ";
	getline(cin, buff);
	set_name(buff);
	cout << "\nВведите длину спиннинга (в см): ";
	getline(cin, buff);
	intbuff = cast_to_int(buff);
	set_spinlength(intbuff);
	cout << "\nВведите крайние значения теста спиннинга через пробел: ";
	string buff1, buff2;
	cin >> buff1 >> buff2;
	int intbuff1, intbuff2;
	intbuff1 = cast_to_int(buff1);
	intbuff2 = cast_to_int(buff2);
	set_spintest({ intbuff1, intbuff2 });
	set_spinclass(deduce_spinclass(spintest));
	cout << "\nКласс спиннинга: " << spinclass << endl;
	cout << "Введите строй спиннинга: ";
	cin.ignore();
	getline(cin, buff);
	set_elasticity(buff);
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
	cout << "\nВведите вид водоёма: ";
	cin.ignore();
	getline(cin, buff);
	set_reservoir(buff);
	cout << "\nВведите необходимый уровень навыка (от 0 до 3): ";
	cin >> intbuff;
	set_level(intbuff);
	cout << "\nВведите магазины (введите 0 чтобы закончить): ";
	cin.ignore();
	while (true)
	{
		getline(cin, buff);
		if (buff == "0")
			break;
		add_shop(buff);
	};
};

string Spinning::tostring()
{
	string totalstring = Gear::tostring();
	totalstring += to_string(spinlength) + "\n";
	totalstring += to_string(spintest.first) + " " + to_string(spintest.second) + "\n";
	totalstring += spinclass + "\n";
	totalstring += elasticity + "\n";
	return totalstring;
}
string Spinning::save()
{
	string totalstring = "<Spinning>\n";
	totalstring += tostring();
	totalstring += "</Spinning>\n";
	return totalstring;
}
int Spinning::load(vector<string> tokens)
{
	int k = Gear::load(tokens);
	int t = 0;
	string symbol1 = "";
	string used = "";
	string symbol2 = "";
	t = cast_to_int(tokens[k++]);
	set_spinlength(t);
	used = tokens[k++];
	int i = 0;
	while (used[i] != ' ')
	{
		symbol1 += used[i];
		i++;
	}
	i++;
	for (int j = i; j < used.size(); j++) symbol2 += used[j];
	set_spintest({ cast_to_int(symbol1), cast_to_int(symbol2) });
	set_spinclass(tokens[k++]);
	set_elasticity(tokens[k++]);
	return k;
}

void Spinning::edit()
{
	string buff;
	int intbuff;
	while (1)
	{
		cout << "Выберите, что будете редактировать: \n1. Название \n2. Длина спиннинга \n3. Тест спиннинга\n4. Класс спиннинга\n5. Строй спиннинга";
		cout << "\n6. Виды рыб.\n7. Максимальный вес\n6. Водоём.\n9. Необходимый уровень навыка.\n10. Магазины.\n";
		cout << "0. Exit\n";
		getline(cin, buff);
		intbuff = cast_to_int(buff);
		switch (intbuff)
		{
		case 1:
			edit_name();
			break;
		case 2:
			edit_spinlength();
			break;
		case 3:
			edit_spintest();
			break;
		case 4:
			edit_spinclass();
			break;
		case 5:
			edit_elasticity();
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
void Spinning::edit_spinlength()
{
	string buff;
	cout << "Введите новую длину спиннинга (в см): ";
	getline(cin, buff);
	set_spinlength(cast_to_int(buff));
}
void Spinning::edit_spintest()
{
	cout << "\nВведите новые крайние значения теста спиннинга через пробел: ";
	string buff1, buff2;
	cin >> buff1 >> buff2;
	int intbuff1, intbuff2;
	intbuff1 = cast_to_int(buff1);
	intbuff2 = cast_to_int(buff2);
	set_spintest({ intbuff1, intbuff2 });
	set_spinclass(deduce_spinclass(spintest));
}
void Spinning::edit_spinclass()
{
	cout << "\nКласс спиннинга напрямую зависит от его тестa. Измените тест, чтобы изменить класс.";
	return;
}
void Spinning::edit_elasticity()
{
	string buff;
	cin.ignore();
	cout << "Введите новый строй спиннинга: ";
	getline(cin, buff);
	set_elasticity(buff);
}