#include "islemler.h"

int main() {
    try {
        Mat g=fotoOku();
        vector<Mat> resimler={g,gaussGurultu(g,20),tuzBiber(g,0.05)};
        vector<string> adlar={"orijinal","gauss","tuz_biber"};
        vector<string> filtreler={"low_pass","high_pass","band_pass","band_reject"};
        ofstream o("olcumler.csv"); o<<"resim,mse,rmse,mae,psnr,zncc,ortalama\n";
        for(int i=0;i<3;i++) {
            resimKaydet(adlar[i]+"_giris.png",resimler[i]);
            Mat f=dft2(resimler[i]);
            for(int j=0;j<4;j++) {
                Mat maske,s=maskeUygula(f,j,maske),geri=gercek(dft2(s,true));
                string ad=adlar[i]+"_"+filtreler[j];
                resimKaydet(ad+".png",geri);
                if(j==1 || j==2) resimKaydet(ad+"_isaretli_128.png",geri+128);
                spektrum(ad+"_spektrum.png",s);
                if(i==0) resimKaydet(filtreler[j]+"_maske.png",maske);
                metrik(o,ad,g,geri);
            }
        }
        return 0;
    } catch(const exception& e) {
        cerr << e.what() << endl;
        return 1;
    }
}
