#include "islemler.h"

int main() {
    try {
        vector<double> v(N);
        sinusDoldur(v,12,8,PI/4,FS);
        auto g=gurultuEkle(v,0.4), a=gaussFiltre(g), m=medyanFiltre(a), d=medyanFiltre(g);
        csv("sinyaller.csv",{v,g,a,m,d},"ornek,temiz,gurultulu,gauss,gauss_sonra_medyan,dogrudan_medyan");
        grafik("01_gauss.png",{v,g,a},{"Temiz","Gurultulu","Gauss"},"Gauss filtre",(N-1)/FS,"Zaman (s)");
        grafik("02_medyan.png",{v,a,m},{"Temiz","Gauss","Gauss sonra medyan"},"Sirali filtreleme",(N-1)/FS,"Zaman (s)");
        ofstream f("olcumler.txt");
        f<<"Gurultulu RMSE: "<<rmse(v,g)<<"\nGauss RMSE: "<<rmse(v,a)<<"\nGauss sonra medyan RMSE: "<<rmse(v,m)<<"\nDogrudan medyan RMSE: "<<rmse(v,d)<<'\n';
        return 0;
    } catch(const exception& e) {
        cerr << e.what() << endl;
        return 1;
    }
}
