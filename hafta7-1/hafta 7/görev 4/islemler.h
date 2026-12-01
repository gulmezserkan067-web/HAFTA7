#pragma once
#include <opencv2/opencv.hpp>
#include <algorithm>
#include <cmath>
#include <complex>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <stdexcept>
#include <vector>
using namespace std;
using namespace cv;
using Sayi=complex<double>;
const double PI=acos(-1.0);
const int N=512;
const double FS=512;

void boyutKontrol(size_t n) {
    if(n==0 || (n&(n-1))) throw invalid_argument("Boyut 2'nin kuvveti olmali.");
}

void sinusDoldur(vector<double>& v,double genlik,double frekans,double faz,double fs) {
    boyutKontrol(v.size());
    if(fs<=0 || frekans<0 || frekans>=fs/2) throw invalid_argument("Gecersiz frekans.");
    for(size_t i=0;i<v.size();i++) v[i]=genlik*sin(2*PI*frekans*i/fs+faz);
}

vector<double> gurultuEkle(const vector<double>& v,double oran,unsigned tohum=42) {
    if(v.empty() || oran<0 || oran>1) throw invalid_argument("Gecersiz gurultu orani.");
    double genlik=0;
    for(double x:v) genlik=max(genlik,abs(x));
    mt19937 uretec(tohum);
    uniform_real_distribution<double> dagilim(-genlik*oran,genlik*oran);
    vector<double> sonuc=v;
    for(double& x:sonuc) x+=dagilim(uretec);
    return sonuc;
}

vector<double> gaussFiltre(const vector<double>& v,int yari=3,double sigma=1.2) {
    vector<double> sonuc(v.size()),agirlik(2*yari+1);
    double toplam=0;
    for(int j=-yari;j<=yari;j++) toplam+=(agirlik[j+yari]=exp(-j*j/(2*sigma*sigma)));
    for(double& a:agirlik) a/=toplam;
    for(int i=0;i<(int)v.size();i++)
        for(int j=-yari;j<=yari;j++) sonuc[i]+=v[clamp(i+j,0,(int)v.size()-1)]*agirlik[j+yari];
    return sonuc;
}

vector<double> medyanFiltre(const vector<double>& v,int yari=2) {
    vector<double> sonuc(v.size());
    for(int i=0;i<(int)v.size();i++) {
        vector<double> pencere;
        for(int j=-yari;j<=yari;j++) pencere.push_back(v[clamp(i+j,0,(int)v.size()-1)]);
        sort(pencere.begin(),pencere.end());
        sonuc[i]=pencere[yari];
    }
    return sonuc;
}

vector<Sayi> dft(const vector<double>& v) {
    boyutKontrol(v.size());
    int n=v.size();
    vector<Sayi> tablo(n),sonuc(n);
    for(int i=0;i<n;i++) tablo[i]=polar(1.0,-2*PI*i/n);
    for(int k=0;k<n;k++)
        for(int t=0;t<n;t++) sonuc[k]+=v[t]*tablo[(k*t)%n];
    return sonuc;
}

vector<double> tersDft(const vector<Sayi>& v) {
    boyutKontrol(v.size());
    int n=v.size();
    vector<Sayi> tablo(n);
    vector<double> sonuc(n);
    for(int i=0;i<n;i++) tablo[i]=polar(1.0,2*PI*i/n);
    for(int t=0;t<n;t++) {
        Sayi toplam=0;
        for(int k=0;k<n;k++) toplam+=v[k]*tablo[(k*t)%n];
        sonuc[t]=toplam.real()/n;
    }
    return sonuc;
}

vector<double> harmonikler(const vector<Sayi>& v) {
    vector<double> sonuc(v.size()/2+1);
    for(size_t k=0;k<sonuc.size();k++) sonuc[k]=abs(v[k])/v.size()*((k==0 || k==v.size()/2)?1:2);
    return sonuc;
}

vector<Sayi> frekansFiltre(vector<Sayi> v,double esik) {
    int n=v.size();
    for(int k=0;k<n;k++) {
        double genlik=abs(v[k])/n*((k==0 || k==n/2)?1:2);
        if(genlik<esik) v[k]=0;
    }
    return v;
}

double rmse(const vector<double>& a,const vector<double>& b) {
    double toplam=0;
    for(size_t i=0;i<a.size();i++) toplam+=(a[i]-b[i])*(a[i]-b[i]);
    return sqrt(toplam/a.size());
}

