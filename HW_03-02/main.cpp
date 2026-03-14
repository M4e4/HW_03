#include <iostream>
#include <vector>
#include <fstream>

class Observer {
public:
	virtual void onWarning(const std::string& message) {}
	virtual void onError(const std::string& message) {}
	virtual void onFatalError(const std::string& message) {}
};

class Warning : public Observer {
public:
	void onWarning(const std::string& message) override
	{
		std::cout << "Warning: " << message << std::endl;
	}
};

class Error : public Observer {
public:
	Error(const std::string& path) : path(path) {}

	void onError(const std::string& message) override
	{
		std::ofstream file(path, std::ios::app);

		if (file.is_open()) file << "Error: " << message << std::endl;
	}

private:
	std::string path;
};

class FatalError : public Observer {
public:
	FatalError(const std::string& path) : path(path) {}

	void onFatalError(const std::string& message) override
	{
		std::cout << "Fatal error: " << message << std::endl;
		std::ofstream file(path, std::ios::app);

		if (file.is_open()) file << "Fatal error: " << message << std::endl;
	}

private:
	std::string path;
};

class Observable {
public:
	void addObserver(Observer* observer)
	{
		observers.push_back(observer);
	}

	void removeObserver(Observer* observer)
	{
		observers.erase(std::remove(observers.begin(), observers.end(), observer), observers.end());
	}

	void warning(const std::string& message) const
	{
		for (auto observer : observers)
		{
			if (observer) observer->onWarning(message);
		}
	}

	void error(const std::string& message) const
	{
		for (auto observer : observers)
		{
			if (observer) observer->onError(message);
		}
	}

	void fatalError(const std::string& message) const
	{
		for (auto observer : observers)
		{
			if (observer) observer->onFatalError(message);
		}
	}

private:
	std::vector<Observer*> observers;
};

int main()
{
	std::string path("log.txt");

	Warning warning;
	Error error(path);
	FatalError fatalError(path);

	Observable observable;
	observable.addObserver(&warning);
	observable.addObserver(&error);
	observable.addObserver(&fatalError);

	observable.warning("Warning message");
	observable.error("Error message");
	observable.fatalError("Fatal error message");

	return EXIT_SUCCESS;
}