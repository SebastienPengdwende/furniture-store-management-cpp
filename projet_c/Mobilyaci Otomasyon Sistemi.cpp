#include <iostream>
#include <cstdlib>
#include <fstream>
#include <string>
#include <limits>
#include <ctime>
using namespace std;

void MobilyaEkle();
void MobilyaList();
void MobilyaAra();
void MobilyaGunc();
void MobilyaSil();
void MobilyaSat();
void SatisListe();
void KasaDurumu();
void DusukStok();
bool dosyaBak();

string satir;
struct Mobilya
	{
	 string kod,ad,kategori,malzeme,renk;
	 double fiyat;
     int adet;	
	};
struct Satis
   {
   	string satisNo,tarih,satisKod,satisAd;
   	int adet;
	double satisFiyat;
   };



int main() {
	int secim;
	do
	{system("cls");
	
	cout<<"=================================================="<<endl;
    cout<<"|         MOBILYACI OTOMASYON SISTEMI            |"<<endl;
    cout<<"=================================================="<<endl;
    cout<<"|                                                |"<<endl;
    cout<<"|    [ STOK YONETIMI ]                           |"<<endl;
    cout<<"|      1. Mobilya Ekle                           |"<<endl;
    cout<<"|      2. Mobilyalari Listele                    |"<<endl;
    cout<<"|      3. Mobilya Ara (Kod orn. M001)            |"<<endl;
    cout<<"|      4. Mobilya Guncelle                       |"<<endl;
    cout<<"|      5. Mobilya Sil                            |"<<endl;
    cout<<"|                                                |"<<endl;
    cout<<"|    [ SATIS VE KASA ]                           |"<<endl;
    cout<<"|      6. Mobilya Satisi Yap                     |"<<endl;
    cout<<"|      7. Satislari Listele                      |"<<endl;
    cout<<"|      8. Kasa Durumu                            |"<<endl;
    cout<<"|      9. Dusuk Stok Uyarisi                     |"<<endl;
    cout<<"|                                                |"<<endl;
    cout<<"--------------------------------------------------"<<endl;
    cout<<"|      0. cikis                                  |"<<endl;
    cout<<"=================================================="<<endl;
    cout<<"Seciminiz (0-9):";
    cin>>secim;
    if (cin.fail())
   {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    secim = -1;
   } 
	
    switch (secim)
    {
    	case 0:
    		cout<<"Programdan cikiliyor. Iyi gunler!"<<endl;
    	break;
    	case 1:
    		system("cls");
    		MobilyaEkle();
    	break;
    	case 2:
    		system("cls");
    		MobilyaList();
    	break;
    	case 3:
    		system("cls");
    		MobilyaAra();
    	break;
    	case 4:
    		system("cls");
    		MobilyaGunc();
    	break;
    	case 5:
    		system("cls");
    		MobilyaSil();
    	break;
    	case 6:
    		system("cls");
    		MobilyaSat();
    	break;
    	case 7:
    		system("cls");
    		SatisListe();
    	break;
    	case 8:
    		system("cls");
    		KasaDurumu();
    	break;
    	case 9:
    		system("cls");
    		DusukStok();
    	break;
    	default:
    	  {   
			   system("cls");
    			cout << "Gecersiz giris! Lutfen tekrar deneyiniz.\n\n";
    			system("pause");
           }
	}		
	
		
	}while(secim!=0);
    
    return 0;
}

void MobilyaEkle()
{

Mobilya mob;

	cout << "Mobilya Kodu (orn. M001): ";
	cin>>mob.kod;
    cout << "Mobilya Adi (bosluk yerine _): ";
    cin>>mob.ad;
    cout << "Kategori (Masa, Sandalye, Dolap...): ";
    cin>>mob.kategori;
    cout << "Malzeme (Ahsap, Metal, Kumas...): ";
    cin>>mob.malzeme;
    cout << "Renk: ";
    cin>>mob.renk;
    cout << "Birim Fiyati (TL): ";
    cin>>mob.fiyat;
       if (cin.fail() || mob.fiyat < 0)
	   {
       cin.clear();
       cin.ignore(numeric_limits<streamsize>::max(), '\n');
       cout << "Gecersiz giris! Lutfen tekrar deneyiniz.\n";
       system("pause");
        return;
        }
    cout << "Stok Adedi: ";
    cin>>mob.adet;
        if (cin.fail() || mob.adet < 0)
	   {
       cin.clear();
       cin.ignore(numeric_limits<streamsize>::max(), '\n');
       cout << "Gecersiz giris! Lutfen tekrar deneyiniz.\n";
       system("pause");
        return;
        }
    ofstream mobilya("mobilya.txt", ios::app);
             mobilya << mob.kod << " "
                     << mob.ad << " "
                     << mob.kategori << " "
                     << mob.malzeme << " "
                     << mob.renk << " "
                     << mob.fiyat << " "
                     << mob.adet << "\n";
    mobilya.close();
    cout << "Mobilyaniz basariyla eklendi!"<<endl;
    system("pause");
}