void csv(const string& ad,const vector<vector<double>>& v,const string& baslik) {
    ofstream f(ad);
    f<<setprecision(12)<<baslik<<'\n';
    for(size_t i=0;i<v[0].size();i++) {
        f<<i;
        for(auto& s:v) f<<','<<s[i];
        f<<'\n';
    }
}

void grafik(const string& dosya,const vector<vector<double>>& seri,const vector<string>& isim,
            const string& baslik,double xmax,const string& xAdi,bool sap=false) {
    Mat resim(600,1100,CV_8UC3,Scalar(250,250,250));
    Scalar renkler[]={Scalar(200,75,15),Scalar(30,120,230),Scalar(70,150,30),Scalar(160,30,160)};
    double alt=0,ust=0;
    for(auto& v:seri) for(double x:v) { alt=min(alt,x); ust=max(ust,x); }
    double pay=max(0.1,(ust-alt)*0.1);
    alt-=pay; ust+=pay;
    auto p=[&](double x,double y){return Point(cvRound(85+x/xmax*970),cvRound(490-(y-alt)/(ust-alt)*370));};
    for(int j=0;j<=5;j++) {
        double y=alt+(ust-alt)*j/5;
        line(resim,p(0,y),p(xmax,y),Scalar(215,215,215));
        putText(resim,format("%.1f",y),Point(12,p(0,y).y+5),FONT_HERSHEY_SIMPLEX,0.45,Scalar(50,50,50));
        double x=xmax*j/5;
        putText(resim,format("%.2f",x),Point(p(x,alt).x-15,515),FONT_HERSHEY_SIMPLEX,0.45,Scalar(50,50,50));
    }
    rectangle(resim,Point(85,120),Point(1055,490),Scalar(80,80,80));
    for(size_t s=0;s<seri.size();s++) {
        const auto& v=seri[s];
        for(size_t i=0;i<v.size();i++) {
            Point q=p(xmax*i/(v.size()-1),v[i]);
            if(sap) line(resim,p(xmax*i/(v.size()-1),0),q,renkler[s%4],1,LINE_AA);
            else if(i) line(resim,p(xmax*(i-1)/(v.size()-1),v[i-1]),q,renkler[s%4],1,LINE_AA);
        }
        putText(resim,isim[s],Point(85+s*240,85),FONT_HERSHEY_SIMPLEX,0.5,renkler[s%4],1,LINE_AA);
    }
    putText(resim,baslik,Point(85,40),FONT_HERSHEY_SIMPLEX,0.7,Scalar(30,30,30),1,LINE_AA);
    putText(resim,xAdi,Point(450,560),FONT_HERSHEY_SIMPLEX,0.55,Scalar(30,30,30),1,LINE_AA);
    imwrite(dosya,resim);
}

Mat fotoOku() {
    Mat g=imread("giris.png",IMREAD_GRAYSCALE);
    if(g.empty()) throw runtime_error("giris.png bulunamadi.");
    resize(g,g,Size(256,256),0,0,INTER_AREA);
    imwrite("01_gri.png",g);
    g.convertTo(g,CV_64F);
    return g;
}

Mat dft2(const Mat& g,bool ters=false) {
    boyutKontrol(g.rows); boyutKontrol(g.cols);
    int h=g.rows,w=g.cols;
    Mat ara(h,w,CV_64FC2,Scalar(0,0)),sonuc(h,w,CV_64FC2,Scalar(0,0));
    vector<Sayi> tx(w),ty(h);
    double isaret=ters?1:-1;
    for(int i=0;i<w;i++) tx[i]=polar(1.0,isaret*2*PI*i/w);
    for(int i=0;i<h;i++) ty[i]=polar(1.0,isaret*2*PI*i/h);
    for(int y=0;y<h;y++)
        for(int k=0;k<w;k++) {
            Sayi toplam=0;
            for(int x=0;x<w;x++) {
                Sayi deger;
                if(g.channels()==1) deger=g.at<double>(y,x);
                else { Vec2d z=g.at<Vec2d>(y,x); deger=Sayi(z[0],z[1]); }
                toplam+=deger*tx[(k*x)%w];
            }
            ara.at<Vec2d>(y,k)=Vec2d(toplam.real(),toplam.imag());
        }
    for(int x=0;x<w;x++)
        for(int k=0;k<h;k++) {
            Sayi toplam=0;
            for(int y=0;y<h;y++) {
                Vec2d z=ara.at<Vec2d>(y,x);
                toplam+=Sayi(z[0],z[1])*ty[(k*y)%h];
            }
            if(ters) toplam/=w*h;
            sonuc.at<Vec2d>(k,x)=Vec2d(toplam.real(),toplam.imag());
        }
    return sonuc;
}

