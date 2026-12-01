#include "islemler.h"

int main() {
    try {
        vector<double> v(N);
        sinusDoldur(v,12,8,PI/4,FS);
        auto g=gurultuEkle(v,0.4);
        csv("sinyaller.csv",{v,g},"ornek,temiz,gurultulu");
        grafik("01_gurultu.png",{v,g},{"Temiz","Gurultulu oran=0.4"},"Rastgele gurultu",(N-1)/FS,"Zaman (s)");
        return 0;
    } catch(const exception& e) {
        cerr << e.what() << endl;
        return 1;
    }
}
