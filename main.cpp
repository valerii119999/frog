#include "perfume.hpp"
#include <limits>

int main(int argc, char* argv[]) {
    string fname = (argc > 1) ? argv[1] : "perfumes.txt";
    PerfumeDB db(fname);

    int cmd;
    do {
        cout << "\n1-Show 2-Add 3-Del 4-Edit 5-Search 0-Exit: ";
        cin >> cmd;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        if (cmd == 1) db.show();
        else if (cmd == 2) {
            string n, b; double p; int v;
            cout << "Name Brand Price Volume: ";
            cin >> n >> b >> p >> v;
            db.add(Perfume(n, b, p, v));
        }
        else if (cmd == 3) {
            db.show();
            int i; cout << "Index: "; cin >> i; db.remove(i);
        }
        else if (cmd == 4) {
            db.show();
            int i; cout << "Index: "; cin >> i; db.edit(i);
        }
        else if (cmd == 5) {
            string b; double m;
            cout << "Brand MaxPrice: "; cin >> b >> m;
            db.search(b, m);
        }
    } while (cmd != 0);
}