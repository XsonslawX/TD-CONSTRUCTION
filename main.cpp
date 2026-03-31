// construction.cpp
#include <iostream>
#include <string>
#include <vector>
using namespace std;

// Pour simplifier
typedef string Forme   ;
typedef string Couleur ;

class Brique
{
private:
  Forme   forme   ;
  Couleur couleur ;

public:
  /*****************************************************
    Compléter le code à partir d'ici
  *******************************************************/
  Brique(Forme f, Couleur c) : forme(f), couleur(c) {}

  ostream& afficher(ostream& sortie) const {
      if (couleur != "") {
          sortie << "(" << forme << ", " << couleur << ")";
      } else {
          sortie << forme;
      }
      return sortie;
  }
};

ostream& operator<<(ostream& os, const Brique& b) {
    return b.afficher(os);
}

class Construction
{
  friend class Grader;
private:
  vector<vector<vector<Brique>>> contenu;

public:
  Construction(const Brique& b) {
      contenu = vector<vector<vector<Brique>>>(1, vector<vector<Brique>>(1, vector<Brique>(1, b)));
  }

  ostream& afficher(ostream& sortie) const {
      if (contenu.empty()) return sortie;
      for (size_t i = 0; i < contenu.size(); i++) {
          sortie << "Couche " << i << " :" << endl;
          for (size_t j = 0; j < contenu[i].size(); j++) {
              for (size_t k = 0; k < contenu[i][j].size(); k++) {
                  if (k > 0) sortie << " ";
                  sortie << contenu[i][j][k];
              }
              sortie << endl;
          }
      }
      return sortie;
  }

  // operator^= : ajouter au-dessus
  Construction& operator^=(const Construction& autre) {
      size_t hauteurActuelle = contenu.size();
      size_t hauteurAutre = autre.contenu.size();
      size_t profondeurActuelle = contenu.empty() ? 0 : contenu[0].size();
      size_t largeurActuelle = contenu.empty() || contenu[0].empty() ? 0 : contenu[0][0].size();
      size_t profondeurAutre = autre.contenu.empty() ? 0 : autre.contenu[0].size();
      size_t largeurAutre = autre.contenu.empty() || autre.contenu[0].empty() ? 0 : autre.contenu[0][0].size();

      if (profondeurActuelle != profondeurAutre || largeurActuelle != largeurAutre) {
          return *this;
      }

      for (size_t i = 0; i < hauteurAutre; i++) {
          contenu.push_back(autre.contenu[i]);
      }
      return *this;
  }

  // operator-= : ajouter derrière (profondeur)
  Construction& operator-=(const Construction& autre) {
      size_t hauteurActuelle = contenu.size();
      size_t hauteurAutre = autre.contenu.size();
      size_t profondeurActuelle = contenu.empty() ? 0 : contenu[0].size();
      size_t largeurActuelle = contenu.empty() || contenu[0].empty() ? 0 : contenu[0][0].size();
      size_t largeurAutre = autre.contenu.empty() || autre.contenu[0].empty() ? 0 : autre.contenu[0][0].size();

      if (hauteurActuelle != hauteurAutre || largeurActuelle != largeurAutre) {
          return *this;
      }

      size_t profondeurAutre = autre.contenu.empty() ? 0 : autre.contenu[0].size();
      for (size_t i = 0; i < hauteurActuelle; i++) {
          for (size_t k = 0; k < largeurActuelle; k++) {
              for (size_t j = 0; j < profondeurAutre; j++) {
                  if (j < profondeurActuelle) {
                      contenu[i][j][k] = autre.contenu[i][j][k];
                  } else {
                      contenu[i].push_back(vector<Brique>(largeurActuelle, autre.contenu[i][j][k]));
                  }
              }
          }
      }
      return *this;
  }

  // operator+= : ajouter à droite (largeur)
  Construction& operator+=(const Construction& autre) {
      size_t hauteurActuelle = contenu.size();
      size_t hauteurAutre = autre.contenu.size();
      size_t profondeurActuelle = contenu.empty() ? 0 : contenu[0].size();
      size_t profondeurAutre = autre.contenu.empty() ? 0 : autre.contenu[0].size();

      if (hauteurActuelle != hauteurAutre || profondeurActuelle != profondeurAutre) {
          return *this;
      }

      size_t largeurAutre = autre.contenu.empty() || autre.contenu[0].empty() ? 0 : autre.contenu[0][0].size();
      for (size_t i = 0; i < hauteurActuelle; i++) {
          for (size_t j = 0; j < profondeurActuelle; j++) {
              for (size_t k = 0; k < largeurAutre; k++) {
                  contenu[i][j].push_back(autre.contenu[i][j][k]);
              }
          }
      }
      return *this;
  }
};

ostream& operator<<(ostream& os, const Construction& c) {
    return c.afficher(os);
}

Construction operator^(Construction a, const Construction& b) {
    a ^= b;
    return a;
}

Construction operator-(Construction a, const Construction& b) {
    a -= b;
    return a;
}

Construction operator+(Construction a, const Construction& b) {
    a += b;
    return a;
}

const Construction operator*(unsigned int n, Construction const& a) {
    if (n == 0) {
        Brique vide("", "");
        return Construction(vide);
    }
    Construction result = a;
    for (unsigned int i = 1; i < n; i++) {
        result = result + a;
    }
    return result;
}

const Construction operator/(unsigned int n, Construction const& a) {
    if (n == 0) {
        Brique vide("", "");
        return Construction(vide);
    }
    Construction result = a;
    for (unsigned int i = 1; i < n; i++) {
        result = result ^ a;
    }
    return result;
}

const Construction operator%(unsigned int n, Construction const& a) {
    if (n == 0) {
        Brique vide("", "");
        return Construction(vide);
    }
    Construction result = a;
    for (unsigned int i = 1; i < n; i++) {
        result = result - a;
    }
    return result;
}

/*******************************************
 * Ne rien modifier après cette ligne.
 *******************************************/

int main()
{
  // Modèles de briques
  Brique toitD("obliqueD", "rouge");
  Brique toitG("obliqueG", "rouge");
  Brique toitM(" pleine ", "rouge");
  Brique mur  (" pleine ", "blanc");
  Brique vide("                 ", "");

  unsigned int largeur(4);
  unsigned int profondeur(3);
  unsigned int hauteur(3); // sans le toit

  // on construit les murs
  Construction maison( hauteur / ( profondeur % (largeur * mur) ) );

  // on construit le toit
  Construction toit(profondeur % ( toitG + 2*toitM + toitD ));
  toit ^= profondeur % (vide + toitG + toitD);

  // on pose le toit sur les murs
  maison ^= toit;

  // on admire notre construction
  cout << maison << endl;

  return 0;
}
