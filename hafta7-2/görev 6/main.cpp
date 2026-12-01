#include "islemler.h"

int main() {
    try {
        vector<double> a(N),b(N),toplam(N),temiz(N);
        sinusDoldur(a,12,50,0,FS); sinusDoldur(b,5,30,0,FS);
        auto ga=gurultuEkle(a,0.4,42),gb=gurultuEkle(b,0.4,43);
        for(int i=0;i<N;i++) { toplam[i]=ga[i]+gb[i]; temiz[i]=a[i]+b[i]; }
        vector<vector<double>> sinyaller={ga,gb,toplam},referans={a,b,temiz};
        vector<string> adlar={"50Hz_12","30Hz_5","toplam"};
        ofstream o("olcumler.csv");
        o<<"sinyal,once_rmse,sonra_rmse,kalan_pozitif_frekanslar\n";
        for(int i=0;i<3;i++) {
            auto f=dft(sinyaller[i]),su= frekansFiltre(f,2.5);
            auto geri=tersDft(su);
            grafik(adlar[i]+"_sonuc.png",{referans[i],sinyaller[i],geri},{"Temiz","Gurultulu","Frekans filtresi"},"Genlik esigi = 2.5",(N-1)/FS,"Zaman (s)");
            grafik(adlar[i]+"_spektrum.png",{harmonikler(f),harmonikler(su)},{"Once","Sonra"},"Genlik esigi ile harmonik eleme",FS/2,"Frekans (Hz)",true);
            csv(adlar[i]+"_sinyaller.csv",{referans[i],sinyaller[i],geri},"ornek,temiz,gurultulu,filtreli");
            harmonikKaydet(adlar[i]+"_filtreli_dft.csv",su);
            o<<adlar[i]<<','<<rmse(referans[i],sinyaller[i])<<','<<rmse(referans[i],geri)<<',';
            for(int k=1;k<=N/2;k++) if(abs(su[k])>0) o<<k*FS/N<<' ';
            o<<'\n';
        }
        return 0;
    } catch(const exception& e) {
        cerr << e.what() << endl;
        return 1;
    }
}
