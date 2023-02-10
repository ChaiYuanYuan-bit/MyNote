#pragma once
#ifndef Numbered_H
#define Numbered_H
#include <iostream>
class numbered
{
public:
    numbered() { id = rand() % 100000; };
    int id;

private:
    numbered(const numbered &s)
    {
        id = rand() % 100000;
    }
    numbered &operator=(const numbered &) { return *this; }
};

#endif