void MobilyaList()
{if (!dosyaBak()) return;
ifstream mobilya("mobilya.txt");
	while(getline(mobilya,satir))
	{ 
		cout <<satir<<endl;
	}
	mobilya.close();
	cout << "\n";
    system("pause");
}

void MobilyaAra()
{if (!dosyaBak()) return;
	int secim;
	bool dogru=true,bos=true;
	string kod;
	cout << "Aramak istediginiz mobilyanin kodunu giriniz: ";
	cin>>kod;

	ifstream mobilya("mobilya.txt");
	while(getline(mobilya,satir))
	   {
					if (satir.find(kod) != -1) 
			 {
                cout <<satir<<endl;
                dogru = false;
             }
					
		}
	if(dogru) cout << "Girilen bilgiler eslesmedi veya boyle bir mobilya bulunmamaktadir."<<endl;

	mobilya.close();
	cout << "\n";
	system("pause");


}

void MobilyaGunc()
{if (!dosyaBak()) return;
    string kod;
    bool dogru=true;
	cout << "Guncellemek istediginiz mobilyanin kodunu giriniz: ";
	cin>>kod;
    ifstream mobilya("mobilya.txt");
	ofstream temp("temp.txt");

	while(getline(mobilya,satir))
	{ 
	  if(satir.rfind(kod+" ",0)!=-1)
	  {	dogru = false;
	  	Mobilya mob;
        
        cout << "Mobilya Adi (bosluk yerine _): ";
        cin>>mob.ad;
        cout << "Kategori (Masa, Sandalye, Dolap...): ";
        cin>>mob.kategori;
        cout << "Malzeme (Ahsap, Metal, Kumas...): ";
        cin>>mob.malzeme;
        cout << "Renk: ";
        cin>>mob.renk;
        cout << "Birim Fiyati (TL): ";
        cin>>mob.fiyat;
       if (cin.fail() || mob.fiyat < 0)
	   {
       cin.clear();
       cin.ignore(numeric_limits<streamsize>::max(), '\n');
       mobilya.close();
       temp.close();
       remove("temp.txt");
       cout << "Gecersiz giris! Lutfen tekrar deneyiniz.\n";
       system("pause");
        return;
        }
    cout << "Stok Adedi: ";
    cin>>mob.adet;
        if (cin.fail() || mob.adet < 0)
	   {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        mobilya.close();
        temp.close();
        remove("temp.txt");
        cout << "Gecersiz giris! Lutfen tekrar deneyiniz.\n";
        system("pause");
        return;
        }

             temp << kod << " "
                     << mob.ad << " "
                     << mob.kategori << " "
                     << mob.malzeme << " "
                     << mob.renk << " "
                     << mob.fiyat << " "
                     << mob.adet << "\n";
	  
	  
     }
	 else
	 {
	    temp << satir << "\n";
	 }
	}
	mobilya.close();
    temp.close();
    remove("mobilya.txt");
    rename("temp.txt", "mobilya.txt");
    
	if(dogru)
	{
		cout <<"Bu koda sahip urun bulunamadi."<<endl;
		cout <<"\n"<<endl;
	    system("pause");
	} 
	else
	{
	   cout <<"Kayit basariyla guncellendi!"<<endl;	
	   cout <<"\n"<<endl;
	    system("pause");
	}
    
}

void MobilyaSil()
{if (!dosyaBak()) return;
	 string kod,satir;
     bool dogru=true;
	 cout << "Silmek istediginiz mobilyanin kodunu giriniz: ";
	 cin>>kod;

    ifstream mobilya("mobilya.txt");
	ofstream temp("temp.txt");
	
	while(getline(mobilya,satir))
	{ 
	  if(satir.rfind(kod+" ",0)!=-1)
	  {
	  dogru=false;
      }
	  else
	  {
	    temp << satir << "\n";
	  }
	}
	mobilya.close();
    temp.close();
    remove("mobilya.txt");
    rename("temp.txt", "mobilya.txt");

	if(dogru)
	{
		cout <<"Bu koda sahip urun bulunamadi."<<endl;
		cout <<"\n"<<endl;
	    system("pause");
	} 
	else
	{
	   cout <<"Mobilya basariyla silindi!"<<endl;	
	   cout <<"\n"<<endl;
	    system("pause");
	}
}

