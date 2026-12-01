#include "islemler.h"

int main() {
    try {
        vector<double> v(N);
        sinusDoldur(v,12,8,PI/4,FS);
        csv("sinyal.csv",{v},"ornek,sinyal");
        grafik("01_sinus.png",{v},{"A=12 f=8 faz=pi/4"},"Sinus sinyali",(N-1)/FS,"Zaman (s)");
        return 0;
    } catch(const exception& e) {
        cerr << e.what() << endl;
        return 1;
    }
}
