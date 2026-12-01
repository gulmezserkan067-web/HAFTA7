#include "islemler.h"

int main() {
    try {
        Mat g=fotoOku();
        vector<Mat> resimler={g,gaussGurultu(g,20),tuzBiber(g,0.05)};
        vector<string> adlar={"orijinal","gauss","tuz_biber"};
        ofstream o("olcumler.csv"); o<<"resim,mse,rmse,mae,psnr,zncc,ortalama\n";
        for(int i=0;i<3;i++) {
            resimKaydet(adlar[i]+".png",resimler[i]);
            Mat f=dft2(resimler[i]);
            spektrum(adlar[i]+"_spektrum.png",f);
            FileStorage kayit(adlar[i]+"_harmonik.yml.gz",FileStorage::WRITE);
            kayit<<"DFT"<<f;
            metrik(o,adlar[i],g,resimler[i]);
        }
        return 0;
    } catch(const exception& e) {
        cerr << e.what() << endl;
        return 1;
    }
}