void MobilyaSat()
{if (!dosyaBak()) return;
	ofstream satisYaz("satislar.txt",ios::app);
	ifstream satisOku("satislar.txt");
	
	
	string kod;
	int count=0;
	bool dogru=false;
	Satis s;
	cout << "Satmak istediginiz mobilyanin kodunu giriniz: ";
	cin >> kod;
	
	ifstream mobilya("mobilya.txt");
	ofstream temp("temp.txt");
	Mobilya mob;
	
	cout << "Kac adet satilacak?: ";
	cin>>s.adet;
	if (cin.fail() || s.adet <= 0)
	{
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		mobilya.close();
		temp.close();
		remove("temp.txt");
		satisOku.close();
		satisYaz.close();
		cout << "Gecersiz adet! Lutfen tekrar deneyiniz.\n";
		system("pause");
		return;
	}
	
	while (mobilya >> mob.kod >> mob.ad >> mob.kategori
               >> mob.malzeme >> mob.renk >> mob.fiyat >> mob.adet)
       {
       	        
	   if(mob.kod == kod)
	   {dogru = true;
	   	if (s.adet > mob.adet) {
            cout << "Yetersiz stok!\n";
            mobilya.close();
            temp.close();
            remove("temp.txt");
            satisOku.close();
            satisYaz.close();
            system("pause");
            return;
        } 
		else
		{   
            mob.adet = mob.adet - s.adet;
            s.satisKod = mob.kod;
            s.satisAd = mob.ad;
            s.satisFiyat = mob.fiyat;
        }
        
	   }temp << mob.kod << " " 
	     << mob.ad << " " 
		 << mob.kategori << " "
         << mob.malzeme << " " 
		 << mob.renk << " "
         << mob.fiyat << " " 
		 << mob.adet << "\n";
	   }
	
	
		 
		 mobilya.close();
         temp.close();

		if(!dogru)
     	{   remove("temp.txt");
            satisOku.close();
            satisYaz.close();
			cout << "Girilen kod hicbir mobilya ile eslesmiyor.\n\n";
			system("pause");
			return;
    	}

         remove("mobilya.txt");
         rename("temp.txt", "mobilya.txt");
	
	while(getline(satisOku, satir))
	{	
		count++;
	}

	s.satisNo="S"+to_string(count+1);

    cout << "Tarih giriniz (YYYY-AA-GG): ";
    cin >> s.tarih;
	satisYaz <<s.satisNo<< " "
            <<s.satisKod<< " "
            <<s.adet<< " "
            <<s.satisAd<< " "
            <<s.satisFiyat<< " "
            <<s.tarih<<endl;
	

    satisOku.close();
    satisYaz.close();
    cout << "Satis basariyla gerceklesti! Toplam: " << (s.adet * s.satisFiyat) << " TL\n\n";
    system("pause");
}

void SatisListe()
{
    ifstream satislar("satislar.txt");
    if(!satislar)
	{
		cout << "Henuz satis kaydi bulunamadi.\n\n";
		system("pause");
		return;
	}
    bool bos=true;
	while(getline(satislar,satir))
	{ 
		bos=false;
		cout <<satir<<endl;
	}
	satislar.close();
	if(bos) cout << "Henuz satis kaydi bulunamadi.\n";
	cout << "\n";
    system("pause");
}

void KasaDurumu()
{ int toplamSatis=0; double toplamKasa=0,bugunkuKasa=0,tutar=0;
  string bugun;
  Satis s;
	cout << "Bugunun tarihini giriniz (YYYY-AA-GG): ";
	cin>>bugun;

    ifstream satislar("satislar.txt");
	while(satislar >> s.satisNo >> s.satisKod >> s.adet >> s.satisAd >> s.satisFiyat >> s.tarih)
	{ 
	    toplamSatis++;
        tutar = s.adet * s.satisFiyat;
        toplamKasa += tutar;
		if(s.tarih==bugun)
		{   
			bugunkuKasa+=tutar;
		}
	}
	satislar.close();
	
	if(toplamSatis==0) cout << "Henuz hicbir satis kaydi bulunamadi.\n";
	else
	{
		cout << "==================================================" << endl;
        cout << "|                  KASA DURUMU                   |" << endl;
        cout << "==================================================" << endl;
        cout << "                                                  " << endl;
        cout << "  Toplam Satis Sayisi   : " << toplamSatis          << endl;
        cout << "  Bugunku Satis Tutari  : " << bugunkuKasa << " TL" << endl;
        cout << "  Toplam Kasa Tutari    : " << toplamKasa << " TL"  << endl;
        cout << "                                                  "  << endl;
        cout << "==================================================" << endl;
	}

	cout << "\n";
    system("pause");
}

void DusukStok()
{if (!dosyaBak()) return;
  Mobilya mob;
  int sayac = 0;
  

    ifstream mobilya("mobilya.txt");
	while(mobilya >> mob.kod >> mob.ad >> mob.kategori
               >> mob.malzeme >> mob.renk >> mob.fiyat >> mob.adet)
	{ 
		if(mob.adet<5)
		{   
		   sayac++;
         cout << mob.kod << " " << mob.ad << " " << mob.kategori << " "
             << mob.malzeme << " " << mob.renk << " " << mob.fiyat << " TL "
             << "Stok: " << mob.adet << endl;
		}
	}
	mobilya.close();
	if (sayac == 0)
    cout << "Dusuk stoklu urun bulunamadi.\n";
	cout << "\n";
    system("pause");
}

bool dosyaBak()
{
	ifstream mobilya("mobilya.txt");
	if(!mobilya)
	{ 
	cout <<"Dosya bulunamadi"<<endl;
	cout <<"\n"<<endl;
	system("pause");
	return false;
	}
	
	bool bos=true;
	while(getline(mobilya,satir))
	{   
	   bos=false;
	}
	mobilya.close();
	
	if(bos){
        cout << "Dosya bos.\n\n";
        system("pause");
        return false;
    }
	else return true;
}
