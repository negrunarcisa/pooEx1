#define _CRT_SECURE_NO_WARNINGS
#include <iostream>

using namespace std;

class CameraHotel {
	string numarCamera;
	int nrFacilitati;
	string* facilitatiCamera;
	float pretPeNoapte;

public:
	CameraHotel() {
		this->numarCamera = "-";
		this->nrFacilitati = 0;
		this->facilitatiCamera = nullptr;
		this->pretPeNoapte = 0;
	}
	CameraHotel(string _numarCamera, int _nrFacilitati, float _pretPeNoapte) {
		this->numarCamera = _numarCamera;
		if (_nrFacilitati > 0) {
			this->nrFacilitati = _nrFacilitati;
		}
		else {
			this->nrFacilitati = 0;
		}
		this->facilitatiCamera = nullptr;
		this->pretPeNoapte = _pretPeNoapte;
	}
	CameraHotel(string _numarCamera, int _nrFacilitati, string* _facilitatiCamera, float _pretPeNoapte) {
		this->numarCamera = _numarCamera;
		if (_nrFacilitati > 0) {
			this->nrFacilitati = _nrFacilitati;
			this->facilitatiCamera = new string[_nrFacilitati];
			for (int i = 0;i < _nrFacilitati;i++) {
				this->facilitatiCamera[i] = _facilitatiCamera[i];
			}
		}
		else {
			this->nrFacilitati = 0;
			this->facilitatiCamera = nullptr;
		}
		this->pretPeNoapte = _pretPeNoapte;
	}
	CameraHotel(const CameraHotel& c) {
		this->numarCamera = c.numarCamera;
		if (c.nrFacilitati > 0 && c.facilitatiCamera!=nullptr) {
			this->nrFacilitati = c.nrFacilitati;
			this->facilitatiCamera = new string[c.nrFacilitati];
			for (int i = 0;i < c.nrFacilitati;i++) {
				this->facilitatiCamera[i] = c.facilitatiCamera[i];
			}
		}
		else {
			this->nrFacilitati = 0;
			this->facilitatiCamera = nullptr;
		}
		this->pretPeNoapte = c.pretPeNoapte;
	}
	CameraHotel& operator=(const CameraHotel& c) {
		if (this != &c) {
			this->numarCamera = c.numarCamera;
			if (this->facilitatiCamera != nullptr) {
				delete[] this->facilitatiCamera;
				this->facilitatiCamera = nullptr;
			}
			if (c.nrFacilitati > 0 && c.facilitatiCamera!=nullptr) {
				this->nrFacilitati = c.nrFacilitati;
				this->facilitatiCamera = new string[c.nrFacilitati];
				for (int i = 0;i < c.nrFacilitati;i++) {
					this->facilitatiCamera[i] = c.facilitatiCamera[i];
				}
			}
			else {
				this->nrFacilitati = 0;
				this->facilitatiCamera = nullptr;
			}
			this->pretPeNoapte = c.pretPeNoapte;
		}
		return *this;
	}
	
	~CameraHotel() {
		if (this->facilitatiCamera != nullptr) {
			delete[] this->facilitatiCamera;
			this->facilitatiCamera = nullptr;
		}
	}

	int getNumarFacilitati() {
		return this->nrFacilitati;
	}

	void setNumarCamera(string nou) {
		this->numarCamera = nou;
	}

	string operator[](int index) {
		if (index > 0 && index < this->nrFacilitati) {
			return this->facilitatiCamera[index];
		}
		else {
			throw exception("Index invalid!");
		}
	}


	explicit operator double() {
		return this->pretPeNoapte;
	}


	float getPretPeFacilitate() {
		float pret = 0;
		pret = this->pretPeNoapte / this->nrFacilitati;

		return pret;
	}

	bool operator!() {
		if (!this->nrFacilitati) {
			return true;
		}
		else {
			return false;
		}
	}

	CameraHotel& operator~() {
		this->nrFacilitati = 0;
		return *this;
	}

