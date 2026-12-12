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

struct orderItemType
{
    string orderItem;
    double orderPrice;
    int orderQuantity;
};

void getData(vector<menuItemType>& menuList)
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

    getline(failas, eilute);

    while (getline(failas, eilute))
    {
        int kablelis = eilute.rfind(',');

        pavadinimas = eilute.substr(0, kablelis);
        kaina = stod(eilute.substr(kablelis + 1));

        menuItemType patiekalas;

        patiekalas.menuItem = pavadinimas;
        patiekalas.menuPrice = kaina;

        menuList.push_back(patiekalas);
    }

    failas.close();
}

void showMenu(vector<menuItemType>& menuList)
{
    cout << string(50, '-') << endl;
    cout << setw(25) << "Meniu" << endl;
    cout << string(50, '-') << endl;

    for (int i = 0; i < menuList.size(); i++)
    {
        cout << i + 1 << ". " 
        << menuList[i].menuItem << " - " 
        << menuList[i].menuPrice << " EUR" << endl;
    }

    cout << string(50, '-') << endl;
    cout << "Galite pasirinkiti patiekalo numeri nuo 1 iki " << menuList.size() << endl;
    cout << "Iveskite 0, jei norite iseiti is meniu." << endl;
}

void takeOrder(vector<menuItemType>& menuList, vector<orderItemType> &orderList)
{
    int pasirinkimas;
    int kiekis;

    while (true)
    {
        cout << "Pasirinkite patiekala: ";
        cin >> pasirinkimas;

        if (pasirinkimas == 0)
        {
            break;
        }

        if (pasirinkimas < 1 || pasirinkimas > menuList.size())
        {
            cout << "Neteisingas pasirinkimas!" << endl;
            continue;
        }

        cout << "Iveskite kieki: ";
        cin >> kiekis;

        if (kiekis <= 0)
        {
            cout << "Kiekis turi buti didesnis uz 0!" << endl;
            continue;
        }

        orderItemType uzsakymas;

        uzsakymas.orderItem = menuList[pasirinkimas - 1].menuItem;
        uzsakymas.orderPrice = menuList[pasirinkimas - 1].menuPrice;
        uzsakymas.orderQuantity = kiekis;

        orderList.push_back(uzsakymas);

        cout << "Patiekalas pridėtas į užsakyma!" << endl;
    }
}

void printCheck(vector<orderItemType>& orderList) 
{
    ofstream cekis("receipt.txt");
    cekis << fixed << setprecision(2);

    if (!cekis.is_open())
    {
        cout << "Klaida: Nepavyko sukurti cekio failo!" << endl;
        return;
    }

    double tarpineSuma = 0;
    
    cout << endl;
    cout << string(50,'-') << endl;
    cout << setw(30) << "KLIENTO CEKIS" << endl;
    cout << string(50,'-') << endl;

    cekis << endl;
    cekis << string(50,'-') << endl;
    cekis << setw(30) << "KLIENTO CEKIS" << endl;
    cekis << string(50,'-') << endl;

    for (int i = 0; i < orderList.size(); i++)
    {
        double suma = orderList[i].orderPrice * orderList[i].orderQuantity;

        cout << orderList[i].orderItem << endl;

        cekis << orderList[i].orderItem << endl;

        cout << " " << orderList[i].orderQuantity << " x " << orderList[i].orderPrice << " EUR = " << suma << " EUR" << endl;
        tarpineSuma += suma;

        cekis << " " << orderList[i].orderQuantity << " x " << orderList[i].orderPrice << " EUR = " << suma << " EUR" << endl;
    }

    double PVM = tarpineSuma * 0.21;
    double galutineSuma = tarpineSuma + PVM;

    cout << string(50,'-') << endl;
    cout << "Tarpinė suma: " << tarpineSuma << " EUR" << endl;
    cout << "PVM: " << PVM << " EUR" << endl;
    cout << "Galutinė suma: " << galutineSuma << " EUR" << endl;
    cout << string(50,'-') << endl;

    cekis << string(50,'-') << endl;
    cekis << "Tarpinė suma: " << tarpineSuma << " EUR" << endl;
    cekis << "PVM: " << PVM << " EUR" << endl;
    cekis << "Galutinė suma: " << galutineSuma << " EUR" << endl;
    cekis << string(50,'-') << endl;

    cekis.close();

    cout << "\nCekis issaugotas receipt.txt faile!\n" << endl;
}

int main() 
{

    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    cout << fixed << setprecision(2);

    vector<menuItemType> menuList;
    vector<orderItemType> orderList;

    getData(menuList);

    showMenu(menuList);

    takeOrder (menuList, orderList);

    printCheck(orderList);

    return 0;
}