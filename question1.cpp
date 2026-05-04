// Question 1 : Lire un graphe depuis un fichier DIMACS ou SNAP/KONECT

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
using namespace std;

const int NMAX = 1000000;

int n = 0, m = 0;
int n2 = 0, m2 = 0;

vector<int> adj[NMAX];
vector<int> adj2[NMAX];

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

int main()
{
    string nomFichierDIMACS;
    string nomFichierSNAP;

    cout << "Nom du fichier DIMACS : ";
    cin >> nomFichierDIMACS;

    cout << "Nom du fichier SNAP/KONECT : ";
    cin >> nomFichierSNAP;

    lireDIMACS(nomFichierDIMACS);
    cout << endl;
    cout << "===== GRAPHE DIMACS =====" << endl;
    cout << "Nombre de sommets : " << n << endl;
    cout << "Nombre d'aretes   : " << m << endl;

    lireSNAP(nomFichierSNAP);
    cout << endl;
    cout << "===== GRAPHE SNAP/KONECT =====" << endl;
    cout << "Nombre de sommets : " << n2 << endl;
    cout << "Nombre d'aretes   : " << m2 << endl;

    return 0;
}
