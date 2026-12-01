#include "islemler.h"

int main() {
    try {
        Mat g=fotoOku(),f=dft2(g);
        spektrum("02_harmonik_matrisi.png",f);
        FileStorage kayit("harmonik_matrisi.yml.gz",FileStorage::WRITE);
        kayit<<"DFT"<<f; kayit.release();
        Mat geri=gercek(dft2(f,true));
        resimKaydet("03_ters_dft.png",geri);
        ofstream o("olcumler.csv");
        o<<"resim,mse,rmse,mae,psnr,zncc,ortalama\n";
        metrik(o,"DFT_IDFT",g,geri);
        return 0;
    } catch(const exception& e) {
        cerr << e.what() << endl;
        return 1;
    }
}
