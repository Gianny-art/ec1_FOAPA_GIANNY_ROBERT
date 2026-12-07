// devis.cpp -- EXERCICE 4 : A COMPLETER (lire devis.hpp, qui contient les specifications)
#include "devis.hpp"

#include <algorithm>
#include <limits>

#include "montants.hpp"   // montantLigne, montantRemise, montantTVA (exercice 1)

bool validerLigne(const Ligne& l, std::string& erreur)
{
    if (l.designation.empty()) {
        erreur = "designation vide";
        return false;
    }
    if (std::find(UNITES_AUTORISEES.begin(), UNITES_AUTORISEES.end(), l.unite) ==
        UNITES_AUTORISEES.end()) {
        erreur = "unite inconnue : " + l.unite;
        return false;
    }
    if (l.quantite <= 0) {
        erreur = "quantite invalide";
        return false;
    }
    if (l.personnes <= 0) {
        erreur = "nombre de personnes invalide";
        return false;
    }
    if (l.prixUnitaire <= 0) {
        erreur = "prix unitaire invalide";
        return false;
    }
    if (l.genre == Genre::Fourniture && l.personnes != 1) {
        erreur = "personnes doit valoir 1 pour une fourniture";
        return false;
    }
    if (l.genre == Genre::MainOeuvre && l.unite != "j" && l.unite != "h") {
        erreur = "unite de main-d'oeuvre : j ou h";
        return false;
    }

    erreur.clear();
    return true;
}

bool sousTotal(const Section& s, Montant& resultat, std::string& erreur)
{
    Montant total = 0;
    const Montant maximum = std::numeric_limits<Montant>::max();

    for (std::size_t i = 0; i < s.lignes.size(); ++i) {
        const Ligne& ligne = s.lignes[i];
        std::string motif;
        if (!validerLigne(ligne, motif)) {
            erreur = "ligne " + std::to_string(i + 1) + " : " + motif;
            return false;
        }

        Montant montant = 0;
        if (!montantLigne(ligne.quantite, ligne.personnes, ligne.prixUnitaire, montant, motif)) {
            erreur = "ligne " + std::to_string(i + 1) + " : " + motif;
            return false;
        }
        if (montant > maximum - total) {
            erreur = "depassement de capacite";
            return false;
        }
        total += montant;
    }

    resultat = total;
    erreur.clear();
    return true;
}

bool calculerDevis(const Devis& d, Totaux& totaux, std::vector<Montant>& sousTotaux,
                   std::string& erreur)
{
    if (d.sections.empty()) {
        erreur = "devis vide";
        return false;
    }
    if (d.remiseCentiemes < 0 || d.remiseCentiemes > TAUX_MAX_CENTIEMES) {
        erreur = "remise invalide";
        return false;
    }

    std::vector<Montant> nouveauxSousTotaux;
    Montant htBrut = 0;
    const Montant maximum = std::numeric_limits<Montant>::max();

    for (std::size_t i = 0; i < d.sections.size(); ++i) {
        Montant sousTotalSection = 0;
        std::string motif;
        if (!sousTotal(d.sections[i], sousTotalSection, motif)) {
            erreur = "section " + std::to_string(i + 1) + " : " + motif;
            return false;
        }
        if (sousTotalSection > maximum - htBrut) {
            erreur = "depassement de capacite";
            return false;
        }
        htBrut += sousTotalSection;
        nouveauxSousTotaux.push_back(sousTotalSection);
    }

    if (htBrut == 0) {
        erreur = "devis vide";
        return false;
    }
    if (htBrut > 1000000000000LL) {
        erreur = "depassement de capacite";
        return false;
    }

    Totaux nouveauxTotaux;
    nouveauxTotaux.htBrut = htBrut;
    nouveauxTotaux.remise = montantRemise(htBrut, d.remiseCentiemes);
    nouveauxTotaux.htNet = htBrut - nouveauxTotaux.remise;
    nouveauxTotaux.tva = montantTVA(nouveauxTotaux.htNet, d.exonere);
    nouveauxTotaux.ttc = nouveauxTotaux.htNet + nouveauxTotaux.tva;

    totaux = nouveauxTotaux;
    sousTotaux = nouveauxSousTotaux;
    erreur.clear();
    return true;
}

const Ligne* ligneLaPlusChere(const Section& s)
{
    if (s.lignes.empty()) return nullptr;

    const Ligne* plusChere = &s.lignes[0];
    for (std::size_t i = 1; i < s.lignes.size(); ++i) {
        if (montantBrut(s.lignes[i]) > montantBrut(*plusChere)) {
            plusChere = &s.lignes[i];
        }
    }
    return plusChere;
}

void trierParMontantDecroissant(Section& s)
{
    for (std::size_t fin = s.lignes.size(); fin > 1; --fin) {
        bool echange = false;
        for (std::size_t i = 1; i < fin; ++i) {
            if (montantBrut(s.lignes[i - 1]) < montantBrut(s.lignes[i])) {
                std::swap(s.lignes[i - 1], s.lignes[i]);
                echange = true;
            }
        }
        if (!echange) break;
    }
}
