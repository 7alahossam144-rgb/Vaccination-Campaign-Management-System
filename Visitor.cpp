#include "Visitor.h"
#include <iostream>

void print_vis_data(visitor &v)
    {
        cout << "Id: " << v.id << " | Name: " << v.name << " | Age: " << v.age << " | Status: " << v.status << endl;
    }