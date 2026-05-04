// Question 4 : Comparer les ratios rho pour differentes categories de graphes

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
int n2 = 0, m2 = 0;

vector<int> adj[NMAX];
vector<int> adj2[NMAX];

int couleur3[NMAX];
int couleur32[NMAX];

int ni[NMAX + 1];
int ni2[NMAX + 1];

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

void lireSNAP(const string& nomFichier)
{
    ifstream fichier(nomFichier.c_str());
    if (!fichier)
    {
        cerr << "Erreur : impossible d'ouvrir le fichier " << nomFichier << endl;
        exit(1);
    }

    n2 = 0; m2 = 0;
    map<int,int> remap;
    vector<pair<int,int> > aretes;
    int nextId = 0;

    string ligne;
    while (getline(fichier, ligne))
    {
        if (ligne.empty() || ligne[0] == '#' || ligne[0] == '%') continue;
        stringstream ss(ligne);
        int u, v;
        if (!(ss >> u >> v) || u == v) continue;
        if (!remap.count(u)) remap[u] = nextId++;
        if (!remap.count(v)) remap[v] = nextId++;
        aretes.push_back(make_pair(remap[u], remap[v]));
    }

    n2 = nextId;

    for (int i = 0; i < (int)aretes.size(); i++)
    {
        adj2[aretes[i].first].push_back(aretes[i].second);
        adj2[aretes[i].second].push_back(aretes[i].first);
    }
    for (int i = 0; i < n2; i++)
    {
        sort(adj2[i].begin(), adj2[i].end());
        adj2[i].erase(unique(adj2[i].begin(), adj2[i].end()), adj2[i].end());
        m2 += (int)adj2[i].size();
    }
    m2 /= 2;
}

int degre(vector<int> adj[], int x)
{
    return (int)adj[x].size();
}

int saturation(vector<int> adj[], int couleurs[], int x)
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

bool convientDSATUR(vector<int> adj[], int couleurs[], int x, int c)
{
    for (int j = 0; j < (int)adj[x].size(); j++)
        if (couleurs[adj[x][j]] == c)
            return false;
    return true;
}

int choisirSommetDSATUR(vector<int> adj[], int nbSommets, int couleurs[])
{
    int meilleur = -1;

    for (int i = 0; i < nbSommets; i++)
    {
        if (couleurs[i] != 0) continue;
        if (meilleur == -1) { meilleur = i; continue; }

        int satI = saturation(adj, couleurs, i);
        int satM = saturation(adj, couleurs, meilleur);

        if (satI > satM) { meilleur = i; continue; }
        if (satI == satM)
        {
            if (degre(adj, i) > degre(adj, meilleur)) { meilleur = i; continue; }
            if (degre(adj, i) == degre(adj, meilleur) && i < meilleur) meilleur = i;
        }
    }

    return meilleur;
}

int DSATUR_avec_ni(vector<int> adj[], int nbSommets, int couleurs[], int tabNi[])
{
    for (int i = 0; i < nbSommets; i++) couleurs[i] = 0;
    for (int c = 0; c <= nbSommets; c++) tabNi[c] = 0;

    int maxCouleur = 0;

    for (int tour = 1; tour <= nbSommets; tour++)
    {
        int s = choisirSommetDSATUR(adj, nbSommets, couleurs);

        int c = 1;
        while (!convientDSATUR(adj, couleurs, s, c)) c++;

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

double calculRho(int tabNi[], int k, int nbSommets)
{
    if (nbSommets == 0) return 0.0;
    return (double)tabNi[k] / (double)nbSommets;
}

int main()
{
    string nomFichierDIMACS;
    string nomFichierSNAP;

    cout << "Nom du fichier DIMACS : ";
    cin >> nomFichierDIMACS;

    cout << "Nom du fichier SNAP/KONECT : ";
    cin >> nomFichierSNAP;

    lireDIMACS(nomFichierDIMACS);
    lireSNAP(nomFichierSNAP);

    cout << endl;
    cout << "===== DSATUR DIMACS =====" << endl;
    int k1 = DSATUR_avec_ni(adj, n, couleur3, ni);
    cout << "Nombre de couleurs k = " << k1 << endl;
    afficheNi(ni, k1);
    double rho1 = calculRho(ni, k1, n);
    cout << "rho DIMACS = " << rho1 << endl;

    cout << endl;
    cout << "===== DSATUR SNAP/KONECT =====" << endl;
    int k2 = DSATUR_avec_ni(adj2, n2, couleur32, ni2);
    cout << "Nombre de couleurs k = " << k2 << endl;
    afficheNi(ni2, k2);
    double rho2 = calculRho(ni2, k2, n2);
    cout << "rho SNAP = " << rho2 << endl;

    cout << endl;
    cout << "===== COMPARAISON =====" << endl;
    cout << "rho DIMACS = " << rho1 << endl;
    cout << "rho SNAP   = " << rho2 << endl;

    if (rho1 > rho2)
        cout << "Le ratio DIMACS est plus grand." << endl;
    else if (rho2 > rho1)
        cout << "Le ratio SNAP est plus grand." << endl;
    else
        cout << "Les deux ratios sont egaux." << endl;

    return 0;
}
