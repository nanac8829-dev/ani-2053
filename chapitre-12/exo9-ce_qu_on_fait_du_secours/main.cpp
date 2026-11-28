#include <iostream>
#include <string>

enum class Genre { Proposer, Effacer, LectureSeule, Autre };

struct Decision {
    std::string action;
    Genre genre;
};

std::string enMinutes(long long secondes) {
    long long minutes = secondes / 60;
    long long reste = secondes % 60;
    std::string chiffres = std::to_string(reste);
    if (reste < 10) {
        chiffres = "0" + chiffres;
    }
    return std::to_string(minutes) + ":" + chiffres;
}

// Les regles s'appliquent dans l'ordre : la premiere qui convient l'emporte.
Decision decider(const std::string& d, const std::string& b,
                 const std::string& verrou) {
    bool documentExiste = (d != "-");
    bool secoursExiste = (b != "-");

    if (verrou == "PRIS") {
        return {"LECTURE_SEULE", Genre::LectureSeule};
    }
    if (!secoursExiste) {
        if (documentExiste) {
            return {"OUVRIR_DOCUMENT", Genre::Autre};
        }
        return {"PLANCHE_VIDE", Genre::Autre};
    }
    if (!documentExiste) {
        return {"PROPOSER SANS_NOM", Genre::Proposer};
    }
    long long instantDocument = std::stoll(d);
    long long instantSecours = std::stoll(b);
    if (instantSecours <= instantDocument) {
        return {"EFFACER_SECOURS", Genre::Effacer};
    }
    return {"PROPOSER " + enMinutes(instantSecours - instantDocument),
            Genre::Proposer};
}

int main() {
    std::string nom, mot, d, b, verrou;
    int proposes = 0;
    int effaces = 0;
    int lectureSeule = 0;

    while (std::cin >> nom >> mot >> d >> mot >> b >> mot >> verrou) {
        Decision decision = decider(d, b, verrou);
        std::cout << nom << " " << decision.action << "\n";
        if (decision.genre == Genre::Proposer) {
            proposes++;
        } else if (decision.genre == Genre::Effacer) {
            effaces++;
        } else if (decision.genre == Genre::LectureSeule) {
            lectureSeule++;
        }
    }

    std::cout << "PROPOSES " << proposes << "\n";
    std::cout << "EFFACES " << effaces << "\n";
    std::cout << "LECTURE_SEULE " << lectureSeule << "\n";
    return 0;
} 