Mat gercek(const Mat& f) {
    Mat g(f.size(),CV_64F);
    for(int y=0;y<f.rows;y++) for(int x=0;x<f.cols;x++) g.at<double>(y,x)=f.at<Vec2d>(y,x)[0];
    return g;
}

void resimKaydet(const string& ad,const Mat& g) {
    Mat b;
    g.convertTo(b,CV_8U);
    imwrite(ad,b);
}

void spektrum(const string& ad,const Mat& f) {
    Mat b(f.size(),CV_8U);
    double ust=log1p(255.0*f.total());
    for(int y=0;y<f.rows;y++) for(int x=0;x<f.cols;x++) {
        Vec2d z=f.at<Vec2d>(y,x);
        b.at<uchar>((y+f.rows/2)%f.rows,(x+f.cols/2)%f.cols)=saturate_cast<uchar>(255*log1p(hypot(z[0],z[1]))/ust);
    }
    imwrite(ad,b);
}

Mat gaussGurultu(const Mat& g,double sigma,unsigned tohum=42) {
    if(sigma<0) throw invalid_argument("Sigma negatif olamaz.");
    mt19937 u(tohum);
    normal_distribution<double> d(0,sigma);
    Mat s=g.clone();
    for(int y=0;y<s.rows;y++) for(int x=0;x<s.cols;x++) s.at<double>(y,x)=clamp(g.at<double>(y,x)+d(u),0.0,255.0);
    return s;
}

Mat tuzBiber(const Mat& g,double oran,unsigned tohum=43) {
    if(oran<0 || oran>1) throw invalid_argument("Oran 0-1 arasinda olmali.");
    mt19937 u(tohum);
    uniform_real_distribution<double> d(0,1);
    Mat s=g.clone();
    for(int y=0;y<s.rows;y++) for(int x=0;x<s.cols;x++) {
        double z=d(u);
        if(z<oran/2) s.at<double>(y,x)=0;
        else if(z<oran) s.at<double>(y,x)=255;
    }
    return s;
}

void metrik(ofstream& f,const string& ad,const Mat& a,const Mat& b) {
    double ma=mean(a)[0],mb=mean(b)[0],aa=0,bb=0,ab=0,mse=0,mae=0;
    for(int y=0;y<a.rows;y++) for(int x=0;x<a.cols;x++) {
        double v=a.at<double>(y,x),u=b.at<double>(y,x),d=v-u;
        mse+=d*d; mae+=abs(d);
        aa+=(v-ma)*(v-ma); bb+=(u-mb)*(u-mb); ab+=(v-ma)*(u-mb);
    }
    mse/=a.total(); mae/=a.total();
    double zncc=aa*bb>0?ab/sqrt(aa*bb):numeric_limits<double>::quiet_NaN();
    double psnr=mse<1e-20?numeric_limits<double>::infinity():10*log10(255*255/mse);
    f<<ad<<','<<mse<<','<<sqrt(mse)<<','<<mae<<','<<psnr<<','<<zncc<<','<<mb<<'\n';
}

Mat maskeUygula(const Mat& f,int tur,Mat& maske) {
    Mat s=f.clone();
    maske=Mat(f.size(),CV_64F);
    for(int y=0;y<f.rows;y++) for(int x=0;x<f.cols;x++) {
        double d=hypot(min(x,f.cols-x),min(y,f.rows-y));
        double alcak=exp(-d*d/(2*24*24));
        double bant=exp(-d*d/(2*55*55))-exp(-d*d/(2*12*12));
        double h=tur==0?alcak:tur==1?1-alcak:tur==2?bant:1-bant;
        s.at<Vec2d>(y,x)*=h;
        maske.at<double>((y+f.rows/2)%f.rows,(x+f.cols/2)%f.cols)=255*h;
    }
    return s;
}

void harmonikKaydet(const string& ad,const vector<Sayi>& f) {
    ofstream o(ad);
    o<<setprecision(12)<<"k,frekans_hz,gercek,sanal,tek_yonlu_genlik\n";
    auto h=harmonikler(f);
    for(size_t k=0;k<f.size();k++) o<<k<<','<<(k<=f.size()/2?(double)k:(double)k-f.size())*FS/f.size()<<','<<f[k].real()<<','<<f[k].imag()<<','<<h[min(k,f.size()-k)]<<'\n';
}
