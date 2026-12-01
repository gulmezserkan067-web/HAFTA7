#include "islemler.h"

int main() {
    try {
        Mat g=fotoOku();
        vector<Mat> resimler={gaussGurultu(g,20),tuzBiber(g,0.05)};
        vector<string> adlar={"gauss","tuz_biber"};
        ofstream o("olcumler.csv"); o<<"resim,mse,rmse,mae,psnr,zncc,ortalama\n";
        for(int i=0;i<2;i++) {
            Mat f=dft2(resimler[i]),geri=gercek(dft2(f,true)),maske;
            Mat suzulen=maskeUygula(f,0,maske),temiz=gercek(dft2(suzulen,true));
            resimKaydet(adlar[i]+"_gurultulu.png",resimler[i]);
            resimKaydet(adlar[i]+"_yalniz_idft.png",geri);
            resimKaydet(adlar[i]+"_alcak_geciren_idft.png",temiz);
            resimKaydet(adlar[i]+"_mutlak_fark.png",abs(g-temiz));
            metrik(o,adlar[i]+"_gurultulu",g,resimler[i]);
            metrik(o,adlar[i]+"_yalniz_idft",g,geri);
            metrik(o,adlar[i]+"_idft_gurultuluya_gore",resimler[i],geri);
            metrik(o,adlar[i]+"_alcak_geciren",g,temiz);
        }
        return 0;
    } catch(const exception& e) {
        cerr << e.what() << endl;
        return 1;
    }
}
