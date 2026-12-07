#include <iostream>
#include <string>

int main() {
    int v, n;
    std::cin >> v >> n;

    int xe = 0, xi = 0;
    int sautsEv = 0, sautsInt = 0, manques = 0;

    // État des trois touches : enfoncée (true) ou relâchée (false).
    bool space = false, left = false, right = false;

    for (int i = 1; i <= n; i++) {
        int k;
        std::cin >> k;

        // Y a-t-il eu au moins un +SPACE dans cette image ?
        bool appuiSpace = false;

        for (int j = 0; j < k; j++) {
            std::string e;
            std::cin >> e;

            char signe = e[0];
            std::string nom = e.substr(1);
            bool enfoncee = (signe == '+');

            if (nom == "SPACE") {
                space = enfoncee;
                if (enfoncee) {
                    sautsEv++;          // chaque +SPACE compte, répétitions comprises
                    appuiSpace = true;
                }
            } else if (nom == "RIGHT") {
                right = enfoncee;
                if (enfoncee) xe += v;  // chaque +RIGHT avance
            } else if (nom == "LEFT") {
                left = enfoncee;
                if (enfoncee) xe -= v;  // chaque +LEFT recule
            }
            // Tout autre nom est ignoré.
        }

        // Interrogation : une seule fois, après tous les événements.
        if (space) sautsInt++;
        if (right) xi += v;
        if (left) xi -= v;

        // Appui manqué : un +SPACE vu, mais SPACE n'est plus enfoncée à la fin.
        if (appuiSpace && !space) manques++;

        std::cout << i << " " << xe << " " << xi << "\n";
    }

    std::cout << "SAUTS EVENEMENTS " << sautsEv << "\n";
    std::cout << "SAUTS INTERROGATION " << sautsInt << "\n";
    std::cout << "MANQUES " << manques << "\n";
    return 0;
}