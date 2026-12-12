#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <vector>
#include <windows.h>
using namespace std;

struct menuItemType
{
    string menuItem;
    double menuPrice;
};

void getData(vector<menuItemType>& meniu)
{
    ifstream failas("meniu.txt");

    if (!failas.is_open())
    {
        cout << "Klaida: Nepavyko atidaryti failo!" << endl;
        return;
    }

    string eilute;
    string pavadinimas;
    double kaina;

    // praleidžiame pirma eilute
    getline(failas, eilute);

    // skaitome faila iki jo pabaigos
    while (getline(failas, eilute))
    {
        int kablelis = eilute.rfind(',');

        pavadinimas = eilute.substr(0, kablelis);
        kaina = stod(eilute.substr(kablelis + 1));

        menuItemType patiekalas;

        patiekalas.menuItem = pavadinimas;
        patiekalas.menuPrice = kaina;

        meniu.push_back(patiekalas);
    }

    failas.close();
}

int main() 
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    vector<menuItemType> meniu;

    getData(meniu);

    for (int i = 0; i < meniu.size(); i++)
    {   
        cout << i + 1 << ". ";
        cout << meniu[i].menuItem << " ";
        cout << meniu[i].menuPrice << " EUR" << endl;
    }

    return 0;
}