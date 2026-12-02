/**
 * @file File.h
 * @brief Класс для работы с текстовыми и бинарными файлами.
 */

#ifndef LAB5_FILE_H_
#define LAB5_FILE_H_

#include <string>

namespace lab5 {

/**
 * @brief Читает, записывает и выводит содержимое файла.
 *
 * Объект хранит путь к файлу и режим открытия. Файл открывается
 * на время операции чтения или записи.
 */
class File {
public:
	/**
	 * @brief Задаёт путь `Name` и текстовый режим.
	 */
	File();

	/**
	 * @brief Задаёт путь к файлу и режим открытия.
	 * @param name Имя файла или путь к нему.
	 * @param type true для бинарного режима, false для текстового.
	 */
	File(std::string name, bool type);

	/**
	 * @brief Создаёт объект с тем же путём и режимом открытия.
	 * @param other Объект, из которого копируются настройки.
	 */
	File(const File& other) = default;

	/**
	 * @brief Копирует путь и режим открытия.
	 * @param other Объект, из которого копируются настройки.
	 * @return Ссылка на текущий объект.
	 */
	File& operator=(const File& other) = default;

	/** @return Имя файла или путь к нему. */
	std::string name() const { return name_; }

	/** @return true для бинарного режима, false для текстового. */
	bool type() const { return type_; }

	/**
	 * @brief Задаёт путь для последующих операций.
	 * @param name Новое имя файла или путь к нему.
	 */
	void set_name(std::string name);

	/**
	 * @brief Задаёт режим для последующих операций.
	 * @param type true для бинарного режима, false для текстового.
	 */
	void set_type(bool type);

	/**
	 * @brief Считывает содержимое файла целиком в выбранном режиме.
	 * @return Содержимое файла. В бинарном режиме строка может содержать
	 * нулевые байты.
	 * @note При ошибке открытия выводит сообщение в консоль
	 * и возвращает пустую строку.
	 */
	std::string ReadFile() const;

	/**
	 * @brief Записывает данные в файл в выбранном режиме.
	 * @details Создаёт файл или перезаписывает его содержимое.
	 * @param data Данные для записи, включая возможные нулевые байты.
	 * @note При ошибке открытия или записи выводит сообщение в консоль.
	 */
	void WriteFile(const std::string& data);

	/**
	 * @brief Выводит имя и содержимое файла в стандартный поток вывода.
	 * @note При ошибке открытия ReadFile выводит сообщение в консоль.
	 */
	void PrintFileData() const;

private:
	std::string name_;
	bool type_;
};

}  // namespace lab5

#endif  // LAB5_FILE_H_
