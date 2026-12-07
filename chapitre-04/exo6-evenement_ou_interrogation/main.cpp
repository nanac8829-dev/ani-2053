#include <iostream>
#include <string>

int main() {
    int v = 0;
    int n = 0;
    if (!(std::cin >> v >> n)) {
        n = 0;
    }
    int xe = 0;
    int xi = 0;
    int se = 0;
    int si = 0;
    int mq = 0;
    bool sp = false;
    bool lf = false;
    bool rt = false;
    for (int i = 1; i <= n; i++) {
        int k = 0;
        if (!(std::cin >> k)) {
            break;
        }
        bool appui = false;
        for (int j = 0; j < k; j++) {
            std::string e;
            if (!(std::cin >> e) || e.size() < 2) {
                break;
            }
            bool on = (e[0] == '+');
            std::string nom = e.substr(1);
            if (nom == "SPACE") {
                sp = on;
                if (on) {
                    se++;
                    appui = true;
                }
            } else if (nom == "RIGHT") {
                rt = on;
                if (on) {
                    xe += v;
                }
            } else if (nom == "LEFT") {
                lf = on;
                if (on) {
                    xe -= v;
                }
            }
        }
        if (sp) {
            si++;
        }
        if (rt) {
            xi += v;
        }
        if (lf) {
            xi -= v;
        }
        if (appui && !sp) {
            mq++;
        }
        std::cout << i << " " << xe << " " << xi << "\n";
    }
    std::cout << "SAUTS EVENEMENTS " << se << "\n";
    std::cout << "SAUTS INTERROGATION " << si << "\n";
    std::cout << "MANQUES " << mq << "\n";
    return 0;
}