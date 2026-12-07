// numeros.cpp -- EXERCICE 2 : A COMPLETER (lire numeros.hpp, qui contient les specifications)
#include "numeros.hpp"

#include <cstdint>

// Vous pouvez ajouter ici des fonctions auxiliaires (de preference dans un namespace anonyme).

namespace {

bool typeValide(const std::string& type)
{
    return type == "DEV" || type == "FAC" || type == "AV";
}

bool chiffres(const std::string& texte)
{
    if (texte.empty()) return false;
    for (char c : texte) {
        if (c < '0' || c > '9') return false;
    }
    return true;
}

int valeurNumerique(const std::string& texte)
{
    int valeur = 0;
    for (char c : texte) valeur = valeur * 10 + (c - '0');
    return valeur;
}

}  // namespace

std::string genererNumero(const std::string& type, int annee, int sequence)
{
    if (!typeValide(type) || annee < 2000 || annee > 2999 || sequence < 1 ||
        sequence > 999999) {
        return "";
    }

    std::string texteSequence = std::to_string(sequence);
    while (texteSequence.size() < 4) texteSequence.insert(0, 1, '0');
    return type + "-" + std::to_string(annee) + "-" + texteSequence;
}

bool analyserNumero(const std::string& texte, std::string& type, int& annee, int& sequence,
                    std::string& erreur)
{
    const std::size_t premierTiret = texte.find('-');
    const std::size_t deuxiemeTiret =
        premierTiret == std::string::npos ? std::string::npos : texte.find('-', premierTiret + 1);
    if (premierTiret == std::string::npos || deuxiemeTiret == std::string::npos ||
        texte.find('-', deuxiemeTiret + 1) != std::string::npos) {
        erreur = "format invalide";
        return false;
    }

    const std::string typeLu = texte.substr(0, premierTiret);
    const std::string anneeTexte = texte.substr(premierTiret + 1, deuxiemeTiret - premierTiret - 1);
    const std::string sequenceTexte = texte.substr(deuxiemeTiret + 1);

    if (!typeValide(typeLu)) {
        erreur = "type inconnu";
        return false;
    }
    if (anneeTexte.size() != 4 || !chiffres(anneeTexte)) {
        erreur = "annee invalide";
        return false;
    }
    const int anneeLue = valeurNumerique(anneeTexte);
    if (anneeLue < 2000 || anneeLue > 2999) {
        erreur = "annee invalide";
        return false;
    }
    if (sequenceTexte.size() < 4 || sequenceTexte.size() > 9 || !chiffres(sequenceTexte)) {
        erreur = "sequence invalide";
        return false;
    }

    const int sequenceLue = valeurNumerique(sequenceTexte);
    if (sequenceLue == 0) {
        erreur = "sequence invalide";
        return false;
    }

    type = typeLu;
    annee = anneeLue;
    sequence = sequenceLue;
    erreur.clear();
    return true;
}

bool sansTrou(const std::vector<std::string>& numeros, std::string& erreur)
{
    std::string typeInitial;
    int anneeInitiale = 0;
    std::int64_t sequenceAttendue = 1;

    for (std::size_t i = 0; i < numeros.size(); ++i) {
        std::string type;
        int annee = 0;
        int sequence = 0;
        std::string motif;
        if (!analyserNumero(numeros[i], type, annee, sequence, motif)) {
            erreur = "numero invalide : " + numeros[i] + " (" + motif + ")";
            return false;
        }

        if (i == 0) {
            typeInitial = type;
            anneeInitiale = annee;
        } else if (type != typeInitial || annee != anneeInitiale) {
            erreur = "type ou annee different : " + numeros[i];
            return false;
        }

        if (sequence > sequenceAttendue) {
            erreur = "trou avant : " + numeros[i];
            return false;
        }
        if (sequence < sequenceAttendue) {
            erreur = "doublon ou desordre : " + numeros[i];
            return false;
        }
        ++sequenceAttendue;
    }

    erreur.clear();
    return true;
}
