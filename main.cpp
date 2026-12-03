#include <sys/stat.h>

#include <algorithm>
#include <cstddef>
#include <cstring>
#include <iostream>
#include <limits>
#include <random>
#include <sstream>
#include <string>
#include <vector>

#include "File.h"
#include "Input.h"

namespace {

class Lab5 {
public:
	static void Task1();
	static void Task2();
	static void Task3();
	static void Task4();
	static void Task5();
	static void Task6();

private:
	struct BaggageItem {
		char name[32];
		double mass;
	};

	struct Passenger {
		int item_count;
		BaggageItem items[3];
	};

	static void FillBinaryFile(lab5::File& file, int count);
	static void FillBaggageFile(lab5::File& file);
	static void FillTextFile(lab5::File& file, int count, int numbers_per_line);
	static int RandomNumber();
	static int ReadDivisor(const std::string& prompt);
	static std::string ReadCharacter();
};

int Lab5::RandomNumber() {
	static std::mt19937 generator(std::random_device{}());
	std::uniform_int_distribution<int> distribution(-100, 100);
	return distribution(generator);
}

void Lab5::FillBinaryFile(lab5::File& file, int count) {
	std::string data = "";
	for (int i = 0; i < count; ++i) {
		const int value = RandomNumber();
		data.append(reinterpret_cast<const char*>(&value), sizeof(value));
	}
	file.WriteFile(data);
}

void Lab5::FillBaggageFile(lab5::File& file) {
	const Passenger passengers[] = {
		{2, {{"Чемодан", 12.0}, {"Сумка", 0.5}}},
		{1, {{"Чемодан", 9.0}}},
		{1, {{"Коробка", 4.5}}},
		{3, {{"Сумка", 2.0}, {"Коробка", 3.5}, {"Чемодан", 10.0}}}
	};
	const char* bytes = reinterpret_cast<const char*>(passengers);
	file.WriteFile(std::string(bytes, sizeof(passengers)));
}

void Lab5::FillTextFile(lab5::File& file, int count, int numbers_per_line) {
	std::ostringstream data;
	for (int i = 0; i < count; ++i) {
		data << RandomNumber();
		if ((i + 1) % numbers_per_line == 0 || i + 1 == count) {
			data << '\n';
		} else {
			data << ' ';
		}
	}
	file.WriteFile(data.str());
}

int Lab5::ReadDivisor(const std::string& message) {
	while (true) {
		const int divisor = input::ReadInt(message);
		if (divisor != 0) {
			return divisor;
		}
		std::cout << "Делитель должен быть отличен от нуля.\n";
	}
}

std::string Lab5::ReadCharacter() {
	while (true) {
		const std::string symbol = input::ReadLine("Начальный символ: ");
		if (!symbol.empty()) {
			const unsigned char first = symbol.front();
			std::size_t length = 0;
			if (first < 0x80) {
				length = 1;
			} else if (first >= 0xC2 && first <= 0xDF) {
				length = 2;
			} else if (first >= 0xE0 && first <= 0xEF) {
				length = 3;
			} else if (first >= 0xF0 && first <= 0xF4) {
				length = 4;
			}

			const bool valid_tail = std::all_of(
				symbol.begin() + 1, symbol.end(), [](unsigned char byte) {
					return byte >= 0x80 && byte <= 0xBF;
				});
			if (symbol.size() == length && valid_tail) {
				return symbol;
			}
		}
		std::cout << "Введите ровно один символ.\n";
	}
}

void Lab5::Task1() {
	input::PrintTitle("Задание 1. Отбор чисел по делимости");
	lab5::File source("task1_input.bin", true);
	lab5::File output("task1_output.bin", true);
	const int count = input::ReadIntInRange(
		"Количество чисел: ", 0, std::numeric_limits<int>::max());
	const int m = ReadDivisor("Делитель m: ");
	const int n = ReadDivisor("Делитель n: ");
	FillBinaryFile(source, count);

	const std::string data = source.ReadFile();
	std::string result = "";
	for (std::size_t offset = 0; offset + sizeof(int) <= data.size();
		offset += sizeof(int)) {
		int value = 0;
		std::memcpy(&value, data.data() + offset, sizeof(value));
		if (value % m == 0 && value % n != 0) {
			result.append(data, offset, sizeof(value));
		}
	}
	output.WriteFile(result);
	std::cout << "Записано чисел: " << result.size() / sizeof(int)
		<< ". Файл: " << output.name() << '\n';
}

void Lab5::Task2() {
	input::PrintTitle("Задание 2. Минимумы строк матрицы");
	lab5::File source("task2_input.bin", true);
	const int size = input::ReadIntInRange(
		"Размер матрицы n: ", 1, std::numeric_limits<int>::max());
	const int count = input::ReadIntInRange(
		"Количество чисел в файле: ", 0, std::numeric_limits<int>::max());
	FillBinaryFile(source, count);

	const std::string data = source.ReadFile();
	std::vector<std::vector<int>> matrix(size, std::vector<int>(size, 0));
	std::size_t offset = 0;
	for (auto& row : matrix) {
		const std::size_t bytes =
			std::min(row.size() * sizeof(int), data.size() - offset);
		std::memcpy(row.data(), data.data() + offset, bytes);
		offset += bytes;

		const int minimum = *std::min_element(row.begin(), row.end());
		std::fill(row.begin(), row.end(), minimum);
	}

	std::cout << "Результирующая матрица:\n";
	for (const auto& row : matrix) {
		for (int value : row) {
			std::cout << value << ' ';
		}
		std::cout << '\n';
	}
}

void Lab5::Task3() {
	input::PrintTitle("Задание 3. Поиск пассажира по багажу");
	lab5::File source("task3_input.bin", true);
	const double m = input::ReadDouble("Предельная масса m (кг): ");
	FillBaggageFile(source);

	const std::string data = source.ReadFile();
	for (std::size_t offset = 0; offset + sizeof(Passenger) <= data.size();
		offset += sizeof(Passenger)) {
		Passenger passenger;
		std::memcpy(&passenger, data.data() + offset, sizeof(passenger));
		if (passenger.item_count == 1 && passenger.items[0].mass < m) {
			const BaggageItem& item = passenger.items[0];
			std::cout << "Такой пассажир есть. Багаж: " << item.name
				<< ", " << item.mass << " кг.\n";
			return;
		}
	}
	std::cout << "Такого пассажира нет.\n";
}

void Lab5::Task4() {
	input::PrintTitle("Задание 4. Разность максимума и минимума");
	lab5::File source("task4_input.txt", false);
	const int count = input::ReadIntInRange(
		"Количество чисел: ", 1, std::numeric_limits<int>::max());
	FillTextFile(source, count, 1);

	std::istringstream data(source.ReadFile());
	int value = 0;
	if (!(data >> value)) {
		std::cerr << "В файле нет чисел.\n";
		return;
	}
	int minimum = 0;
	minimum = value;
	int maximum = 0;
	maximum = value;
	while (data >> value) {
		minimum = std::min(minimum, value);
		maximum = std::max(maximum, value);
	}
	std::cout << "Разность максимума и минимума: " << maximum - minimum << '\n';
}

void Lab5::Task5() {
	input::PrintTitle("Задание 5. Минимум в текстовом файле");
	lab5::File source("task5_input.txt", false);
	const int count = input::ReadIntInRange(
		"Количество чисел: ", 1, std::numeric_limits<int>::max());
	FillTextFile(source, count, 5);

	std::istringstream data(source.ReadFile());
	int minimum = 0;
	if (!(data >> minimum)) {
		std::cerr << "В файле нет чисел.\n";
		return;
	}
	int value = 0;
	while (data >> value) {
		minimum = std::min(minimum, value);
	}
	std::cout << "Минимальное число: " << minimum << '\n';
}

void Lab5::Task6() {
	input::PrintTitle("Задание 6. Отбор строк по первому символу");
	const std::string name =
		input::ReadLine("Путь к исходному текстовому файлу: ");
	const std::string symbol = ReadCharacter();
	lab5::File source(name, true);
	lab5::File output("task6_output.txt", true);

	std::istringstream data(source.ReadFile());
	struct stat source_info{};
	struct stat output_info{};
	if (::stat(name.c_str(), &source_info) == 0 &&
		::stat(output.name().c_str(), &output_info) == 0 &&
		source_info.st_dev == output_info.st_dev &&
		source_info.st_ino == output_info.st_ino) {
		std::cerr << "Исходный и выходной файлы должны различаться.\n";
		return;
	}

	std::string line = "";
	std::string result = "";
	std::size_t matched = 0;
	while (std::getline(data, line)) {
		if (line.compare(0, symbol.size(), symbol) == 0) {
			result += line;
			if (!data.eof()) {
				result += '\n';
			}
			++matched;
		}
	}
	output.WriteFile(result);
	std::cout << "Записано строк: " << matched
		<< ". Файл: " << output.name() << '\n';
}

void PrintMenu() {
	std::cout << "\nВыберите задание\n";
	std::cout << "1: Задание 1. Отбор чисел по делимости\n";
	std::cout << "2: Задание 2. Минимумы строк матрицы\n";
	std::cout << "3: Задание 3. Поиск пассажира по багажу\n";
	std::cout << "4: Задание 4. Разность максимума и минимума\n";
	std::cout << "5: Задание 5. Минимум в текстовом файле\n";
	std::cout << "6: Задание 6. Отбор строк по первому символу\n";
	std::cout << "0: Выход\n";
}

}  // namespace

int main() {
	while (true) {
		PrintMenu();
		const int choice = input::ReadIntInRange("Ваш выбор: ", 0, 6);
		switch (choice) {
			case 1:
				Lab5::Task1();
				break;
			case 2:
				Lab5::Task2();
				break;
			case 3:
				Lab5::Task3();
				break;
			case 4:
				Lab5::Task4();
				break;
			case 5:
				Lab5::Task5();
				break;
			case 6:
				Lab5::Task6();
				break;
			default: {
				return 0;
			}
		}
	}
}
