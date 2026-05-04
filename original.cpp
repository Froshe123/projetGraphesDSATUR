#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

const int NMAX = 10000;

int n = 0, m = 0;
int n2 = 0, m2 = 0;

int adj[NMAX][NMAX];
int adj2[NMAX][NMAX];

int couleur3[NMAX];
int couleur32[NMAX];

int ni[NMAX + 1];
int ni2[NMAX + 1];

void initMatrice(int mat[NMAX][NMAX])
{
    for (int i = 0; i < NMAX; i++)
    {
        for (int j = 0; j < NMAX; j++)
        {
            mat[i][j] = 0;
        }
    }
}

void lireDIMACS(const string& nomFichier)
{
    ifstream fichier(nomFichier.c_str());

    if (!fichier)
    {
        cerr << "Erreur : impossible d'ouvrir le fichier " << nomFichier << endl;
        exit(1);
    }

    initMatrice(adj);
    n = 0;
    m = 0;

    string ligne;

    while (getline(fichier, ligne))
    {
        if (ligne.empty())
            continue;

        if (ligne[0] == 'c')
            continue;

        stringstream ss(ligne);
        char type;
        ss >> type;

        if (type == 'p')
        {
            string mot;
            ss >> mot >> n >> m;

            if (n > NMAX)
            {
                cerr << "Erreur : trop de sommets pour NMAX = " << NMAX << endl;
                exit(1);
            }
        }
        else if (type == 'e')
        {
            int u, v;
            ss >> u >> v;

            u--;
            v--;

            if (u >= 0 && v >= 0 && u < n && v < n)
            {
                if (adj[u][v] == 0)
                {
                    adj[u][v] = 1;
                    adj[v][u] = 1;
                }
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

    initMatrice(adj2);
    n2 = 0;
    m2 = 0;

    string ligne;
    int maxSommet = -1;

    while (getline(fichier, ligne))
    {
        if (ligne.empty())
            continue;

        if (ligne[0] == '#')
            continue;

        stringstream ss(ligne);

        int u, v;
        if (!(ss >> u >> v))
            continue;

        if (u < 0 || v < 0 || u >= NMAX || v >= NMAX)
        {
            cerr << "Erreur : sommet SNAP hors limite NMAX" << endl;
            exit(1);
        }

        if (adj2[u][v] == 0)
        {
            adj2[u][v] = 1;
            adj2[v][u] = 1;
            m2++;
        }

        if (u > maxSommet) maxSommet = u;
        if (v > maxSommet) maxSommet = v;
    }

    n2 = maxSommet + 1;
}

void affichegraphe(int mat[NMAX][NMAX], int nbSommets, int nbAretes)
{
    cout << "Nombre de sommets : " << nbSommets << endl;
    cout << "Nombre d'aretes : " << nbAretes << endl;

    for (int i = 0; i < nbSommets; i++)
    {
        cout << "sommet " << i << " : ";
        for (int j = 0; j < nbSommets; j++)
        {
            if (mat[i][j] == 1)
                cout << j << " ";
        }
        cout << endl;
    }
}

int degre(int mat[NMAX][NMAX], int nbSommets, int x)
{
    int d = 0;
    for (int i = 0; i < nbSommets; i++)
    {
        if (mat[x][i] == 1)
            d++;
    }
    return d;
}

int saturation(int mat[NMAX][NMAX], int nbSommets, int couleurs[NMAX], int x)
{
    bool vue[NMAX + 1];

    for (int c = 0; c <= nbSommets; c++)
        vue[c] = false;

    for (int i = 0; i < nbSommets; i++)
    {
        if (mat[x][i] == 1 && couleurs[i] != 0)
            vue[couleurs[i]] = true;
    }

    int sat = 0;
    for (int c = 1; c <= nbSommets; c++)
    {
        if (vue[c])
            sat++;
    }

    return sat;
}

bool convientDSATUR(int mat[NMAX][NMAX], int nbSommets, int couleurs[NMAX], int x, int c)
{
    for (int i = 0; i < nbSommets; i++)
    {
        if (mat[x][i] == 1 && couleurs[i] == c)
            return false;
    }
    return true;
}

int choisirSommetDSATUR(int mat[NMAX][NMAX], int nbSommets, int couleurs[NMAX])
{
    int meilleur = -1;

    for (int i = 0; i < nbSommets; i++)
    {
        if (couleurs[i] == 0)
        {
            if (meilleur == -1)
            {
                meilleur = i;
            }
            else
            {
                int satI = saturation(mat, nbSommets, couleurs, i);
                int satM = saturation(mat, nbSommets, couleurs, meilleur);

                if (satI > satM)
                {
                    meilleur = i;
                }
                else if (satI == satM)
                {
                    int degI = degre(mat, nbSommets, i);
                    int degM = degre(mat, nbSommets, meilleur);

                    if (degI > degM)
                    {
                        meilleur = i;
                    }
                    else if (degI == degM && i < meilleur)
                    {
                        meilleur = i;
                    }
                }
            }
        }
    }

    return meilleur;
}

int DSATUR_avec_ni(int mat[NMAX][NMAX], int nbSommets, int couleurs[NMAX], int tabNi[NMAX + 1])
{
    for (int i = 0; i < nbSommets; i++)
        couleurs[i] = 0;

    for (int c = 0; c <= nbSommets; c++)
        tabNi[c] = 0;

    int maxCouleur = 0;

    for (int tour = 1; tour <= nbSommets; tour++)
    {
        int s = choisirSommetDSATUR(mat, nbSommets, couleurs);

        int c = 1;
        while (!convientDSATUR(mat, nbSommets, couleurs, s, c))
        {
            c++;
        }

        couleurs[s] = c;

        if (c > maxCouleur)
            maxCouleur = c;

        if (tabNi[c] == 0)
            tabNi[c] = tour;
    }

    return maxCouleur;
}

void afficheCouleursDSATUR(int couleurs[NMAX], int nbSommets)
{
    for (int i = 0; i < nbSommets; i++)
    {
        cout << "couleur DSATUR de " << i << " : " << couleurs[i] << endl;
    }
}

void afficheNi(int tabNi[NMAX + 1], int k)
{
    for (int c = 1; c <= k; c++)
    {
        cout << "n" << c << " = " << tabNi[c] << endl;
    }
}

double calculRho(int tabNi[NMAX + 1], int k, int nbSommets)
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

    cout << "Nom du fichier SNAP : ";
    cin >> nomFichierSNAP;

    lireDIMACS(nomFichierDIMACS);
    lireSNAP(nomFichierSNAP);

    cout << endl;
    cout << "===== GRAPHE DIMACS =====" << endl;
    affichegraphe(adj, n, m);

    cout << endl;
    cout << "===== DSATUR DIMACS =====" << endl;
    int k1 = DSATUR_avec_ni(adj, n, couleur3, ni);
    cout << "Nombre de couleurs utilisees par DSATUR (DIMACS) = " << k1 << endl;
    afficheNi(ni, k1);
    double rho1 = calculRho(ni, k1, n);
    cout << "rho DIMACS = " << rho1 << endl;

    cout << endl;
    cout << "===== DSATUR SNAP =====" << endl;
    int k2 = DSATUR_avec_ni(adj2, n2, couleur32, ni2);
    cout << "Nombre de couleurs utilisees par DSATUR (SNAP) = " << k2 << endl;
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