	bool operator()(float pretDeComparat) {
		if (pretDeComparat == this->pretPeNoapte) {
			return true;
		}
		else
		{
			return false;
		}
	}

	friend ostream& operator<<(ostream& out, const CameraHotel& c);
};
ostream& operator<<(ostream& out, const CameraHotel& c) {
	out << "\nNumar camera: " << c.numarCamera;
	out << "\nNr facilitati: " << c.nrFacilitati;
	out << "\nFacilitati: ";
	for (int i = 0;i < c.nrFacilitati;i++) {
		out << c.facilitatiCamera[i] << "   ";
	}
	out << "\nPret pe noapte: " << c.pretPeNoapte << " lei" << endl;

	return out;
}
//has a
class Menajere {
	string nume;
	int nrDeCamere;
	CameraHotel* camere;
public:
	Menajere() {
		this->nume = "-";
		this->nrDeCamere = 0;
		this->camere = NULL;
	}

	Menajere(string _nume, int _nrDeCamere, CameraHotel* _camere) {
		this->nume = _nume;
		this->nrDeCamere = _nrDeCamere;
		this->camere = new CameraHotel[_nrDeCamere];
		for (int i = 0;i < _nrDeCamere;i++) {
			this->camere[i] = _camere[i];
		}
	}

	Menajere(const Menajere& m) {
		this->nume = m.nume;
		this->nrDeCamere = m.nrDeCamere;
		this->camere = new CameraHotel[m.nrDeCamere];
		for (int i = 0;i < m.nrDeCamere;i++) {
			this->camere[i] = m.camere[i];
		}
	}
	Menajere& operator=(const Menajere& m) {
		if (this != &m) {
			this->nume = m.nume;
			this->nrDeCamere = m.nrDeCamere;
			if (this->camere != NULL) {
				delete[] this->camere;
				this->camere = NULL;
			}
			this->camere = new CameraHotel[m.nrDeCamere];
			for (int i = 0;i < m.nrDeCamere;i++) {
				this->camere[i] = m.camere[i];
			}
		}
		return *this;
	}
	~Menajere() {
		if (this->camere != NULL) {
			delete[] this->camere;
			this->camere = NULL;
		}
	}
	friend ostream& operator<<(ostream& out, const Menajere& m);
};
ostream& operator<<(ostream& out, const Menajere& m) {
	out << "\nNume menajera: " << m.nume;
	out << "\nNumar de camere: " << m.nrDeCamere;
	out << "\nCamere: ";
	for (int i = 0;i < m.nrDeCamere;i++) {
		out << m.camere[i] << " ";
	}
	out << endl;

	return out;
}
int main()
{

	CameraHotel c1;
	//cout << c1;

	string v[] = { "aer conditionat","Wi-Fi" };
	CameraHotel c2("3", 2, v, 350);
	string y[] = { "aer conditionat","Wi - Fi","room - service" };
	CameraHotel c3("4", 3, y, 500);
	cout << c2 << endl << c3 << endl;

	double x = (double)c2;
	cout << x;

	if (!c3) {
		cout << "\nCamera nu are facilitati!" << endl;
	}
	else {
		cout << "\nCamera are facilitati!" << endl;
	}

	//cout << c2;

	//cout << c2.getNumarFacilitati() << endl;
	//c2.setNumarCamera("7A");
	//cout << c2;

	//cout << endl;
	//cout << "Pe pozitia 1 se afla: " << c2[1];
	try {
		cout << c2[4];
	}
	catch(exception ex){
		cout << ex.what() << endl;

	}

	//cout << "\n"<<c2.getPretPeFacilitate();

	Menajere m1;
	//cout << m1;

	Menajere m2("Marcela", 2, new CameraHotel[2]{ c2,c3 });
	cout << m2;


	m1 = m2;
	//cout << m1;

	//cout<< ~c3;

	cout << c3(500);

	return 0;
}