#include <iostream>
#include <vector>
#include <fstream>

enum Type {
	WARNING,
	ERROR,
	FATAL,
	UNKNOWN
};

class LogMessage {
public:
	LogMessage(Type type, const std::string& message) : type_(type), message_(message) {}

	Type type() const
	{
		return type_;
	}
	const std::string& message() const 
	{
		return message_;
	}

private:
	Type type_;
	std::string message_;
};





class IHandler {
public:
	virtual bool canHandle(const LogMessage& logMessage) = 0;
	virtual void run(const LogMessage& logMessage) = 0;
};

class Handler {
public:
	void setHandler(IHandler* handler)
	{
		handlers.push_back(handler);
	}

	void handle(const LogMessage& logMessage)
	{
		for (auto h : handlers)
		{
			if (h->canHandle(logMessage))
			{
				h->run(logMessage);
				return;
			}
		}

		throw std::runtime_error("Unhandled message: " + logMessage.message());
	}

private:
	std::vector<IHandler*> handlers;
};





class Warning : public IHandler{
public:
	bool canHandle(const LogMessage& logMessage) override
	{
		return logMessage.type() == Type::WARNING;
	}

	void run(const LogMessage& logMessage) override
	{
		std::cout << "Warning: " << logMessage.message() << std::endl;
	}
};

class Error : public IHandler {
public:
	Error(const std::string& path) : path(path) {}

	bool canHandle(const LogMessage& logMessage) override
	{
		return logMessage.type() == Type::ERROR;
	}

	void run(const LogMessage& logMessage) override
	{
		std::ofstream file(path, std::ios::app);

		if (file.is_open()) file << "Error: " << logMessage.message() << std::endl;
	}

private:
	std::string path;
};

class FatalError : public IHandler {
public:
	bool canHandle(const LogMessage& logMessage) override
	{
		return logMessage.type() == Type::FATAL;
	}

	void run(const LogMessage& logMessage) override
	{
		throw std::runtime_error("Fatal error: " + logMessage.message());
	}
};





int main()
{
	std::string path("log.txt");

	Handler handler;
	FatalError fatalError;
	Error error(path);
	Warning warning;

	handler.setHandler(&fatalError);
	handler.setHandler(&error);
	handler.setHandler(&warning);

	LogMessage warningMessage(Type::WARNING, "Warning message");
	LogMessage errorMessage(Type::ERROR, "Error message");
	LogMessage fatalErrorMessage(Type::FATAL, "Fatal error message");
	LogMessage unknownMessage(Type::UNKNOWN, "Unknown message");

	try
	{
		handler.handle(warningMessage);
		//handler.handle(errorMessage);
		//handler.handle(fatalErrorMessage);
		//handler.handle(unknownMessage);
	}
	catch (const std::exception& e)
	{
		std::cout << e.what();
	}
	
	return EXIT_SUCCESS;
}