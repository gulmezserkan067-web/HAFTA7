#include "islemler.h"

int main() {
    try {
        vector<double> v(N);
        sinusDoldur(v,12,8,PI/4,FS);
        auto g=gurultuEkle(v,0.4);
        auto f=dft(v), fg=dft(g);
        harmonikKaydet("temiz_dft.csv",f); harmonikKaydet("gurultulu_dft.csv",fg);
        grafik("01_harmonikler.png",{harmonikler(f),harmonikler(fg)},{"Temiz","Gurultulu"},"Tek yonlu genlik spektrumu",FS/2,"Frekans (Hz)",true);
        ofstream o("olcumler.txt");
        auto h=harmonikler(f),hg=harmonikler(fg);
        o<<"8 Hz temiz genlik: "<<h[8]<<"\n8 Hz gurultulu genlik: "<<hg[8]<<"\nDFT-IDFT RMSE: "<<rmse(v,tersDft(f))<<'\n';
        return 0;
    } catch(const exception& e) {
        cerr << e.what() << endl;
        return 1;
    }
}
