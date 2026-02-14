#pragma once
#include <string>
class Person {
protected:
	std::string firstName;
	std::string secondName;
	std::string idNumber;
public:
	Person(std::string personFirstName, std::string personSecondName, std::string personIdNumber) :
		firstName(personFirstName), secondName(personSecondName), idNumber(personIdNumber) {}
	virtual ~Person() {}	
	
	virtual void getDisplayInfo() const = 0;
};