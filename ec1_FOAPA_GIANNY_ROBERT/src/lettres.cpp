// lettres.cpp -- EXERCICE 3 : A COMPLETER (lire lettres.hpp, qui contient les specifications)
#include "lettres.hpp"

namespace {

// Tables fournies (inutile de les retaper).
const char* const UNITES[20] = {"zero", "un", "deux", "trois", "quatre", "cinq", "six", "sept",
                                "huit", "neuf", "dix", "onze", "douze", "treize", "quatorze",
                                "quinze", "seize", "dix-sept", "dix-huit", "dix-neuf"};
const char* const DIZAINES[7] = {"", "", "vingt", "trente", "quarante", "cinquante", "soixante"};

// Suggestion de decoupage (a vous de decider) :
//   std::string sousCent(int n, bool final);    // 1..99
//   std::string sousMille(int n, bool final);   // 1..999
// 'final' vaut true si le groupe est le DERNIER mot du nombre : « quatre-vingts » et « deux cents »
// prennent un 's' seulement a la fin, et jamais devant « mille ».

std::string sousCent(int n, bool final)
{
    if (n < 20) return UNITES[n];

    if (n < 70) {
        const int unite = n % 10;
        std::string resultat = DIZAINES[n / 10];
        if (unite == 0) return resultat;
        if (unite == 1) return resultat + " et un";
        return resultat + "-" + UNITES[unite];
    }

    if (n < 80) {
        if (n == 71) return "soixante et onze";
        return "soixante-" + std::string(UNITES[n - 60]);
    }

    if (n == 80) return final ? "quatre-vingts" : "quatre-vingt";
    return "quatre-vingt-" + std::string(UNITES[n - 80]);
}

std::string sousMille(int n, bool final)
{
    const int centaines = n / 100;
    const int reste = n % 100;

    if (centaines == 0) return sousCent(n, final);

    std::string resultat = centaines == 1 ? "cent" : std::string(UNITES[centaines]) + " cent";
    if (reste == 0) {
        if (centaines > 1 && final) resultat += "s";
        return resultat;
    }

    return resultat + " " + sousCent(reste, final);
}

}  // namespace

std::string enLettres(std::int64_t n)
{
    if (n < 0 || n > 999999999) return "";
    if (n == 0) return "zero";

    std::string resultat;

    if (n >= 1000000) {
        const int millions = static_cast<int>(n / 1000000);
        resultat = millions == 1 ? "un million" : sousMille(millions, true) + " millions";
        n %= 1000000;
        if (n > 0) resultat += " ";
    }

    if (n >= 1000) {
        const int milliers = static_cast<int>(n / 1000);
        if (milliers == 1) resultat += "mille";
        else resultat += sousMille(milliers, false) + " mille";
        n %= 1000;
        if (n > 0) resultat += " ";
    }

    if (n > 0) resultat += sousMille(static_cast<int>(n), true);
    return resultat;
}

std::string montantEnLettres(Montant n)
{
    if (n < 0 || n > 999999999) return "";

    std::string resultat = enLettres(n);
    if (n >= 1000000 && n % 1000000 == 0) resultat += " de";
    resultat += n == 0 || n == 1 ? " franc CFA" : " francs CFA";
    return resultat;
}
