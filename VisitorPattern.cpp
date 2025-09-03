#include <iostream>
#include <vector>
#include <sstream>

// Abstract base class of Visitor pattern //
class Manager;
class Driver;

class Visitor
{
public:
	//визитер используется для выполнения операций над объектами (печать, подсчёт, сериализация и т.п.),
	//а не для возврата значений. Поэтому сигнатуры visit и accept обычно void.
	virtual void visit(const Manager& manager) = 0;
	virtual void visit(const Driver& driver) = 0;

	virtual ~Visitor() = default;
};
//////////////////////////////////////////

// Your implementations of main logic classes //
class Human
{
private:
	std::string m_name;
public:
	void setName(const std::string& name) { m_name = name; }
	std::string getName() const noexcept { return m_name; }

	virtual void accept(Visitor& visitor) const = 0; //!!
};

class Worker : public Human
{
private:
	std::string m_companyName{ "Abstraction Company" };
	double m_salary{180'000};
public:
	void setCompanyName(const std::string& companyName) { m_companyName = companyName; }
	std::string getCompanyName() const noexcept { return m_companyName; }

	void setSalary(const double salary) { m_salary = salary; }
	double getSalary() const noexcept { return m_salary; }
};

class Manager : public Worker
{
private:
	std::string m_teamName{ "Developers Team" };
public:
	void setTeamName(const std::string& teamName) { m_teamName = teamName; }
	std::string getTeamName() const noexcept { return m_teamName; }
	void printTeamName() const noexcept { std::cout << m_teamName << std::endl; }


	void anotherSpecificLogic() const { std::cout << "Specifig logic of Manager \n"; }

	void accept(Visitor& visitor) const { visitor.visit(*this); } //!!
};

class Driver : public Worker
{
private:
	std::string m_routeName{ "Moscow-St.Petersburg" };
public:
	void setRouteName(const std::string& routeName) { m_routeName = routeName; }
	std::string getRouteName() const noexcept { return m_routeName; }
	void printRouteName() const noexcept { std::cout << m_routeName << std::endl; }

	void anotherSpecificLogic() const { std::cout << "Specifig logic of Driver \n"; }

	void accept(Visitor& visitor) const { visitor.visit(*this); } //!!
};
//////////////////////////////////////////

// Implementation of calling methods of your main classes //
class NameVisitor : public Visitor
{
public:
	void visit(const Manager& manager) { manager.printTeamName(); }
	void visit(const Driver& driver) { driver.printRouteName(); }
};

class AnotherSpecificLogicVisitor : public Visitor
{
public:
	void visit(const Manager& manager) { manager.anotherSpecificLogic(); }
	void visit(const Driver& driver) { driver.anotherSpecificLogic(); }
};
//////////////////////////////////////////

void linkToVisitor(Human* const base, Visitor& visitor)
{
	base->accept(visitor);
}

void linkToVisitor(const std::vector<Human*> & baseList, Visitor& visitor)
{
	for (Human* const elBase : baseList)
	{
		elBase->accept(visitor);
	}
}

int main()
{
	std::vector<Human*> baseList = { new Driver, new Manager };

	// Суть: двойная диспетчеризация — выбор метода делается и по типу визитера, и по типу посещаемого объекта //
	NameVisitor nameVisitor;
	AnotherSpecificLogicVisitor aslVisitor;
	///////////////////////////////////////

	linkToVisitor(baseList, nameVisitor);

	return 0;
}