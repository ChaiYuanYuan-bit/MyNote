#ifndef Employee_H
#define Employee_H
#include <string>
#include <iostream>
class Employeee
{
public:
    int static count;
    int id;
    std::string name;
    Employeee() { id = count; };
    Employeee(std::string &_name)
    {
        count++;
        id = count;
        name = _name;
        std::cout << "id: " << id
                  << " name: " << name << std::endl;
    }
    ~Employeee(){};
};
#endif