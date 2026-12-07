// affichage.cpp -- EXERCICE 5 : A COMPLETER (lire affichage.hpp, qui contient les specifications)
#include "affichage.hpp"

#include <limits>

#include "devis.hpp"   // validerLigne (exercice 4) sera utile a lireDevis

bool lireEntier(const std::string& texte, std::int64_t& v)
{
    if (texte.empty()) return false;

    const bool negatif = texte[0] == '-';
    const std::size_t debut = negatif ? 1 : 0;
    if (debut == texte.size()) return false;

    const std::uint64_t maximum =
        static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max());
    const std::uint64_t limite = negatif ? maximum + 1 : maximum;
    std::uint64_t valeur = 0;

    for (std::size_t i = debut; i < texte.size(); ++i) {
        if (texte[i] < '0' || texte[i] > '9') return false;
        const std::uint64_t chiffre = static_cast<std::uint64_t>(texte[i] - '0');
        if (valeur > (limite - chiffre) / 10) return false;
        valeur = valeur * 10 + chiffre;
    }

    if (negatif && valeur == maximum + 1) {
        v = std::numeric_limits<std::int64_t>::min();
    } else if (negatif) {
        v = -static_cast<std::int64_t>(valeur);
    } else {
        v = static_cast<std::int64_t>(valeur);
    }
    return true;
}

std::string formaterMontant(Montant m)
{
    std::string texte = std::to_string(m);
    const std::size_t debut = texte[0] == '-' ? 1 : 0;

    for (std::size_t position = texte.size() - debut; position > 3; position -= 3) {
        texte.insert(debut + position - 3, " ");
    }
    return texte;
}

std::string aDroite(const std::string& s, std::size_t largeur)
{
    if (s.size() >= largeur) return s;
    return std::string(largeur - s.size(), ' ') + s;
}

std::string aGauche(const std::string& s, std::size_t largeur)
{
    if (s.size() >= largeur) return s;
    return s + std::string(largeur - s.size(), ' ');
}

std::string afficherTotaux(const Totaux& t, bool exonere)
{
    const std::string libelleTVA = exonere ? "TVA (exonere)" : "TVA 19,25 %";
    const std::string remise = t.remise <= 0
        ? formaterMontant(t.remise)
        : "-" + formaterMontant(t.remise);
    std::string resultat;

    resultat += aGauche("Total HT brut", 22) + aDroite(formaterMontant(t.htBrut), 12) + "\n";
    resultat += aGauche("Remise", 22) + aDroite(remise, 12) + "\n";
    resultat += aGauche("Net HT", 22) + aDroite(formaterMontant(t.htNet), 12) + "\n";
    resultat += aGauche(libelleTVA, 22) + aDroite(formaterMontant(t.tva), 12) + "\n";
    resultat += aGauche("Total TTC", 22) + aDroite(formaterMontant(t.ttc), 12) + "\n";
    return resultat;
}

bool lireDevis(std::istream& in, Devis& d, std::vector<std::string>& erreurs)
{
    d = Devis();
    erreurs.clear();

    bool clientValide = false;
    bool sectionOuverte = false;
    std::size_t numeroLigne = 0;
    std::string texte;

    while (std::getline(in, texte)) {
        ++numeroLigne;
        if (!texte.empty() && texte.back() == '\r') texte.pop_back();
        if (texte.empty() || texte[0] == '#') continue;

        const std::vector<std::string> champs = decouper(texte, ';');
        const std::string& motCle = champs[0];
        const auto signaler = [&erreurs, numeroLigne](const std::string& motif) {
            erreurs.push_back("ligne " + std::to_string(numeroLigne) + " : " + motif);
        };

        if (motCle == "CLIENT" || motCle == "SECTION") {
            const std::size_t separateur = texte.find(';');
            const std::string valeur = separateur == std::string::npos
                ? "" : texte.substr(separateur + 1);

            if (motCle == "CLIENT") {
                if (valeur.empty()) {
                    signaler("nom de client vide");
                } else {
                    d.client = valeur;
                    clientValide = true;
                }
            } else if (valeur.empty()) {
                signaler("titre de section vide");
            } else {
                Section section;
                section.titre = valeur;
                d.sections.push_back(section);
                sectionOuverte = true;
            }
            continue;
        }

        if (motCle == "FOURNITURE" || motCle == "MAINOEUVRE") {
            if (champs.size() != 5) {
                signaler("nombre de champs incorrect (attendu 5)");
                continue;
            }
            if (!sectionOuverte) {
                signaler("ligne hors section");
                continue;
            }

            Ligne ligne;
            std::string motif;
            if (motCle == "FOURNITURE") {
                ligne.genre = Genre::Fourniture;
                ligne.designation = champs[1];
                ligne.unite = champs[2];
                if (!lireEntier(champs[3], ligne.quantite)) {
                    signaler("entier invalide : '" + champs[3] + "'");
                    continue;
                }
                ligne.personnes = 1;
                if (!lireEntier(champs[4], ligne.prixUnitaire)) {
                    signaler("entier invalide : '" + champs[4] + "'");
                    continue;
                }
            } else {
                ligne.genre = Genre::MainOeuvre;
                ligne.designation = champs[1];
                ligne.unite = "j";
                if (!lireEntier(champs[2], ligne.quantite)) {
                    signaler("entier invalide : '" + champs[2] + "'");
                    continue;
                }
                if (!lireEntier(champs[3], ligne.personnes)) {
                    signaler("entier invalide : '" + champs[3] + "'");
                    continue;
                }
                if (!lireEntier(champs[4], ligne.prixUnitaire)) {
                    signaler("entier invalide : '" + champs[4] + "'");
                    continue;
                }
            }

            if (!validerLigne(ligne, motif)) {
                signaler(motif);
                continue;
            }
            d.sections.back().lignes.push_back(ligne);
            continue;
        }

        if (motCle == "REMISE") {
            if (champs.size() != 2) {
                signaler("nombre de champs incorrect (attendu 2)");
                continue;
            }

            std::int64_t remise = 0;
            if (!lireEntier(champs[1], remise)) {
                signaler("entier invalide : '" + champs[1] + "'");
            } else if (remise < 0 || remise > TAUX_MAX_CENTIEMES) {
                signaler("remise invalide");
            } else {
                d.remiseCentiemes = remise;
            }
            continue;
        }

        if (motCle == "TVA") {
            if (champs.size() != 2) {
                signaler("nombre de champs incorrect (attendu 2)");
            } else if (champs[1] == "OUI") {
                d.exonere = false;
            } else if (champs[1] == "NON") {
                d.exonere = true;
            } else {
                signaler("valeur TVA invalide (OUI ou NON)");
            }
            continue;
        }

        signaler("mot-cle inconnu : " + motCle);
    }

    if (!clientValide) erreurs.push_back("client manquant");
    return erreurs.empty();
}
