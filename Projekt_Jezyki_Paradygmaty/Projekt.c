#include <iostream>
#include <string>
#include <cmath>
#include <cctype>
using namespace std;

int policz_litery(string tekst);
int policz_slowa(string tekst);
int policz_zdania(string tekst);

int main()
{
    string tekst;
    cout << "Tekst: ";
    getline(cin, tekst);

    int litery = policz_litery(tekst);
    int slowa = policz_slowa(tekst);
    int zdania = policz_zdania(tekst);

    // Tablica jednowymiarowa: [0] = samogloski, [1] = spolgloski
    int samogloski_spolgloski[2] = {0, 0};

    // Druga tablica jednowymiarowa: liczba duzych i malych liter
    int duze_male[2] = {0, 0};

    // Trzecia tablica jednowymiarowa: liczba cyfr i spacji
    int cyfry_spacje[2] = {0, 0};

    for (int i = 0; i < (int)tekst.length(); i++)
    {
        char c = tolower(tekst[i]);

        if (isalpha(c))
        {
            switch (c)
            {
                case 'a':
                case 'e':
                case 'i':
                case 'o':
                case 'u':
                    samogloski_spolgloski[0]++;
                    break;
                default:
                    samogloski_spolgloski[1]++;
                    break;
            }
        }

        if (isupper(tekst[i]))
            duze_male[0]++;
        else if (islower(tekst[i]))
            duze_male[1]++;

        if (isdigit(tekst[i]))
            cyfry_spacje[0]++;
        else if (isblank(tekst[i]))
            cyfry_spacje[1]++;
    }

    // Czwarta tablica jednowymiarowa: licznik dla kazdej samogloski osobno
    int liczniki_samoglosek[5] = {0, 0, 0, 0, 0};

    for (int i = 0; i < (int)tekst.length(); i++)
    {
        char c = tolower(tekst[i]);
        switch (c)
        {
            case 'a': liczniki_samoglosek[0]++; break;
            case 'e': liczniki_samoglosek[1]++; break;
            case 'i': liczniki_samoglosek[2]++; break;
            case 'o': liczniki_samoglosek[3]++; break;
            case 'u': liczniki_samoglosek[4]++; break;
            default: break;
        }
    }

    // Tablica dwuwymiarowa: prosta siatka 2x2
    int statystyki[2][2] = {0};
    statystyki[0][0] = litery;
    statystyki[0][1] = slowa;
    statystyki[1][0] = zdania;
    statystyki[1][1] = samogloski_spolgloski[0];

    // Druga tablica 2D: 3x2
    int statystyki2[3][2] = {0};
    statystyki2[0][0] = duze_male[0];
    statystyki2[0][1] = duze_male[1];
    statystyki2[1][0] = cyfry_spacje[0];
    statystyki2[1][1] = cyfry_spacje[1];
    statystyki2[2][0] = samogloski_spolgloski[0];
    statystyki2[2][1] = samogloski_spolgloski[1];

    float L = (float)litery / (float)slowa * 100;
    float S = (float)zdania / (float)slowa * 100;
    int indeks = round(0.0588 * L - 0.296 * S - 15.8);

    cout << "Samogloski: " << samogloski_spolgloski[0]
         << " | Spolgloski: " << samogloski_spolgloski[1] << "\n";

    cout << "Duze litery: " << duze_male[0]
         << " | Male litery: " << duze_male[1] << "\n";

    cout << "Cyfry: " << cyfry_spacje[0]
         << " | Spacje: " << cyfry_spacje[1] << "\n";

    cout << "Litera 'a': " << liczniki_samoglosek[0] << "\n";
    cout << "Litera 'e': " << liczniki_samoglosek[1] << "\n";
    cout << "Litera 'i': " << liczniki_samoglosek[2] << "\n";
    cout << "Litera 'o': " << liczniki_samoglosek[3] << "\n";
    cout << "Litera 'u': " << liczniki_samoglosek[4] << "\n";

    cout << "Tablica 2D nr 1 - litery: " << statystyki[0][0]
         << ", slowa: " << statystyki[0][1]
         << ", zdania: " << statystyki[1][0]
         << ", samogloski: " << statystyki[1][1] << "\n";

    cout << "Tablica 2D nr 2:\n";
    for (int wiersz = 0; wiersz < 3; wiersz++)
    {
        for (int kolumna = 0; kolumna < 2; kolumna++)
            cout << statystyki2[wiersz][kolumna] << " ";
        cout << "\n";
    }

    if (indeks < 1)
        cout << "Before Grade 1";
    else if (indeks > 16)
        cout << "Grade 16+";
    else
        cout << "Grade " << indeks << "\n";
}

int policz_litery(string tekst)
{
    int litery = 0;
    for (int i = 0; i < (int)tekst.length(); i++)
        if (isalpha(tekst[i]))
            litery++;
    return litery;
}

int policz_slowa(string tekst)
{
    int slowa = 1;
    for (int k = 0; k < (int)tekst.length(); k++)
        if (isblank(tekst[k]))
            slowa++;
    return slowa;
}

int policz_zdania(string tekst)
{
    int zdania = 0;
    for (int s = 0; s < (int)tekst.length(); s++)
        if (tekst[s] == '.' || tekst[s] == '?' || tekst[s] == '!')
            zdania++;
    return zdania;
}
