#include <iostream>
#include <fstream>

class LogCommand {
public:
	virtual ~LogCommand() = default;
	virtual void print(const std::string& message) = 0;
};

class LogConsole : public LogCommand {
public:
	void print(const std::string& message) override
	{
		std::cout << message << std::endl;
	}
};

class LogFile : public LogCommand {
public:
	LogFile(const std::string& path) : path(path){}

	void print(const std::string& message) override
	{
		std::ofstream file(path, std::ios::app);

		if (file.is_open()) file << "Message: " << message << std::endl;
	}

private:
	std::string path;
};

void print(LogCommand& command, const std::string& message)
{
	command.print(message);
}

int main()
{
	std::string path("log.txt");

	LogConsole consoleMessage;
	LogFile fileMessage(path);

	print(consoleMessage, "console message");
	print(fileMessage, "file message");

	return EXIT_SUCCESS;
}