#include "Admin.h"
#include <iostream>
using namespace std;

Admin::Admin() {
}

void Admin::setData(int aid, const char aname[], const char apassword[])
{
    setBasicData(aid, aname, "N/A", apassword);
}

void Admin::display() {
    cout << id << " , " << name << endl;
}