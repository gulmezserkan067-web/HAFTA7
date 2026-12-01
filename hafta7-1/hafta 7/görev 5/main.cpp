#include "islemler.h"

int main() {
    try {
        vector<double> a(N),b(N),toplam(N),temiz(N);
        sinusDoldur(a,12,50,0,FS); sinusDoldur(b,5,30,0,FS);
        auto ga=gurultuEkle(a,0.4,42),gb=gurultuEkle(b,0.4,43);
        for(int i=0;i<N;i++) { toplam[i]=ga[i]+gb[i]; temiz[i]=a[i]+b[i]; }
        vector<vector<double>> sinyaller={ga,gb,toplam};
        vector<string> adlar={"50Hz_12","30Hz_5","toplam"};
        for(int i=0;i<3;i++) {
            auto f=dft(sinyaller[i]);
            grafik(adlar[i]+"_sinyal.png",{sinyaller[i]},{adlar[i]},"Gurultulu sinyal",(N-1)/FS,"Zaman (s)");
            grafik(adlar[i]+"_dft.png",{harmonikler(f)},{adlar[i]},"Tek yonlu genlik spektrumu",FS/2,"Frekans (Hz)",true);
            harmonikKaydet(adlar[i]+"_dft.csv",f);
        }
        csv("sinyaller.csv",{a,b,ga,gb,toplam},"ornek,temiz50,temiz30,gurultulu50,gurultulu30,toplam");
        auto fa=dft(ga),fb=dft(gb),ft=dft(toplam);
        double hata=0;
        for(int k=0;k<N;k++) hata=max(hata,abs(ft[k]-fa[k]-fb[k]));
        ofstream o("olcumler.txt");
        o<<"DFT dogrusallik en buyuk mutlak hata: "<<hata<<'\n';
        return 0;
    } catch(const exception& e) {
        cerr << e.what() << endl;
        return 1;
    }
}
