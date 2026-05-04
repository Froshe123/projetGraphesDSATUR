// Question 3 : Calculer le ratio rho = nk / n

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <algorithm>
using namespace std;

const int NMAX = 1000000;

int n = 0, m = 0;
vector<int> adj[NMAX];
int couleurs[NMAX];
int ni[NMAX + 1];

void lireDIMACS(const string& nomFichier)
{
    ifstream fichier(nomFichier.c_str());
    if (!fichier)
    {
        cerr << "Erreur : impossible d'ouvrir le fichier " << nomFichier << endl;
        exit(1);
    }

    n = 0; m = 0;
    string ligne;

    while (getline(fichier, ligne))
    {
        if (ligne.empty() || ligne[0] == 'c') continue;

        stringstream ss(ligne);
        char type;
        ss >> type;

        if (type == 'p')
        {
            string mot;
            ss >> mot >> n >> m;
        }
        else if (type == 'e')
        {
            int u, v;
            ss >> u >> v;
            u--; v--;
            if (u >= 0 && v >= 0 && u < n && v < n)
            {
                adj[u].push_back(v);
                adj[v].push_back(u);
            }
        }
    }
}

int degre(int x)
{
    return (int)adj[x].size();
}

int saturation(int x)
{
    set<int> vues;
    for (int j = 0; j < (int)adj[x].size(); j++)
    {
        int v = adj[x][j];
        if (couleurs[v] != 0)
            vues.insert(couleurs[v]);
    }
    return (int)vues.size();
}

bool convientDSATUR(int x, int c)
{
    for (int j = 0; j < (int)adj[x].size(); j++)
        if (couleurs[adj[x][j]] == c)
            return false;
    return true;
}

int choisirSommetDSATUR()
{
    int meilleur = -1;

    for (int i = 0; i < n; i++)
    {
        if (couleurs[i] != 0) continue;
        if (meilleur == -1) { meilleur = i; continue; }

        int satI = saturation(i);
        int satM = saturation(meilleur);

        if (satI > satM) { meilleur = i; continue; }
        if (satI == satM)
        {
            if (degre(i) > degre(meilleur)) { meilleur = i; continue; }
            if (degre(i) == degre(meilleur) && i < meilleur) meilleur = i;
        }
    }

    return meilleur;
}

int DSATUR_avec_ni(int tabNi[])
{
    for (int i = 0; i < n; i++) couleurs[i] = 0;
    for (int c = 0; c <= n; c++) tabNi[c] = 0;

    int maxCouleur = 0;

    for (int tour = 1; tour <= n; tour++)
    {
        int s = choisirSommetDSATUR();

        int c = 1;
        while (!convientDSATUR(s, c)) c++;

        couleurs[s] = c;

        if (c > maxCouleur)
        {
            maxCouleur = c;
            tabNi[c] = tour;
        }
    }

    return maxCouleur;
}

void afficheNi(int tabNi[], int k)
{
    for (int c = 1; c <= k; c++)
        cout << "n" << c << " = " << tabNi[c] << endl;
}

// Calcule le ratio rho = nk / n
double calculRho(int tabNi[], int k, int nbSommets)
{
    if (nbSommets == 0) return 0.0;
    return (double)tabNi[k] / (double)nbSommets;
}

int main()
{
    string nomFichier;
    cout << "Nom du fichier DIMACS : ";
    cin >> nomFichier;

    lireDIMACS(nomFichier);

    cout << endl;
    cout << "===== DSATUR - rho =====" << endl;
    int k = DSATUR_avec_ni(ni);
    cout << "Nombre de couleurs k = " << k << endl;
    afficheNi(ni, k);

    double rho = calculRho(ni, k, n);
    cout << "rho = " << rho << endl;

    return 0;
}
