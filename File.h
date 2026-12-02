#include "File.h"

#include <fstream>
#include <iostream>
#include <iterator>
#include <string>

namespace lab5 {

File::File() : name_("Name"), type_(false) {}

File::File(std::string name, bool type)
	: name_(name), type_(type) {}

void File::set_name(std::string name) {
	name_ = name;
}

void File::set_type(bool type) {
	type_ = type;
}

std::string File::ReadFile() const {
	std::ifstream input(
		name_, type_ ? std::ios::in | std::ios::binary : std::ios::in);
	if (!input) {
		std::cout << "Ошибка: не удалось открыть файл.";
		return "";
	}
	std::string data(
		(std::istreambuf_iterator<char>(input)),
		std::istreambuf_iterator<char>()
	);
	input.close();
	return data;
}

void File::WriteFile(const std::string& data) {
	std::ofstream output(
		name_, type_ ? std::ios::out | std::ios::binary : std::ios::out);
	if (!output) {
		std::cout << "Ошибка: не удалось открыть файл.";
		return;
	}
	output.write(data.data(), static_cast<std::streamsize>(data.size()));
	output.close();
	if (!output) {
		std::cout << "Ошибка: не удалось записать в файл.";
	}
}

void File::PrintFileData() const {
	std::string data = ReadFile();
	std::cout << "Содержимое файла " << name_ << " : " << data << "\n";
}
}  // namespace lab5
