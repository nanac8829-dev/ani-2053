#include <iostream>
#include <string>

int main() {
    int n;
    std::cin >> n;

    int points = 0;
    int segments = 0;
    int triangles = 0;
    int refuses = 0;

    for (int i = 0; i < n; i++) {
        std::string type;
        int s;
        std::cin >> type >> s;

        int nombre = 0;
        int restants = 0;
        std::string unite;
        bool refuse = false;

        if (type == "POINTS") {
            nombre = s;
            restants = 0;
            unite = "POINTS";
        } else if (type == "LINES") {
            nombre = s / 2;
            restants = s % 2;
            unite = "SEGMENTS";
        } else if (type == "LINE_STRIP") {
            if (s >= 2) {
                nombre = s - 1;
                restants = 0;
            } else {
                nombre = 0;
                restants = s;
            }
            unite = "SEGMENTS";
        } else if (type == "TRIANGLES") {
            nombre = s / 3;
            restants = s % 3;
            unite = "TRIANGLES";
        } else if (type == "TRIANGLE_STRIP" || type == "TRIANGLE_FAN") {
            if (s >= 3) {
                nombre = s - 2;
                restants = 0;
            } else {
                nombre = 0;
                restants = s;
            }
            unite = "TRIANGLES";
        } else {
            refuse = true;
        }

        if (refuse) {
            std::cout << type << " " << s << " REFUSE\n";
            refuses++;
        } else {
            std::cout << type << " " << s << " " << nombre << " "
                      << unite << " " << restants << "\n";
            if (unite == "POINTS") points += nombre;
            else if (unite == "SEGMENTS") segments += nombre;
            else triangles += nombre;
        }
    }

    std::cout << "POINTS " << points << "\n";
    std::cout << "SEGMENTS " << segments << "\n";
    std::cout << "TRIANGLES " << triangles << "\n";
    std::cout << "REFUSES " << refuses << "\n";

    return 0;
}