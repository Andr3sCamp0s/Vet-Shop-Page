//Version final proyecto 1
//Andres Campos Montero 2025069367
//Isaac Van der Bom Lopez 2025072256

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <iomanip>
#include <algorithm>

using namespace std;


int convertirAno(int ano) {
	if (ano < 100) {
		if (ano >= 50) return 1900 + ano;
		else return 2000 + ano;
	}
	return ano;
}

bool fechaMayor(int d1, int m1, int a1, int d2, int m2, int a2) {
	if (d1 < 1 || d1 > 31 || d2 < 1 || d2 > 31) return false;
	if (m1 < 1 || m1 > 12 || m2 < 1 || m2 > 12) return false;
	a1 = convertirAno(a1);
	a2 = convertirAno(a2);
	if (a1 > a2) return true;
	if (a1 < a2) return false;
	if (m1 > m2) return true;
	if (m1 < m2) return false;
	if (d1 > d2) return true;
	return false;
}


static void writeSimplePDF(const std::string& filename,
	const std::string& header,
	const std::vector<std::string>& lines,
	int fontSize = 11,
	int lineHeight = 14,
	int left = 50,
	int top = 760)
{
	std::ostringstream content;
	content << "BT\n"
		<< "/F1 " << fontSize << " Tf\n"
		<< left << " " << top << " Td\n"
		<< header << "\n"
		<< "ET\n";

	auto pdfEscape = [](const std::string& s) {
		std::string r = "(";
		for (char c : s) {
			if (c == '(' || c == ')' || c == '\\') r.push_back('\\');
			//reemplazar no imprimibles por espacio
			r.push_back((c >= 32 && c <= 126) ? c : ' ');
		}
		r += ")";
		return r;
		};

	std::ostringstream ts;
	ts << "BT\n/F1 " << fontSize << " Tf\n" << left << " " << top << " Td\n"
		<< lineHeight << " TL\n"
		<< pdfEscape(header) << " Tj\n";
	for (const auto& ln : lines) ts << "T*\n" << pdfEscape(ln) << " Tj\n";
	ts << "ET\n";

	std::string stream = ts.str();
	std::ostringstream pdf;
	pdf << "%PDF-1.4\n";

	long xref1 = pdf.tellp();
	pdf << "1 0 obj\n<< /Type /Catalog /Pages 2 0 R >>\nendobj\n";
	long xref2 = pdf.tellp();
	pdf << "2 0 obj\n<< /Type /Pages /Kids [3 0 R] /Count 1 >>\nendobj\n";
	long xref3 = pdf.tellp();
	pdf << "3 0 obj\n<< /Type /Page /Parent 2 0 R /MediaBox [0 0 612 792] "
		"/Resources << /Font << /F1 4 0 R >> >> /Contents 5 0 R >>\nendobj\n";
	long xref4 = pdf.tellp();
	pdf << "4 0 obj\n<< /Type /Font /Subtype /Type1 /BaseFont /Helvetica >>\nendobj\n";
	long xref5 = pdf.tellp();
	pdf << "5 0 obj\n<< /Length " << stream.size() << " >>\nstream\n"
		<< stream << "endstream\nendobj\n";

	long xrefStart = pdf.tellp();
	pdf << "xref\n0 6\n"
		<< "0000000000 65535 f \n";

	auto pad = [](long v) {
		std::ostringstream s; s << std::setw(10) << std::setfill('0') << v; return s.str();
		};
	pdf << pad(xref1) << " 00000 n \n"
		<< pad(xref2) << " 00000 n \n"
		<< pad(xref3) << " 00000 n \n"
		<< pad(xref4) << " 00000 n \n"
		<< pad(xref5) << " 00000 n \n";

	pdf << "trailer\n<< /Size 6 /Root 1 0 R >>\nstartxref\n" << xrefStart << "\n%%EOF";

	std::ofstream out(filename, std::ios::binary);
	out << pdf.str();
	out.close();
}


//Clase Ciudad
class ciudad {

public:
	ciudad(int c1, int c2, string n) {
		CodP = c1;
		CodC = c2;
		Nom = n;
		Sig = NULL;
		Ant = NULL;
	}

	ciudad(int c1, int c2, string n, ciudad* sigC, ciudad* antC) {
		CodP = c1;
		CodC = c2;
		Nom = n;
		Sig = sigC;
		Ant = antC;
	}

public:
	int CodP;
	int CodC;
	string Nom;
	ciudad* Sig;
	ciudad* Ant;

};
typedef ciudad* pciudad;


//Clase Pais
class pais {

public:
	pais(int c, string n) {
		Cod = c;
		Nom = n;
		siguiente = NULL;
		ciud = NULL;
	}

	pais(int c, string n, pais* sigpais) {
		Cod = c;
		Nom = n;
		siguiente = sigpais;
		ciud = NULL;
	}

public:
	int Cod;
	string Nom;
	pais* siguiente;
	ciudad* ciud;

	friend class listaSimple;

};
typedef pais* ppais;


//Clase lista simpple
class listaSimple {

public:
	listaSimple() { primero = NULL; }

	void InsertarFinal(int c, string n) {
		if (primero == NULL)
			primero = new pais(c, n);
		else {
			ppais aux = primero;
			while (aux->siguiente != NULL)
				aux = aux->siguiente;
			aux->siguiente = new pais(c, n);
		}
	}

public:
	pais* primero;
};


//Clase cliente
class cliente {

public:
	cliente(int c, string n, string di, int cp, int cc, string t, int d, int s) {
		ID = c;
		Nom = n;
		Dir = di;
		CodP = cp;
		CodC = cc;
		Tel = t;
		Desc = d;
		Saldo = s;
		Sig = NULL;
		Ant = NULL;
	}

	cliente(int c, string n, string di, int cp, int cc, string t, int d, int s, cliente* si, cliente* an) {
		ID = c;
		Nom = n;
		Dir = di;
		CodP = cp;
		CodC = cc;
		Tel = t;
		Desc = d;
		Saldo = s;
		Sig = si;
		Ant = an;
	}

public:
	int ID;
	string Nom;
	string Dir;
	int CodP;
	int CodC;
	string Tel;
	int Desc;
	int Saldo;
	cliente* Sig;
	cliente* Ant;
};
typedef cliente* pcliente;

//Clase nodo apoyo
class NA {

public:
	NA(int v) {
		valor = v;
		sig = NULL;
	}

public:
	int valor;
	pcliente sig;
};



//Clase Medicacion
class medicacion {

public:
	medicacion(int cm, int cc, int cv, int cp, int cu, int ca, int ct) {
		CodMa = cm;
		CodCi = cc;
		CodVet = cv;
		CodPro = cp;
		CostoU = cu;
		Cant = ca;
		CostoT = ct;
		Sig = NULL;
		Ant = NULL;
	}

	medicacion(int cm, int cc, int cv, int cp, int cu, int ca, int ct, medicacion* si, medicacion* an) {
		CodMa = cm;
		CodCi = cc;
		CodVet = cv;
		CodPro = cp;
		CostoU = cu;
		Cant = ca;
		CostoT = ct;
		Sig = si;
		Ant = an;
	}

public:
	int CodMa;
	int CodCi;
	int CodVet;
	int CodPro;
	int CostoU;
	int Cant;
	int CostoT;
	medicacion* Sig;
	medicacion* Ant;
};
typedef medicacion* pmedicacion;

//Clase Cita
class cita {

public:
	cita(int cc, int cm, int cv, int dc, int mc, int ac, int tf, int fp) {
		CodCita = cc;
		CodMa = cm;
		CodVet = cv;
		DC = dc;
		MC = mc;
		AC = ac;
		TotalFac = tf;
		ForPago = fp;
		Sig = NULL;
		Ant = NULL;
		Medi = NULL;
	}

	cita(int cc, int cm, int cv, int dc, int mc, int ac, int tf, int fp, cita* si, cita* an) {
		CodCita = cc;
		CodMa = cm;
		CodVet = cv;
		DC = dc;
		MC = mc;
		AC = ac;
		TotalFac = tf;
		ForPago = fp;
		Sig = si;
		Ant = an;
		Medi = NULL;
	}

public:
	int CodCita;
	int CodMa;
	int CodVet;
	int DC;
	int MC;
	int AC;
	int TotalFac;
	int ForPago;
	cita* Sig;
	cita* Ant;
	medicacion* Medi;
};
typedef cita* pcita;



//Clase mascota
class mascota {

public:
	mascota(int c, int m, string n, string e, string r, int dn, int mn, int an, string sx, string col, int cas, int dc, int mc, int ac) {
		Cliente = c;
		Mascota = m;
		Nombre = n;
		Especie = e;
		Raza = r;
		DiaNa = dn;
		MesNa = mn;
		AnoNa = an;
		Sexo = sx;
		Color = col;
		Castrado = cas;
		DiaCi = dc;
		MesCi = mc;
		AnoCi = ac;
		Sig = NULL;
		Ant = NULL;
		Cita = NULL;
	}

	mascota(int c, int m, string n, string e, string r, int dn, int mn, int an, string sx, string col, int cas, int dc, int mc, int ac, mascota* si, mascota* ant) {
		Cliente = c;
		Mascota = m;
		Nombre = n;
		Especie = e;
		Raza = r;
		DiaNa = dn;
		MesNa = mn;
		AnoNa = an;
		Sexo = sx;
		Color = col;
		Castrado = cas;
		DiaCi = dc;
		MesCi = mc;
		AnoCi = ac;
		Sig = si;
		Ant = ant;
		Cita = NULL;
	}

public:
	int Cliente;
	int Mascota;
	string Nombre;
	string Especie;
	string Raza;
	int DiaNa;
	int MesNa;
	int AnoNa;
	string Sexo;
	string Color;
	int Castrado;
	int DiaCi;
	int MesCi;
	int AnoCi;
	mascota* Sig;
	mascota* Ant;
	cita* Cita;

	friend class listaDCM;
};
typedef mascota* pmascota;


//Clase lista doble circular mascotas
class listaDCM {
public:
	listaDCM() { primero = NULL; }

	void InsertarFinal(int c, int m, string n, string e, string r, int dn, int mn, int an, string sx, string col, int cas, int dc, int mc, int ac) {
		pmascota nuevo = new mascota(c, m, n, e, r, dn, mn, an, sx, col, cas, dc, mc, ac);

		if (primero == NULL) {
			nuevo->Sig = nuevo;
			nuevo->Ant = nuevo;
			primero = nuevo;
		}
		else {
			pmascota ultimo = primero->Ant;
			ultimo->Sig = nuevo;
			nuevo->Ant = ultimo;
			nuevo->Sig = primero;
			primero->Ant = nuevo;
		}
	}

public:
	pmascota primero;
};


//Clase veterinario
class veterinario {

public:
	veterinario(int c, string n, string t) {
		Cod = c;
		Nom = n;
		Tel = t;
		Sig = NULL;
	}

public:
	int Cod;
	string Nom;
	string Tel;
	veterinario* Sig;
};
typedef veterinario* pveterinario;


//Clase listaSimple veterinario
class listaSimpleVet {

public:
	listaSimpleVet() { primero = NULL; }

	void InsertarFinal(int c, string n, string t) {
		if (primero == NULL)
			primero = new veterinario(c, n, t);
		else {
			pveterinario aux = primero;
			while (aux->Sig != NULL)
				aux = aux->Sig;
			aux->Sig = new veterinario(c, n, t);
		}
	}

public:
	veterinario* primero;
};


//Clase productos
class producto {

public:
	producto(int c, string n, string ca, int p, int s) {
		Cod = c;
		Nom = n;
		Cat = ca;
		Precio = p;
		Stock = s;
		Sig = NULL;
		Ant = NULL;
	}

public:
	int Cod;
	string Nom;
	string Cat;
	int Precio;
	int Stock;
	producto* Sig;
	producto* Ant;
};
typedef producto* pproducto;


//Clase listaDoble productos
class listaDP {

public:
	listaDP() { primero = NULL; }

	void InsertarFinal(int c, string n, string ca, int p, int s) {
		if (primero == NULL) {
			primero = new producto(c, n, ca, p, s);
			primero->Ant = NULL;
		}
		else {
			pproducto nuevo = new producto(c, n, ca, p, s);
			pproducto aux = primero;
			while (aux->Sig != NULL) {
				aux = aux->Sig;
			}
			aux->Sig = nuevo;
			nuevo->Ant = aux;
		}
	}


public:
	pproducto primero;
};


void VerTodo(NA* ListaClientes[], int Tam_Tabla,
	listaSimple& ListaPaises,
	listaSimpleVet& ListaVeterinarios,
	listaDCM& ListaMascotas,
	listaDP& ListaProductos) {

	cout << "\n===== PAISES Y CIUDADES =====\n";
	ppais ver = ListaPaises.primero;
	if (ver == NULL) {
		cout << "No hay paises cargados.\n";
	}
	else {
		while (ver != NULL) {
			cout << "Pais: " << ver->Cod << " - " << ver->Nom << '\n';
			pciudad verc = ver->ciud;
			if (verc == NULL) {
				cout << "  (Sin ciudades)\n";
			}
			else {
				while (verc != NULL) {
					cout << "  Ciudad: " << verc->CodC << " - " << verc->Nom << '\n';
					verc = verc->Sig;
				}
			}
			ver = ver->siguiente;
		}
	}

	cout << "\n===== CLIENTES =====\n";
	for (int i = 0; i < Tam_Tabla; i++) {
		pcliente aux = ListaClientes[i]->sig;
		while (aux != NULL) {
			cout << "ID: " << aux->ID
				<< " | Nombre: " << aux->Nom
				<< " | Dir: " << aux->Dir
				<< " | Tel: " << aux->Tel
				<< " | CodP: " << aux->CodP
				<< " | CodC: " << aux->CodC
				<< " | Saldo: " << aux->Saldo
				<< endl;
			aux = aux->Sig;
		}
	}

	cout << "\n===== VETERINARIOS =====\n";
	pveterinario vaux = ListaVeterinarios.primero;
	while (vaux != NULL) {
		cout << "Cod: " << vaux->Cod
			<< " | Nombre: " << vaux->Nom
			<< " | Tel: " << vaux->Tel
			<< endl;
		vaux = vaux->Sig;
	}

	cout << "\n===== MASCOTAS (y sus citas/medicaciones) =====\n";
	if (ListaMascotas.primero != NULL) {
		pmascota maux = ListaMascotas.primero;
		do {
			cout << "Cliente: " << maux->Cliente
				<< " | Mascota: " << maux->Mascota
				<< " | Nombre: " << maux->Nombre
				<< " | Especie: " << maux->Especie
				<< " | Raza: " << maux->Raza
				<< " | Nac: " << maux->DiaNa << "/" << maux->MesNa << "/" << maux->AnoNa
				<< " | Sexo: " << maux->Sexo
				<< " | Color: " << maux->Color
				<< " | Castrado: " << maux->Castrado
				<< " | Ult.Cita: " << maux->DiaCi << "/" << maux->MesCi << "/" << maux->AnoCi
				<< endl;

			// Citas
			pcita caux = maux->Cita;
			while (caux != NULL) {
				cout << "   -> Cita: " << caux->CodCita
					<< " | Vet: " << caux->CodVet
					<< " | Fecha: " << caux->DC << "/" << caux->MC << "/" << caux->AC
					<< " | Total: " << caux->TotalFac
					<< " | ForPago: " << caux->ForPago
					<< endl;

				// Medicaciones para la cita
				pmedicacion me = caux->Medi;
				while (me != NULL) {
					cout << "       Medicacion -> Prod: " << me->CodPro
						<< " | Cant: " << me->Cant
						<< " | PU: " << me->CostoU
						<< " | PT: " << me->CostoT
						<< " | Veterinario a cargo: " << me->CodVet
						<< endl;
					me = me->Sig;
				}

				caux = caux->Sig;
			}

			maux = maux->Sig;
		} while (maux != ListaMascotas.primero);
	}
	else {
		cout << "(No hay mascotas cargadas)\n";
	}

	cout << "\n===== PRODUCTOS =====\n";
	pproducto praux = ListaProductos.primero;
	while (praux != NULL) {
		cout << "Cod: " << praux->Cod
			<< " | Nombre: " << praux->Nom
			<< " | Categoria: " << praux->Cat
			<< " | Precio: " << praux->Precio
			<< " | Stock: " << praux->Stock
			<< endl;
		praux = praux->Sig;
	}

	cout << "\n===== FIN DE LISTADO =====\n";
}

//Funcion de selecion de tipo de insercion
void Insertar(listaSimple& ListaPaises, int Tam_Tabla, NA* ListaClientes[], listaSimpleVet& ListaVeterinarios, listaDCM& ListaMascotas, listaDP& ListaProductos) {
	int OpcionInsertar = 0;
	cout << "-------------------------------" << endl;
	cout << "-----------Insertar.-----------" << endl;
	cout << "-----¿Que quiere insertar?-----" << endl;
	cout << "-------------------------------" << endl;
	cout << "1. Pais" << endl;
	cout << "2. Ciudad" << endl;
	cout << "3. Cliente" << endl;
	cout << "4. Mascota" << endl;
	cout << "5. Visita" << endl;
	cout << "6. Producto" << endl;
	cout << "7. Medicacion" << endl;
	cout << "8. Veterinario" << endl;
	cout << "0. Atras" << endl;
	cout << "-------------------------------" << endl;
	cout << "Digite la opcion: "; cin >> OpcionInsertar;
	if (OpcionInsertar == 1) {
		cout << "-------------------------------" << endl;
		int codigo = 0;
		string nombre;
		cout << "Insertar pais------------------" << endl;
		cout << endl;
		cout << "Inserte el codigo del pais: "; cin >> codigo;
		cout << "Inserte el nombre del pais: ";
		getline(cin >> ws, nombre); cout << endl;
		bool repetido = false;
		ppais aux = ListaPaises.primero;
		while (aux != NULL) {
			if (aux->Cod == codigo) {
				repetido = 1;
				aux = aux->siguiente;
			}
			else {
				aux = aux->siguiente;
			}
		}
		if (repetido == false) {
			ListaPaises.InsertarFinal(codigo, nombre);
			cout << "----Correctamente insertado----" << endl;
		}
		else {
			cout << "------No se pudo insertar------" << endl;
			cout << endl;
		}
		repetido = 0;

	}
	else if (OpcionInsertar == 2) {
		cout << "-------------------------------" << endl;
		bool seInserto = false;
		string nombre;
		int codigo = 0;
		int codigoCiu = 0;
		ppais aux = ListaPaises.primero;
		cout << "Insertar Ciudad----------------" << endl;
		cout << endl;
		cout << "Inserte el codigo del pais: "; cin >> codigo;
		cout << "Inserte el codigo de la ciudad: "; cin >> codigoCiu;
		cout << "Inserte el nombre de la ciudad: "; getline(cin >> ws, nombre); cout << endl;
		while (aux != NULL) {
			int repetido = 0;
			if (aux->Cod == codigo) {
				if (aux->ciud == NULL) {
					aux->ciud = new ciudad(codigo, codigoCiu, nombre);
					seInserto = true;
					break;
				}
				else {
					pciudad auxc = aux->ciud;
					while (auxc != NULL) {
						if (auxc->CodC == codigoCiu) {
							repetido = 1;
						}
						auxc = auxc->Sig;
					}
					if (repetido == 0) {
						auxc = aux->ciud;
						while (auxc->Sig != NULL) {
							auxc = auxc->Sig;
						}
						auxc->Sig = new ciudad(codigo, codigoCiu, nombre, NULL, auxc);
						seInserto = true;
					}
				}
			}
			aux = aux->siguiente;
		}
		if (seInserto == true) cout << "----Correctamente insertado----" << endl; else cout << "------No se pudo insertar------" << endl;
	}
	else if (OpcionInsertar == 3) {
		bool seInserto = false;
		cout << "-------------------------------" << endl;
		string nombre, direccion, Telefono;
		long int iden = 0;
		int codigoP = 0;
		int codigoC = 0;
		int Desc = 0;
		int Saldo = 0;
		cout << "Insertar Cliente---------------" << endl;
		cout << endl;
		cout << "Inserte la cedula: "; cin >> iden;
		cout << "Inserte el nombre: "; getline(cin >> ws, nombre);
		cout << "Inserte la direccion: "; getline(cin >> ws, direccion);
		cout << "Inserte el codigo del pais: "; cin >> codigoP;
		cout << "Inserte el codigo de la ciudad: "; cin >> codigoC;
		cout << "Inserte el telefono: "; getline(cin >> ws, Telefono);
		cout << "Inserte el descuento: "; cin >> Desc;
		cout << "Inserte el saldo: "; cin >> Saldo; cout << endl;
		ppais aux = ListaPaises.primero;
		bool CB = false;
		bool CR = false;
		while (aux != NULL) {
			if (aux->Cod == codigoP) {
				pciudad auxc = aux->ciud;
				aux = NULL;
				while (auxc != NULL) {
					if (auxc->CodC == codigoC) {
						CB = true;
						auxc = NULL;
					}
					else {
						auxc = auxc->Sig;
					}
				}
			}
			else {
				aux = aux->siguiente;
			}
		}
		if (CB) {
			pcliente ultimo = NULL;
			pcliente auxcl = ListaClientes[iden % Tam_Tabla]->sig;
			if (auxcl == NULL) {
				ListaClientes[iden % Tam_Tabla]->sig = new cliente(iden, nombre, direccion, codigoP, codigoC, Telefono, Desc, Saldo, NULL, NULL);
				seInserto = true;
			}
			else {
				while (auxcl != NULL) {
					if (auxcl->ID == iden) {
						CR = true;
						break;
					}
					else {
						ultimo = auxcl;
						auxcl = auxcl->Sig;
					}
				}
				if (!CR) {
					ultimo->Sig = new cliente(iden, nombre, direccion, codigoP, codigoC, Telefono, Desc, Saldo, NULL, ultimo);
					seInserto = true;
				}
			}
		}
		if (seInserto == true) cout << "----Correctamente insertado----" << endl; else cout << "------No se pudo insertar------" << endl;
	}
	else if (OpcionInsertar == 4) {
		bool seInserto = false;
		cout << "-------------------------------" << endl;
		string nombre, especie, raza, Sexo, Color, CastradoStr, DCStr, MCStr, ACStr;
		int Cliente = 0;
		int Mascota = 0;
		int DN = 0;
		int MN = 0;
		int AN = 0;
		int Castrado = 0;
		int DC = 0;
		int MC = 0;
		int AC = 0;
		cout << "Insertar Mascota---------------" << endl;
		cout << endl;
		cout << "Inserte la cedula del cliente: "; cin >> Cliente;
		cout << "Inserte la id de la mascota: "; cin >> Mascota;
		cout << "Inserte el nombre: "; getline(cin >> ws, nombre);
		cout << "Inserte la especie: "; cin >> especie;
		cout << "Inserte la raza: "; getline(cin >> ws, raza);
		cout << "Inserte la fecha de nacimiento Dia (Enter) Mes (Enter) Año (Enter): "; cin >> DN; cin >> MN; cin >> AN;
		cout << "Inserte el sexo del animal: "; cin >> Sexo;
		cout << "Inserte el color del animal: "; getline(cin >> ws, Color);
		cout << "Inserte si esta castrado (1 para si 0 para no): "; cin >> Castrado;
		cout << "Inserte la de la ultima cita Dia (Enter) Mes (Enter) Año (Enter): "; cin >> DC; cin >> MC; cin >> AC; cout << endl;
		int idx = Cliente % Tam_Tabla;
		bool CB = false;
		bool CR = false;
		pcliente auxcl = ListaClientes[idx]->sig;
		while (auxcl != NULL) {
			if (auxcl->ID == Cliente) {
				CB = true;
				auxcl = NULL;
			}
			else {
				auxcl = auxcl->Sig;
			}
		}
		if (ListaMascotas.primero != NULL) {
			pmascota auxm = ListaMascotas.primero;
			do {
				if (auxm->Mascota == Mascota) {
					CR = true;
					break;
				}
				auxm = auxm->Sig;
			} while (auxm != ListaMascotas.primero);
		}
		if (CB && !CR) {
			if (fechaMayor(DC, MC, AC, DN, MN, AN)) {
				ListaMascotas.InsertarFinal(Cliente, Mascota, nombre, especie, raza, DN, MN, AN, Sexo, Color, Castrado, DC, MC, AC);
				seInserto = true;
				CB = false;
				CR = false;

			}
		}
		if (seInserto == true) cout << "----Correctamente insertado----" << endl; else cout << "------No se pudo insertar------" << endl;
	}
	else if (OpcionInsertar == 5) { // visita
		bool seInserto = false;
		cout << "-------------------------------" << endl;
		int Cita = 0, Mascota = 0, Veterinario = 0;
		int DC = 0, MC = 0, AC = 0;
		int Total = 0, FP = 0;
		cout << "Insertar Visita----------------" << endl;
		cout << endl;
		cout << "Inserte el codigo de la cita: "; cin >> Cita;
		cout << "Inserte la id de la mascota: "; cin >> Mascota;
		cout << "Inserte el codigo del veterinario: "; cin >> Veterinario;
		cout << "Inserte la fecha de la cita Dia (Enter) Mes (Enter) Año (Enter): "; cin >> DC; cin >> MC; cin >> AC;
		cout << "Inserte el total de la factura: "; cin >> Total;
		cout << "Inserte la forma de pago (1 = Efectivo, 2 = Tarjeta, 3 = Transferencia / SINPE, 4 = Cheque): "; cin >> FP; cout << endl;

		bool VB = false, MB = false, CR = false;

		// Verificar que el veterinario exista
		pveterinario auxv = ListaVeterinarios.primero;
		while (auxv != NULL) {
			if (auxv->Cod == Veterinario) { VB = true; break; }
			auxv = auxv->Sig;
		}

		// Buscar la mascota y validar fecha (cita > fecha clinica almacenada en mascota)
		pmascota auxmb = NULL;
		if (ListaMascotas.primero != NULL) {
			pmascota auxm = ListaMascotas.primero;
			do {
				if (auxm->Mascota == Mascota) {
					bool sinHistorial = (auxm->DiaCi == 0 && auxm->MesCi == 0 && auxm->AnoCi == 0);
					if (sinHistorial || fechaMayor(DC, MC, AC, auxm->DiaCi, auxm->MesCi, auxm->AnoCi)) {
						auxmb = auxm; MB = true; break;
					}
				}
				auxm = auxm->Sig;
			} while (auxm != ListaMascotas.primero);
		}

		if (MB && VB && auxmb != NULL) {
			if (auxmb->Cita == NULL) {
				auxmb->Cita = new cita(Cita, Mascota, Veterinario, DC, MC, AC, Total, FP, NULL, NULL);
				auxmb->DiaCi = DC;
				auxmb->MesCi = MC;
				auxmb->AnoCi = AC;
				seInserto = true;
			}
			else {
				pcita auxc = auxmb->Cita;
				pcita ultimoci = NULL;
				while (auxc != NULL) {
					if (auxc->CodCita == Cita) { CR = true; break; }
					ultimoci = auxc;
					auxc = auxc->Sig;
				}
				if (!CR) {
					if (ultimoci == NULL) {
						auxmb->Cita = new cita(Cita, Mascota, Veterinario, DC, MC, AC, Total, FP, NULL, NULL);
						auxmb->DiaCi = DC;
						auxmb->MesCi = MC;
						auxmb->AnoCi = AC;
						seInserto = true;
					}
					else {
						ultimoci->Sig = new cita(Cita, Mascota, Veterinario, DC, MC, AC, Total, FP, NULL, ultimoci);
						auxmb->DiaCi = DC;
						auxmb->MesCi = MC;
						auxmb->AnoCi = AC;
						seInserto = true;
					}
				}
			}
		}

		if (seInserto == true) cout << "----Correctamente insertado----" << endl;
		else cout << "------No se pudo insertar------" << endl;
	}
	else if (OpcionInsertar == 6) { // producto
		bool seInserto = false;
		cout << "-------------------------------" << endl;
		int Codigo = 0, Precio = 0, Stock = 0;
		string Nombre, Categoria;
		cout << "Insertar Producto--------------" << endl;
		cout << endl;
		cout << "Inserte el codigo del producto: "; cin >> Codigo;
		cout << "Inserte el nombre del producto: "; getline(cin >> ws, Nombre);
		cout << "Inserte la categoria del producto: "; cin >> Categoria;
		cout << "Inserte el precio: "; cin >> Precio;
		cout << "Inserte el stock: "; cin >> Stock; cout << endl;

		bool CR = false;
		pproducto auxp = ListaProductos.primero;
		while (auxp != NULL) {
			if (auxp->Cod == Codigo) { CR = true; break; }
			auxp = auxp->Sig;
		}
		if (!CR) {
			ListaProductos.InsertarFinal(Codigo, Nombre, Categoria, Precio, Stock);
			seInserto = true;
		}

		if (seInserto == true) cout << "----Correctamente insertado----" << endl;
		else cout << "------No se pudo insertar------" << endl;
	}
	else if (OpcionInsertar == 7) { // medicacion
		bool seInserto = false;
		cout << "-------------------------------" << endl;
		int Mascota = 0, Cita = 0, Veterinario = 0, Producto = 0;
		int PrecioU = 0, Cantidad = 0, PrecioT = 0;
		cout << "Insertar Medicacion------------" << endl;
		cout << endl;
		cout << "Inserte la id de la mascota: "; cin >> Mascota;
		cout << "Inserte el codigo de la cita: "; cin >> Cita;
		cout << "Inserte el codigo del veterinario: "; cin >> Veterinario;
		cout << "Inserte el codigo del producto: "; cin >> Producto;
		cout << "Inserte la cantidad: "; cin >> Cantidad;
		bool PB = false; // producto existe
		bool EC = false; // existe cita
		// Validar producto
		pproducto auxp = ListaProductos.primero;
		while (auxp != NULL) {
			if (auxp->Cod == Producto && auxp->Stock >= Cantidad) { PB = true; PrecioU = auxp->Precio; auxp->Stock = auxp->Stock - Cantidad; PrecioT = Cantidad * PrecioU; break; }
			auxp = auxp->Sig;
		}
		// Buscar mascota y su cita
		pmascota auxm = ListaMascotas.primero;
		pcita ultimaci = NULL;
		if (auxm != NULL) {
			pmascota start = auxm;
			do {
				if (auxm->Mascota == Mascota) {
					pcita temp = auxm->Cita;
					while (temp != NULL) {
						if (temp->CodCita == Cita) { ultimaci = temp; EC = true; break; }
						temp = temp->Sig;
					}
					break;
				}
				auxm = auxm->Sig;
			} while (auxm != start);
		}
		if (PB && EC && ultimaci != NULL) {
			bool CR = false;            // producto repetido en la misma cita
			pmedicacion auxme = ultimaci->Medi;
			pmedicacion ultimame = NULL;
			if (auxme == NULL) {
				ultimaci->Medi = new medicacion(Mascota, Cita, Veterinario, Producto, PrecioU, Cantidad, PrecioT, NULL, NULL);
				seInserto = true;
			}
			else {
				pmedicacion temp = auxme;
				while (temp != NULL) {
					if (temp->CodPro == Producto) { CR = true; break; }
					ultimame = temp;
					temp = temp->Sig;
				}
				if (!CR && ultimame != NULL) {
					ultimame->Sig = new medicacion(Mascota, Cita, Veterinario, Producto, PrecioU, Cantidad, PrecioT, NULL, ultimame);
					seInserto = true;
				}
			}
		}

		if (seInserto == true) cout << "----Correctamente insertado----" << endl;
		else cout << "------No se pudo insertar------" << endl;
	}
	else if (OpcionInsertar == 8) { // veterinario
		bool seInserto = false;
		cout << "-------------------------------" << endl;
		int Codigo = 0;
		string Nombre, Telefono;
		cout << "Insertar Veterinario-----------" << endl;
		cout << endl;
		cout << "Inserte el codigo del veterinario: "; cin >> Codigo;
		cout << "Inserte el nombre: "; getline(cin >> ws, Nombre);
		cout << "Inserte el telefono: "; getline(cin >> ws, Telefono); cout << endl;
		bool CR = false;
		pveterinario auxv = ListaVeterinarios.primero;
		while (auxv != NULL) {
			if (auxv->Cod == Codigo) { CR = true; break; }
			auxv = auxv->Sig;
		}
		if (!CR) {
			ListaVeterinarios.InsertarFinal(Codigo, Nombre, Telefono);
			seInserto = true;
		}
		if (seInserto == true) cout << "----Correctamente insertado----" << endl;
		else cout << "------No se pudo insertar------" << endl;
	}
	else if (OpcionInsertar == 0) {
		cout << "-------------------------------" << endl;
		cout << "Atras--------------------------" << endl;
	}
	else {
		cout << "Opcion incorrecta" << endl;
	}

}

void Buscar(listaSimple& ListaPaises, int Tam_Tabla, NA* ListaClientes[], listaSimpleVet& ListaVeterinarios, listaDCM& ListaMascotas, listaDP& ListaProductos) {
	int opcionainsertar = 0;
	cout << "-------------------------------" << endl;
	cout << "------------Buscar.------------" << endl;
	cout << "------¿Que quiere buscar?------" << endl;
	cout << "-------------------------------" << endl;
	cout << "1. Pais" << endl;
	cout << "2. Ciudad" << endl;
	cout << "3. Cliente" << endl;
	cout << "4. Mascota" << endl;
	cout << "5. Visita" << endl;
	cout << "6. Producto" << endl;
	cout << "7. Medicacion" << endl;
	cout << "8. Veterinario" << endl;
	cout << "9. Ver Todo" << endl;
	cout << "0. Atras" << endl;
	cout << "-------------------------------" << endl;
	cout << "Digite la opcion: "; cin >> opcionainsertar;

	if (opcionainsertar == 1) { // Pais
		cout << "-------------------------------" << endl;
		int codigo = 0;
		cout << "Buscar Pais--------------------" << endl << endl;
		cout << "Inserte el codigo del pais: "; cin >> codigo; cout << endl;

		bool found = false;
		ppais aux = ListaPaises.primero;
		while (aux != NULL) {
			if (aux->Cod == codigo) {
				found = true;
				cout << "Pais: " << aux->Cod << " - " << aux->Nom << endl;
				pciudad c = aux->ciud;
				if (c == NULL) cout << "  (Sin ciudades)" << endl;
				while (c != NULL) {
					cout << "  Ciudad: " << c->CodC << " - " << c->Nom << endl;
					c = c->Sig;
				}
				break;
			}
			aux = aux->siguiente;
		}
		if (!found) cout << "------No se encontro------" << endl;
	}
	else if (opcionainsertar == 2) { // Ciudad
		cout << "-------------------------------" << endl;
		int codP = 0, codC = 0;
		cout << "Buscar Ciudad------------------" << endl << endl;
		cout << "Inserte el codigo del pais: "; cin >> codP;
		cout << "Inserte el codigo de la ciudad: "; cin >> codC; cout << endl;

		bool found = false;
		ppais aux = ListaPaises.primero;
		while (aux != NULL) {
			if (aux->Cod == codP) {
				pciudad c = aux->ciud;
				while (c != NULL) {
					if (c->CodC == codC) {
						cout << "Pais: " << aux->Cod << " - " << aux->Nom << endl;
						cout << "Ciudad: " << c->CodC << " - " << c->Nom << endl;
						found = true;
						break;
					}
					c = c->Sig;
				}
				break;
			}
			aux = aux->siguiente;
		}
		if (!found) cout << "------No se encontro------" << endl;
	}
	else if (opcionainsertar == 3) { // Cliente
		cout << "-------------------------------" << endl;
		long int iden = 0;
		cout << "Buscar Cliente-----------------" << endl << endl;
		cout << "Inserte la cedula: "; cin >> iden; cout << endl;

		bool found = false;
		int idx = (iden >= 0 ? iden % Tam_Tabla : ((iden % Tam_Tabla) + Tam_Tabla) % Tam_Tabla);
		pcliente aux = ListaClientes[idx]->sig;
		while (aux != NULL) {
			if (aux->ID == iden) {
				cout << "ID: " << aux->ID
					<< " | Nombre: " << aux->Nom
					<< " | Dir: " << aux->Dir
					<< " | Tel: " << aux->Tel
					<< " | CodP: " << aux->CodP
					<< " | CodC: " << aux->CodC
					<< " | Saldo: " << aux->Saldo
					<< endl;
				found = true;
				break;
			}
			aux = aux->Sig;
		}
		if (!found) cout << "------No se encontro------" << endl;
	}
	else if (opcionainsertar == 4) { // Mascota
		cout << "-------------------------------" << endl;
		int codMasc = 0;
		cout << "Buscar Mascota-----------------" << endl << endl;
		cout << "Inserte la id de la mascota: "; cin >> codMasc; cout << endl;

		bool found = false;
		if (ListaMascotas.primero != NULL) {
			pmascota m = ListaMascotas.primero;
			do {
				if (m->Mascota == codMasc) {
					cout << "Cliente: " << m->Cliente
						<< " | Mascota: " << m->Mascota
						<< " | Nombre: " << m->Nombre
						<< " | Especie: " << m->Especie
						<< " | Raza: " << m->Raza
						<< " | Nac: " << m->DiaNa << "/" << m->MesNa << "/" << m->AnoNa
						<< " | Sexo: " << m->Sexo
						<< " | Color: " << m->Color
						<< " | Castrado: " << m->Castrado
						<< " | Ult.Cita: " << m->DiaCi << "/" << m->MesCi << "/" << m->AnoCi
						<< endl;

					pcita c = m->Cita;
					while (c != NULL) {
						cout << "   -> Cita: " << c->CodCita
							<< " | Vet: " << c->CodVet
							<< " | Fecha: " << c->DC << "/" << c->MC << "/" << c->AC
							<< " | Total: " << c->TotalFac
							<< " | ForPago: " << c->ForPago
							<< endl;
						pmedicacion me = c->Medi;
						while (me != NULL) {
							cout << "       Medicacion -> Prod: " << me->CodPro
								<< " | Cant: " << me->Cant
								<< " | PU: " << me->CostoU
								<< " | PT: " << me->CostoT
								<< endl;
							me = me->Sig;
						}
						c = c->Sig;
					}
					found = true;
					break;
				}
				m = m->Sig;
			} while (m != ListaMascotas.primero);
		}
		if (!found) cout << "------No se encontro------" << endl;
	}
	else if (opcionainsertar == 5) { // Visita
		cout << "-------------------------------" << endl;
		int codMasc = 0, codCita = 0;
		cout << "Buscar Visita------------------" << endl << endl;
		cout << "Inserte la id de la mascota: "; cin >> codMasc;
		cout << "Inserte el codigo de la cita: "; cin >> codCita; cout << endl;

		bool found = false;
		if (ListaMascotas.primero != NULL) {
			pmascota m = ListaMascotas.primero;
			do {
				if (m->Mascota == codMasc) {
					pcita c = m->Cita;
					while (c != NULL) {
						if (c->CodCita == codCita) {
							cout << "Cita: " << c->CodCita
								<< " | Mascota: " << m->Mascota
								<< " | Vet: " << c->CodVet
								<< " | Fecha: " << c->DC << "/" << c->MC << "/" << c->AC
								<< " | Total: " << c->TotalFac
								<< " | ForPago: " << c->ForPago
								<< endl;
							// Medicaciones
							pmedicacion me = c->Medi;
							while (me != NULL) {
								cout << "   Medicacion -> Prod: " << me->CodPro
									<< " | Cant: " << me->Cant
									<< " | PU: " << me->CostoU
									<< " | PT: " << me->CostoT
									<< endl;
								me = me->Sig;
							}
							found = true;
							break;
						}
						c = c->Sig;
					}
					break;
				}
				m = m->Sig;
			} while (m != ListaMascotas.primero);
		}
		if (!found) cout << "------No se encontro------" << endl;
	}
	else if (opcionainsertar == 6) { // Producto
		cout << "-------------------------------" << endl;
		int cod = 0;
		cout << "Buscar Producto----------------" << endl << endl;
		cout << "Inserte el codigo del producto: "; cin >> cod; cout << endl;

		bool found = false;
		pproducto p = ListaProductos.primero;
		while (p != NULL) {
			if (p->Cod == cod) {
				cout << "Cod: " << p->Cod
					<< " | Nombre: " << p->Nom
					<< " | Categoria: " << p->Cat
					<< " | Precio: " << p->Precio
					<< " | Stock: " << p->Stock
					<< endl;
				found = true;
				break;
			}
			p = p->Sig;
		}
		if (!found) cout << "------No se encontro------" << endl;
	}
	else if (opcionainsertar == 7) { // Medicacion
		cout << "-------------------------------" << endl;
		int codMasc = 0, codCita = 0, codProd = 0;
		cout << "Buscar Medicacion--------------" << endl << endl;
		cout << "Inserte la id de la mascota: "; cin >> codMasc;
		cout << "Inserte el codigo de la cita: "; cin >> codCita;
		cout << "Inserte el codigo del producto: "; cin >> codProd; cout << endl;

		bool found = false;
		if (ListaMascotas.primero != NULL) {
			pmascota m = ListaMascotas.primero;
			do {
				if (m->Mascota == codMasc) {
					pcita c = m->Cita;
					while (c != NULL) {
						if (c->CodCita == codCita) {
							pmedicacion me = c->Medi;
							while (me != NULL) {
								if (me->CodPro == codProd) {
									cout << "Medicacion -> Mascota: " << m->Mascota
										<< " | Cita: " << c->CodCita
										<< " | Vet: " << me->CodVet
										<< " | Prod: " << me->CodPro
										<< " | Cant: " << me->Cant
										<< " | PU: " << me->CostoU
										<< " | PT: " << me->CostoT
										<< endl;
									found = true;
									break;
								}
								me = me->Sig;
							}
							break;
						}
						c = c->Sig;
					}
					break;
				}
				m = m->Sig;
			} while (m != ListaMascotas.primero);
		}
		if (!found) cout << "------No se encontro------" << endl;
	}
	else if (opcionainsertar == 8) { // Veterinario
		cout << "-------------------------------" << endl;
		int cod = 0;
		cout << "Buscar Veterinario-------------" << endl << endl;
		cout << "Inserte el codigo del veterinario: "; cin >> cod; cout << endl;

		bool found = false;
		pveterinario v = ListaVeterinarios.primero;
		while (v != NULL) {
			if (v->Cod == cod) {
				cout << "Cod: " << v->Cod
					<< " | Nombre: " << v->Nom
					<< " | Tel: " << v->Tel
					<< endl;
				found = true;
				break;
			}
			v = v->Sig;
		}
		if (!found) cout << "------No se encontro------" << endl;
	}
	else if (opcionainsertar == 9) {
		VerTodo(ListaClientes, Tam_Tabla, ListaPaises, ListaVeterinarios, ListaMascotas, ListaProductos);
	}
	else if (opcionainsertar == 0) {
		cout << "-------------------------------" << endl;
		cout << "Atras--------------------------" << endl;
	}
	else {
		cout << "Opcion incorrecta" << endl;
	}
}

void Reportes(NA* ListaClientes[], int Tam_Tabla,
	listaSimple& ListaPaises,
	listaSimpleVet& ListaVeterinarios,
	listaDCM& ListaMascotas,
	listaDP& ListaProductos)
{
	int op = 0;
	cout << "-------------------------------\n";
	cout << "------------Reportes-----------\n";
	cout << "------------Cual desea?--------\n";
	cout << "-------------------------------\n";
	cout << "1.  Paises\n";
	cout << "2.  Ciudades de un pais\n";
	cout << "3.  Clientes\n";
	cout << "4.  Mascotas de un cliente\n";
	cout << "5.  Citas de una mascota\n";
	cout << "6.  Productos\n";
	cout << "7.  Medicaciones de una mascota\n";
	cout << "8.  Cliente con mas saldo\n";
	cout << "9.  Clientes de credito\n";
	cout << "10. Clientes con mas descuento\n";
	cout << "11. Ultimo producto\n";
	cout << "12. Tratamiento mas utilizado\n";
	cout << "13. Veterinarios\n";
	cout << "14. Veterinario con mas clientes\n";
	cout << "0.  Atras\n";
	cout << "-------------------------------\n";
	cout << "Digite la opcion: "; cin >> op;


	if (op == 1) { //Paises
		vector<string> lines;
		ppais p = ListaPaises.primero;
		while (p != NULL) {
			lines.push_back("Pais " + to_string(p->Cod) + " - " + p->Nom);
			p = p->siguiente;
		}
		writeSimplePDF("Reporte_Paises.pdf", "Reporte: Paises", lines);
		cout << "PDF generado: Reporte_Paises.pdf\n";
	}
	else if (op == 2) { //Ciudades de un pais
		int codP; cout << "Codigo del pais: "; cin >> codP;
		vector<string> lines;
		ppais p = ListaPaises.primero;
		bool ok = false;
		while (p != NULL) {
			if (p->Cod == codP) {
				ok = true;
				pciudad c = p->ciud;
				if (c == NULL) lines.push_back("(Sin ciudades)");
				while (c != NULL) { lines.push_back("Ciudad " + to_string(c->CodC) + " - " + c->Nom); c = c->Sig; }
				break;
			}
			p = p->siguiente;
		}
		if (!ok) lines.push_back("No existe el pais " + to_string(codP));
		writeSimplePDF("Reporte_Ciudades_Pais_" + to_string(codP) + ".pdf", "Ciudades del pais " + to_string(codP), lines);
		cout << "PDF generado: Reporte_Ciudades_Pais_" << codP << ".pdf\n";
	}
	else if (op == 3) { //Clientes
		vector<string> lines;
		for (int i = 0; i < Tam_Tabla; i++) {
			pcliente c = ListaClientes[i]->sig;
			while (c != NULL) {
				lines.push_back("ID " + to_string(c->ID) + " | " + c->Nom + " | Tel: " + c->Tel + " | Pais/Ciud: " + to_string(c->CodP) + "/" + to_string(c->CodC) + " | Saldo: " + to_string(c->Saldo) + " | Desc: " + to_string(c->Desc));
				c = c->Sig;
			}
		}
		writeSimplePDF("Reporte_Clientes.pdf", "Reporte: Clientes", lines);
		cout << "PDF generado: Reporte_Clientes.pdf\n";
	}
	else if (op == 4) { //Mascotas de un cliente
		long int id; cout << "Cedula del cliente: "; cin >> id;
		vector<string> lines;
		if (ListaMascotas.primero != NULL) {
			pmascota m = ListaMascotas.primero;
			bool hay = false;
			do {
				if (m->Cliente == id) {
					hay = true;
					lines.push_back("Mascota " + to_string(m->Mascota) + " | " + m->Nombre + " (" + m->Especie + ") Raza: " + m->Raza + " | Ult.Cita: " + to_string(m->DiaCi) + "/" + to_string(m->MesCi) + "/" + to_string(m->AnoCi));
				}
				m = m->Sig;
			} while (m != ListaMascotas.primero);
			if (!hay) lines.push_back("Cliente sin mascotas.");
		}
		else lines.push_back("(No hay mascotas)");
		writeSimplePDF("Reporte_Mascotas_Cliente_" + to_string(id) + ".pdf", "Mascotas del cliente " + to_string(id), lines);
		cout << "PDF generado: Reporte_Mascotas_Cliente_" << id << ".pdf\n";
	}
	else if (op == 5) { //Citas de una mascota
		int codM; cout << "ID de la mascota: "; cin >> codM;
		vector<string> lines;
		bool found = false;
		if (ListaMascotas.primero != NULL) {
			pmascota m = ListaMascotas.primero;
			do {
				if (m->Mascota == codM) {
					found = true;
					pcita c = m->Cita;
					if (c == NULL) lines.push_back("Sin citas.");
					while (c != NULL) {
						lines.push_back("Cita " + to_string(c->CodCita) + " | Vet: " + to_string(c->CodVet) + " | Fecha: " + to_string(c->DC) + "/" + to_string(c->MC) + "/" + to_string(c->AC) + " | Total: " + to_string(c->TotalFac) + " | Pago: " + to_string(c->ForPago));
						c = c->Sig;
					}
					break;
				}
				m = m->Sig;
			} while (m != ListaMascotas.primero);
		}
		if (!found) lines.push_back("No existe la mascota " + to_string(codM));
		writeSimplePDF("Reporte_Citas_Mascota_" + to_string(codM) + ".pdf", "Citas de la mascota " + to_string(codM), lines);
		cout << "PDF generado: Reporte_Citas_Mascota_" << codM << ".pdf\n";
	}
	else if (op == 6) { //Productos
		vector<string> lines;
		pproducto p = ListaProductos.primero;
		while (p != NULL) {
			lines.push_back("Prod " + to_string(p->Cod) + " | " + p->Nom + " | Cat: " + p->Cat + " | Precio: " + to_string(p->Precio) + " | Stock: " + to_string(p->Stock));
			p = p->Sig;
		}
		writeSimplePDF("Reporte_Productos.pdf", "Reporte: Productos", lines);
		cout << "PDF generado: Reporte_Productos.pdf\n";
	}
	else if (op == 7) { //Medicaciones de una mascota
		int codM; cout << "ID de la mascota: "; cin >> codM;
		vector<string> lines;
		bool found = false, hay = false;
		if (ListaMascotas.primero != NULL) {
			pmascota m = ListaMascotas.primero;
			do {
				if (m->Mascota == codM) {
					found = true;
					pcita c = m->Cita;
					while (c != NULL) {
						pmedicacion me = c->Medi;
						while (me != NULL) {
							hay = true;
							lines.push_back("Cita " + to_string(c->CodCita) + " | Vet: " + to_string(me->CodVet) + " | Prod: " + to_string(me->CodPro) + " | Cant: " + to_string(me->Cant) + " | PU: " + to_string(me->CostoU) + " | PT: " + to_string(me->CostoT));
							me = me->Sig;
						}
						c = c->Sig;
					}
					break;
				}
				m = m->Sig;
			} while (m != ListaMascotas.primero);
		}
		if (!found) lines.push_back("No existe la mascota " + to_string(codM));
		else if (!hay) lines.push_back("Sin medicaciones.");
		writeSimplePDF("Reporte_Medicaciones_Mascota_" + to_string(codM) + ".pdf", "Medicaciones de la mascota " + to_string(codM), lines);
		cout << "PDF generado: Reporte_Medicaciones_Mascota_" << codM << ".pdf\n";
	}
	else if (op == 8) { //Cliente con más saldo
		long int bestID = -1; int bestSaldo = INT_MIN; string bestNom;
		for (int i = 0; i < Tam_Tabla; i++) {
			pcliente c = ListaClientes[i]->sig;
			while (c != NULL) { if (c->Saldo > bestSaldo) { bestSaldo = c->Saldo; bestID = c->ID; bestNom = c->Nom; } c = c->Sig; }
		}
		vector<string> lines;
		if (bestID == -1) lines.push_back("No hay clientes.");
		else lines.push_back("ID " + to_string(bestID) + " | " + bestNom + " | Saldo: " + to_string(bestSaldo));
		writeSimplePDF("Reporte_Cliente_Mayor_Saldo.pdf", "Cliente con mas saldo", lines);
		cout << "PDF generado: Reporte_Cliente_Mayor_Saldo.pdf\n";
	}
	else if (op == 9) { //Clientes de crédito (Saldo > 0)
		vector<string> lines;
		for (int i = 0; i < Tam_Tabla; i++) {
			pcliente c = ListaClientes[i]->sig;
			while (c != NULL) { if (c->Saldo > 0) lines.push_back("ID " + to_string(c->ID) + " | " + c->Nom + " | Saldo: " + to_string(c->Saldo)); c = c->Sig; }
		}
		if (lines.empty()) lines.push_back("Ningun cliente con saldo > 0");
		writeSimplePDF("Reporte_Clientes_Credito.pdf", "Clientes de credito (Saldo > 0)", lines);
		cout << "PDF generado: Reporte_Clientes_Credito.pdf\n";
	}
	else if (op == 10) { //Clientes con mas descuento
		int maxDesc = INT_MIN;
		for (int i = 0; i < Tam_Tabla; i++) {
			pcliente c = ListaClientes[i]->sig;
			while (c != NULL) { maxDesc = std::max(maxDesc, c->Desc); c = c->Sig; }
		}
		vector<string> lines;
		if (maxDesc == INT_MIN) lines.push_back("No hay clientes.");
		else {
			for (int i = 0; i < Tam_Tabla; i++) {
				pcliente c = ListaClientes[i]->sig;
				while (c != NULL) { if (c->Desc == maxDesc) lines.push_back("ID " + to_string(c->ID) + " | " + c->Nom + " | Desc: " + to_string(c->Desc)); c = c->Sig; }
			}
		}
		writeSimplePDF("Reporte_Clientes_Mayor_Descuento.pdf", "Clientes con mas descuento", lines);
		cout << "PDF generado: Reporte_Clientes_Mayor_Descuento.pdf\n";
	}
	else if (op == 11) { //Ultimo producto
		vector<string> lines;
		pproducto p = ListaProductos.primero, ult = NULL;
		while (p != NULL) { ult = p; p = p->Sig; }
		if (ult == NULL) lines.push_back("Sin productos.");
		else lines.push_back("Prod " + to_string(ult->Cod) + " | " + ult->Nom + " | Cat: " + ult->Cat + " | Precio: " + to_string(ult->Precio) + " | Stock: " + to_string(ult->Stock));
		writeSimplePDF("Reporte_Ultimo_Producto.pdf", "Ultimo producto", lines);
		cout << "PDF generado: Reporte_Ultimo_Producto.pdf\n";
	}
	else if (op == 12) { //Tratamiento mas utilizado
		std::map<int, int> prodCant;
		if (ListaMascotas.primero != NULL) {
			pmascota m = ListaMascotas.primero;
			do {
				pcita c = m->Cita;
				while (c != NULL) {
					pmedicacion me = c->Medi;
					while (me != NULL) {
						prodCant[me->CodPro] += me->Cant;
						me = me->Sig;
					}
					c = c->Sig;
				}
				m = m->Sig;
			} while (m != ListaMascotas.primero);
		}
		vector<string> lines;
		if (prodCant.empty()) lines.push_back("No hay medicaciones.");
		else {
			int bestProd = -1, bestCant = -1;
			for (auto& kv : prodCant) if (kv.second > bestCant) { bestCant = kv.second; bestProd = kv.first; }
			//buscar nombre del producto
			string nombre = "(desconocido)";
			pproducto p = ListaProductos.primero;
			while (p != NULL) { if (p->Cod == bestProd) { nombre = p->Nom; break; } p = p->Sig; }
			lines.push_back("Prod " + to_string(bestProd) + " - " + nombre + " | Cantidad total usada: " + to_string(bestCant));
		}
		writeSimplePDF("Reporte_Tratamiento_Mas_Utilizado.pdf", "Tratamiento mas utilizado", lines);
		cout << "PDF generado: Reporte_Tratamiento_Mas_Utilizado.pdf\n";
	}
	else if (op == 13) { //Veterinarios
		vector<string> lines;
		pveterinario v = ListaVeterinarios.primero;
		while (v != NULL) {
			lines.push_back("Vet " + to_string(v->Cod) + " | " + v->Nom + " | Tel: " + v->Tel);
			v = v->Sig;
		}
		writeSimplePDF("Reporte_Veterinarios.pdf", "Reporte: Veterinarios", lines);
		cout << "PDF generado: Reporte_Veterinarios.pdf\n";
	}
	else if (op == 14) { //Veterinario con más clientes (distintos)
		std::map<int, std::set<long int>> vetClientes;
		if (ListaMascotas.primero != NULL) {
			pmascota m = ListaMascotas.primero;
			do {
				pcita c = m->Cita;
				while (c != NULL) {
					vetClientes[c->CodVet].insert(m->Cliente);
					c = c->Sig;
				}
				m = m->Sig;
			} while (m != ListaMascotas.primero);
		}
		vector<string> lines;
		if (vetClientes.empty()) lines.push_back("No hay citas.");
		else {
			int bestVet = -1; size_t bestN = 0;
			for (auto& kv : vetClientes) { if (kv.second.size() > bestN) { bestN = kv.second.size(); bestVet = kv.first; } }
			//nombre del vet
			string nombre = "(desconocido)";
			pveterinario v = ListaVeterinarios.primero;
			while (v != NULL) { if (v->Cod == bestVet) { nombre = v->Nom; break; } v = v->Sig; }
			lines.push_back("Vet " + to_string(bestVet) + " - " + nombre + " | Clientes distintos: " + to_string(bestN));
		}
		writeSimplePDF("Reporte_Veterinario_Mas_Clientes.pdf", "Veterinario con mas clientes", lines);
		cout << "PDF generado: Reporte_Veterinario_Mas_Clientes.pdf\n";
	}
	else if (op == 0) {
		cout << "Atras--------------------------\n";
	}
	else {
		cout << "Opcion incorrecta\n";
	}
}


//Con esta funcion vamos a liminar objetos de la veterinaria
void Eliminar(listaSimple& ListaPaises, int Tam_Tabla, NA* ListaClientes[], listaSimpleVet& ListaVeterinarios, listaDCM& ListaMascotas, listaDP& ListaProductos) {
	int opcionaeliminar = 0;
	cout << "-------------------------------" << endl;
	cout << "------------Eliminar-----------" << endl;
	cout << "-----¿Que quiere eliminar?-----" << endl;
	cout << "-------------------------------" << endl;
	cout << "1. Pais" << endl;
	cout << "2. Ciudad" << endl;
	cout << "3. Cliente" << endl;
	cout << "4. Mascota" << endl;
	cout << "5. Cita" << endl;
	cout << "6. Producto" << endl;
	cout << "7. Medicacion" << endl;
	cout << "8. Veterinario" << endl;
	cout << "0. Atras" << endl;
	cout << "-------------------------------" << endl;
	cout << "Digite la opcion: "; cin >> opcionaeliminar;

	if (opcionaeliminar == 1) { // Pais elimina todo lo relacionado
		cout << "-------------------------------" << endl;
		int codigo = 0;
		cout << "Eliminar Pais------------------" << endl << endl;
		cout << "Inserte el codigo del pais: ";
		cin >> codigo;
		cout << endl;

		ppais actual = ListaPaises.primero, antp = NULL;
		bool done = false;

		while (actual != NULL) {
			if (actual->Cod == codigo) {
				// guardar el siguiente país antes de borrar
				ppais siguientePais = actual->siguiente;

				// borrar clientes de ese pais (y sus mascotas/citas/medicaciones)
				for (int i = 0; i < Tam_Tabla; i++) {
					if (ListaClientes[i] == NULL) continue;
					pcliente c = ListaClientes[i]->sig;
					while (c != NULL) {
						pcliente sigc = c->Sig; // guardar siguiente antes de borrar
						if (c->CodP == codigo) {
							// eliminar mascotas ligadas a este cliente
							if (ListaMascotas.primero != NULL) {
								pmascota m = ListaMascotas.primero;
								pmascota start = m;
								bool primerRecorrido = true;

								while (m != NULL && (primerRecorrido || m != start)) {
									primerRecorrido = false;
									pmascota sigm = m->Sig;

									if (m->Cliente == c->ID) {
										// borrar citas y medicaciones
										pcita ci = m->Cita;
										while (ci != NULL) {
											pmedicacion me = ci->Medi;
											while (me != NULL) {
												pmedicacion sigme = me->Sig;
												delete me;
												me = sigme;
											}
											pcita sigci = ci->Sig;
											delete ci;
											ci = sigci;
										}

										// quitar de lista circular
										if (m->Sig == m) {
											ListaMascotas.primero = NULL;
										}
										else {
											m->Ant->Sig = m->Sig;
											m->Sig->Ant = m->Ant;
											if (m == ListaMascotas.primero) {
												ListaMascotas.primero = m->Sig;
												start = ListaMascotas.primero;
											}
										}
										delete m;
									}

									if (ListaMascotas.primero == NULL) m = NULL;
									else m = sigm;
								}

								// validación simple: si la primera mascota todavía corresponde al cliente
								if (ListaMascotas.primero != NULL && ListaMascotas.primero->Cliente == c->ID) {
									pmascota m = ListaMascotas.primero;

									// borrar citas y medicaciones
									pcita ci = m->Cita;
									while (ci != NULL) {
										pmedicacion me = ci->Medi;
										while (me != NULL) {
											pmedicacion sigme = me->Sig;
											delete me;
											me = sigme;
										}
										pcita sigci = ci->Sig;
										delete ci;
										ci = sigci;
									}

									// eliminar de lista circular
									if (m->Sig == m) ListaMascotas.primero = NULL;
									else {
										m->Ant->Sig = m->Sig;
										m->Sig->Ant = m->Ant;
										ListaMascotas.primero = m->Sig;
									}

									delete m;
								}
							}

							// eliminar cliente de la lista simple
							if (c->Ant == NULL) {
								ListaClientes[i]->sig = c->Sig;
								if (c->Sig != NULL) c->Sig->Ant = NULL;
							}
							else {
								c->Ant->Sig = c->Sig;
								if (c->Sig != NULL) c->Sig->Ant = c->Ant;
							}
							delete c;
						}
						c = sigc;
					}
				}

				// borrar ciudades del pais
				pciudad ci = actual->ciud;
				while (ci != NULL) {
					pciudad sigci = ci->Sig;
					delete ci;
					ci = sigci;
				}

				// borrar pais
				if (antp == NULL) ListaPaises.primero = siguientePais;
				else antp->siguiente = siguientePais;
				delete actual;

				cout << "Se ha eliminado correctamente." << endl;
				done = true;
				break;
			}
			antp = actual;
			actual = actual->siguiente;
		}

		if (!done) cout << "------No se encontro------" << endl;
	}

	else if (opcionaeliminar == 2) { //mover clientes y luego eliminar
		cout << "-------------------------------" << endl;
		int codP = 0, codC = 0, codCNuevo = 0;
		cout << "Eliminar Ciudad----------------" << endl << endl;
		cout << "Inserte el codigo del pais: "; cin >> codP;
		cout << "Inserte el codigo de la ciudad: "; cin >> codC;
		cout << "Inserte el codigo de la ciudad destino para los clientes: "; cin >> codCNuevo; cout << endl;

		ppais p = ListaPaises.primero;
		bool ok = false;
		while (p != NULL) {
			if (p->Cod == codP) {
				bool destinoOK = false;
				pciudad cx = p->ciud;
				while (cx != NULL) { if (cx->CodC == codCNuevo) { destinoOK = true; break; } cx = cx->Sig; }
				if (!destinoOK) break;

				for (int i = 0; i < Tam_Tabla; i++) {
					pcliente c = ListaClientes[i]->sig;
					while (c != NULL) { if (c->CodP == codP && c->CodC == codC) c->CodC = codCNuevo; c = c->Sig; }
				}
				pciudad c = p->ciud, antc = NULL;
				while (c != NULL) {
					if (c->CodC == codC) {
						if (antc == NULL) { p->ciud = c->Sig; if (p->ciud != NULL) p->ciud->Ant = NULL; }
						else { antc->Sig = c->Sig; if (c->Sig != NULL) c->Sig->Ant = antc; }
						delete c;
						cout << "Se ha eliminado correctamente." << endl;
						ok = true;
						break;
					}
					antc = c; c = c->Sig;
				}
				break;
			}
			p = p->siguiente;
		}
		if (!ok) cout << "------No se encontro------" << endl;
	}
	else if (opcionaeliminar == 3) { //elimina registro y sus mascotas
		cout << "-------------------------------" << endl;
		long int iden = 0;
		cout << "Eliminar Cliente---------------" << endl << endl;
		cout << "Inserte la cedula: "; cin >> iden; cout << endl;

		int idx = (iden >= 0 ? iden % Tam_Tabla : ((iden % Tam_Tabla) + Tam_Tabla) % Tam_Tabla);
		pcliente c = ListaClientes[idx]->sig;
		bool ok = false;
		while (c != NULL) {
			if (c->ID == iden) {
				if (ListaMascotas.primero != NULL) {
					pmascota m = ListaMascotas.primero, start = m;
					bool stop = false;
					do {
						pmascota sigm = m->Sig;
						if (m->Cliente == iden) {
							pcita ci = m->Cita;
							while (ci != NULL) {
								pmedicacion me = ci->Medi;
								while (me != NULL) { pmedicacion sigme = me->Sig; delete me; me = sigme; }
								pcita sigci = ci->Sig; delete ci; ci = sigci;
							}
							if (m->Sig == m) { ListaMascotas.primero = NULL; }
							else { m->Ant->Sig = m->Sig; m->Sig->Ant = m->Ant; if (m == ListaMascotas.primero) ListaMascotas.primero = m->Sig; }
							delete m;
						}
						m = sigm;
						stop = (ListaMascotas.primero == NULL) || (m == start);
					} while (!stop);
				}
				if (c->Ant == NULL) { ListaClientes[idx]->sig = c->Sig; if (c->Sig != NULL) c->Sig->Ant = NULL; }
				else { c->Ant->Sig = c->Sig; if (c->Sig != NULL) c->Sig->Ant = c->Ant; }
				delete c;
				cout << "Se ha eliminado correctamente." << endl;
				ok = true;
				break;
			}
			c = c->Sig;
		}
		if (!ok) cout << "------No se encontro------" << endl;
	}
	else if (opcionaeliminar == 4) { //elimina registro
		cout << "-------------------------------" << endl;
		int codM = 0;
		cout << "Eliminar Mascota---------------" << endl << endl;
		cout << "Inserte la id de la mascota: "; cin >> codM; cout << endl;

		bool ok = false;
		if (ListaMascotas.primero != NULL) {
			pmascota m = ListaMascotas.primero;
			do {
				if (m->Mascota == codM) {
					pcita ci = m->Cita;
					while (ci != NULL) {
						pmedicacion me = ci->Medi;
						while (me != NULL) { pmedicacion sigme = me->Sig; delete me; me = sigme; }
						pcita sigci = ci->Sig; delete ci; ci = sigci;
					}
					if (m->Sig == m) { ListaMascotas.primero = NULL; }
					else { m->Ant->Sig = m->Sig; m->Sig->Ant = m->Ant; if (m == ListaMascotas.primero) ListaMascotas.primero = m->Sig; }
					delete m;
					cout << "Se ha eliminado correctamente." << endl;
					ok = true;
					break;
				}
				m = m->Sig;
			} while (m != ListaMascotas.primero);
		}
		if (!ok) cout << "------No se encontro------" << endl;
	}
	else if (opcionaeliminar == 5) { // Eliminar Cita (de una mascota)
		cout << "-------------------------------" << endl;
		int codC = 0, codM = 0, codV = 0;
		cout << "Eliminar Cita------------------" << endl << endl;
		cout << "Inserte el codigo de la cita: "; cin >> codC;
		cout << "Inserte la id de la mascota: "; cin >> codM;
		cout << "Inserte el codigo del veterinario: "; cin >> codV; cout << endl;

		bool ok = false;

		if (ListaMascotas.primero != NULL) {
			pmascota m = ListaMascotas.primero;
			do {
				if (m->Mascota == codM) {
					// Buscar la cita en la lista de citas de esta mascota
					pcita c = m->Cita;
					pcita antc = NULL;
					while (c != NULL) {
						bool coincide = (c->CodCita == codC) && (c->CodVet == codV) && (c->CodMa == codM);
						if (coincide) {
							// 1) Borrar medicaciones ligadas a la cita
							pmedicacion me = c->Medi;
							while (me != NULL) {
								pmedicacion sigme = me->Sig;
								delete me;
								me = sigme;
							}

							// 2) Desenlazar la cita de la lista
							if (antc == NULL) {
								m->Cita = c->Sig;
								if (m->Cita != NULL) m->Cita->Ant = NULL;
							}
							else {
								antc->Sig = c->Sig;
								if (c->Sig != NULL) c->Sig->Ant = antc;
							}
							delete c;

							// 3) Recalcular la última fecha de cita almacenada en la mascota
							int bestD = 0, bestM = 0, bestA = 0;
							pcita it = m->Cita;
							while (it != NULL) {
								if (bestA == 0 || fechaMayor(it->DC, it->MC, it->AC, bestD, bestM, bestA)) {
									bestD = it->DC; bestM = it->MC; bestA = it->AC;
								}
								it = it->Sig;
							}
							if (bestA != 0) {
								m->DiaCi = bestD; m->MesCi = bestM; m->AnoCi = bestA;
							}
							else {
								// Si ya no tiene citas, opcionalmente puedes dejar estos campos como estaban
								// o ponerlos en 0:
								m->DiaCi = 0; m->MesCi = 0; m->AnoCi = 0;
							}

							cout << "Se ha eliminado correctamente." << endl;
							ok = true;
							break;
						}
						antc = c;
						c = c->Sig;
					}
					break; // ya encontramos (o no) la mascota codM
				}
				m = m->Sig;
			} while (m != ListaMascotas.primero);
		}

		if (!ok) cout << "------No se encontro------" << endl;
		}
	else if (opcionaeliminar == 6) { //Producto
		cout << "-------------------------------" << endl;
		int cod = 0;
		cout << "Eliminar Producto--------------" << endl << endl;
		cout << "Inserte el codigo del producto: "; cin >> cod; cout << endl;

		pproducto p = ListaProductos.primero, ant = NULL;
		bool ok = false;
		while (p != NULL) {
			if (p->Cod == cod) {
				if (ant == NULL) { ListaProductos.primero = p->Sig; if (ListaProductos.primero != NULL)ListaProductos.primero->Ant = NULL; }
				else { ant->Sig = p->Sig; if (p->Sig != NULL)p->Sig->Ant = ant; }
				delete p;
				cout << "Se ha eliminado correctamente." << endl;
				ok = true;
				break;
			}
			ant = p; p = p->Sig;
		}
		if (!ok)cout << "------No se encontro------" << endl;

		pmascota pm = ListaMascotas.primero;
		if (pm != NULL) {
			pmascota start = pm;
			do {
				pcita pc = pm->Cita;
				while (pc != NULL) {
					pmedicacion pmc = pc->Medi, antm = NULL;
					while (pmc != NULL) {
						if (pmc->CodPro == cod) {
							if (antm == NULL) { pc->Medi = pmc->Sig; if (pc->Medi != NULL)pc->Medi->Ant = NULL; }
							else { antm->Sig = pmc->Sig; if (pmc->Sig != NULL)pmc->Sig->Ant = antm; }
							pmedicacion borrar = pmc;
							pmc = pmc->Sig;
							delete borrar;
						}
						else { antm = pmc; pmc = pmc->Sig; }
					}
					pc = pc->Sig;
				}
				pm = pm->Sig;
			} while (pm != start);
		}
	}
	else if (opcionaeliminar == 7) { //Medicacion
		cout << "-------------------------------" << endl;
		int codM = 0, codC = 0, codP = 0;
		cout << "Eliminar Medicacion------------" << endl << endl;
		cout << "Inserte la id de la mascota: "; cin >> codM;
		cout << "Inserte el codigo de la cita: "; cin >> codC;
		cout << "Inserte el codigo del producto: "; cin >> codP; cout << endl;

		bool ok = false;
		if (ListaMascotas.primero != NULL) {
			pmascota m = ListaMascotas.primero;
			do {
				if (m->Mascota == codM) {
					pcita c = m->Cita;
					while (c != NULL) {
						if (c->CodCita == codC) {
							pmedicacion me = c->Medi, ant = NULL;
							while (me != NULL) {
								if (me->CodPro == codP) {
									if (ant == NULL) { c->Medi = me->Sig; if (c->Medi != NULL) c->Medi->Ant = NULL; }
									else { ant->Sig = me->Sig; if (me->Sig != NULL) me->Sig->Ant = ant; }
									delete me;
									cout << "Se ha eliminado correctamente." << endl;
									ok = true;
									break;
								}
								ant = me; me = me->Sig;
							}
							break;
						}
						c = c->Sig;
					}
					break;
				}
				m = m->Sig;
			} while (m != ListaMascotas.primero);
		}
		if (!ok) cout << "------No se encontro------" << endl;
	}
	else if (opcionaeliminar == 8) { //Veterinario
		cout << "-------------------------------" << endl;
		int cod = 0;
		cout << "Eliminar Veterinario-----------" << endl << endl;
		cout << "Inserte el codigo del veterinario: "; cin >> cod; cout << endl;

		pveterinario v = ListaVeterinarios.primero, ant = NULL;
		bool ok = false;
		while (v != NULL) {
			if (v->Cod == cod) {
				if (ant == NULL)ListaVeterinarios.primero = v->Sig;
				else ant->Sig = v->Sig;
				delete v;
				cout << "Se ha eliminado correctamente." << endl;
				ok = true;
				break;
			}
			ant = v; v = v->Sig;
		}
		if (!ok)cout << "------No se encontro------" << endl;

		pmascota pm = ListaMascotas.primero;
		if (pm != NULL) {
			pmascota start = pm;
			do {
				pcita pc = pm->Cita, antc = NULL;
				while (pc != NULL) {
					if (pc->CodVet == cod) {
						pmedicacion pmc = pc->Medi;
						while (pmc != NULL) {
							pmedicacion borrar = pmc;
							pmc = pmc->Sig;
							delete borrar;
						}
						if (antc == NULL) { pm->Cita = pc->Sig; }
						else { antc->Sig = pc->Sig; }
						pcita borrarC = pc;
						pc = pc->Sig;
						delete borrarC;
					}
					else {
						pmedicacion pmc = pc->Medi, antm = NULL;
						while (pmc != NULL) {
							if (pmc->CodVet == cod) {
								if (antm == NULL) { pc->Medi = pmc->Sig; if (pc->Medi != NULL)pc->Medi->Ant = NULL; }
								else { antm->Sig = pmc->Sig; if (pmc->Sig != NULL)pmc->Sig->Ant = antm; }
								pmedicacion borrar = pmc;
								pmc = pmc->Sig;
								delete borrar;
							}
							else { antm = pmc; pmc = pmc->Sig; }
						}
						antc = pc; pc = pc->Sig;
					}
				}
				pm = pm->Sig;
			} while (pm != start);
		}
	}
	else if (opcionaeliminar == 0) {
		cout << "-------------------------------" << endl;
		cout << "Atras--------------------------" << endl;
	}
	else {
		cout << "Opcion desconocida :(";
	}
}

void Modificar(listaSimple& ListaPaises, int Tam_Tabla, NA* ListaClientes[], listaSimpleVet& ListaVeterinarios, listaDCM& ListaMascotas, listaDP& ListaProductos) {
	int opcion = 0;
	cout << "-------------------------------" << endl;
	cout << "-----------Modificar-----------" << endl;
	cout << "-----Que quiere modificar?-----" << endl;
	cout << "-------------------------------" << endl;
	cout << "1. Pais" << endl;
	cout << "2. Ciudad" << endl;
	cout << "3. Cliente" << endl;
	cout << "4. Mascota" << endl;
	cout << "5. Visita" << endl;
	cout << "6. Producto" << endl;
	cout << "7. Medicacion" << endl;
	cout << "8. Veterinario" << endl;
	cout << "0. Atras" << endl;
	cout << "-------------------------------" << endl;
	cout << "Digite la opcion: "; cin >> opcion;

	if (opcion == 1) { // Pais
		cout << "-------------------------------" << endl;
		int cod; string nuevo;
		cout << "Modificar Pais-----------------" << endl << endl;
		cout << "Inserte el codigo del pais: "; cin >> cod;
		cout << "Inserte el nuevo nombre: "; getline(cin >> ws, nuevo); cout << endl;
		bool ok = false;
		ppais p = ListaPaises.primero;
		while (p != NULL) { if (p->Cod == cod) { p->Nom = nuevo; ok = true; break; } p = p->siguiente; }
		if (ok) cout << "----Correctamente modificado---" << endl; else cout << "------No se encontro------" << endl;
	}
	else if (opcion == 2) { // Ciudad
		cout << "-------------------------------" << endl;
		int cp, cc; string nuevo;
		cout << "Modificar Ciudad---------------" << endl << endl;
		cout << "Inserte el codigo del pais: "; cin >> cp;
		cout << "Inserte el codigo de la ciudad: "; cin >> cc;
		cout << "Inserte el nuevo nombre: "; getline(cin >> ws, nuevo); cout << endl;
		bool ok = false;
		ppais p = ListaPaises.primero;
		while (p != NULL) {
			if (p->Cod == cp) {
				pciudad c = p->ciud;
				while (c != NULL) { if (c->CodC == cc) { c->Nom = nuevo; ok = true; break; } c = c->Sig; }
				break;
			}
			p = p->siguiente;
		}
		if (ok) cout << "----Correctamente modificado---" << endl; else cout << "------No se encontro------" << endl;
	}
	else if (opcion == 3) { // Cliente
		cout << "-------------------------------" << endl;
		long int id; cout << "Modificar Cliente--------------" << endl << endl;
		cout << "Inserte la cedula: "; cin >> id; cout << endl;
		int idx = (id >= 0 ? id % Tam_Tabla : ((id % Tam_Tabla) + Tam_Tabla) % Tam_Tabla);
		pcliente cl = ListaClientes[idx]->sig; while (cl != NULL && cl->ID != id) cl = cl->Sig;
		if (cl == NULL) { cout << "------No se encontro------" << endl; }
		else {
			int op;
			cout << "Que desea modificar?" << endl;
			cout << "1. Nombre" << endl;
			cout << "2. Direccion" << endl;
			cout << "3. CodPais" << endl;
			cout << "4. CodCiudad" << endl;
			cout << "5. Telefono" << endl;
			cout << "0. Cancelar" << endl;
			cout << "Opcion: "; cin >> op;
			bool ok = false;
			if (op == 1) { string s; cout << "Nuevo nombre: "; getline(cin >> ws, s); cl->Nom = s; ok = true; }
			else if (op == 2) { string s; cout << "Nueva direccion: "; getline(cin >> ws, s); cl->Dir = s; ok = true; }
			else if (op == 3) {
				int np; cout << "Nuevo codigo de pais: "; cin >> np;
				ppais p = ListaPaises.primero; while (p != NULL && p->Cod != np) p = p->siguiente;
				if (p != NULL) { cl->CodP = np; ok = true; }
			}
			else if (op == 4) {
				int nc; cout << "Nuevo codigo de ciudad: "; cin >> nc;
				ppais p = ListaPaises.primero; bool existe = false;
				while (p != NULL) {
					if (p->Cod == cl->CodP) { pciudad c = p->ciud; while (c != NULL) { if (c->CodC == nc) { existe = true; break; } c = c->Sig; } break; }
					p = p->siguiente;
				}
				if (existe) { cl->CodC = nc; ok = true; }
			}
			else if (op == 5) { string s; cout << "Nuevo telefono: "; getline(cin >> ws, s); cl->Tel = s; ok = true; }
			if (ok) cout << "----Correctamente modificado---" << endl; else cout << "------No se pudo modificar------" << endl;
		}
	}
	else if (opcion == 4) { // Mascota
		cout << "-------------------------------" << endl;
		int idcli, idmas;
		cout << "Modificar Mascota--------------" << endl << endl;
		cout << "Inserte la cedula del cliente: "; cin >> idcli;
		cout << "Inserte la id de la mascota: "; cin >> idmas; cout << endl;
		bool existeC = false;
		int idx = (idcli >= 0 ? idcli % Tam_Tabla : ((idcli % Tam_Tabla) + Tam_Tabla) % Tam_Tabla);
		pcliente pc = ListaClientes[idx]->sig; while (pc != NULL) { if (pc->ID == idcli) { existeC = true; break; } pc = pc->Sig; }
		if (!existeC) { cout << "------No se encontro------" << endl; }
		else {
			bool ok = false;
			if (ListaMascotas.primero != NULL) {
				pmascota m = ListaMascotas.primero;
				do {
					if (m->Mascota == idmas && m->Cliente == idcli) {
						string nuevoNom; int cas;
						cout << "Nuevo nombre: "; getline(cin >> ws, nuevoNom);
						cout << "Nuevo castrado (1 si / 0 no): "; cin >> cas; cout << endl;
						m->Nombre = nuevoNom; m->Castrado = cas; ok = true; break;
					}
					m = m->Sig;
				} while (m != ListaMascotas.primero);
			}
			if (ok) cout << "----Correctamente modificado---" << endl; else cout << "------No se encontro------" << endl;
		}
	}
	else if (opcion == 5) { // Visita
		cout << "-------------------------------" << endl;
		int idmas, idci;
		cout << "Modificar Visita---------------" << endl << endl;
		cout << "Inserte la id de la mascota: "; cin >> idmas;
		cout << "Inserte el codigo de la cita: "; cin >> idci; cout << endl;
		bool ok = false;
		if (ListaMascotas.primero != NULL) {
			pmascota m = ListaMascotas.primero;
			do {
				if (m->Mascota == idmas) {
					pcita c = m->Cita;
					while (c != NULL) {
						if (c->CodCita == idci) { int fp; cout << "Nueva forma de pago (1-4): "; cin >> fp; c->ForPago = fp; ok = true; break; }
						c = c->Sig;
					}
					break;
				}
				m = m->Sig;
			} while (m != ListaMascotas.primero);
		}
		if (ok) cout << "----Correctamente modificado---" << endl; else cout << "------No se encontro------" << endl;
	}
	else if (opcion == 6) { // Producto
		cout << "-------------------------------" << endl;
		int cod; cout << "Modificar Producto-------------" << endl << endl;
		cout << "Inserte el codigo del producto: "; cin >> cod;
		pproducto p = ListaProductos.primero; bool ok = false;
		while (p != NULL) { if (p->Cod == cod) { int nuevo; cout << "Nuevo precio: "; cin >> nuevo; cout << endl; p->Precio = nuevo; ok = true; break; } p = p->Sig; }
		if (ok) cout << "----Correctamente modificado---" << endl; else cout << "------No se encontro------" << endl;
	}
	else if (opcion == 7) { // Medicacion
		cout << "-------------------------------" << endl;
		int idprod, idmas, idvet, idcita;
		cout << "Modificar Medicacion-----------" << endl << endl;
		cout << "Inserte la id de la mascota: "; cin >> idmas;
		cout << "Inserte el codigo de la cita: "; cin >> idcita;
		cout << "Inserte el codigo del producto: "; cin >> idprod;
		cout << "Inserte el codigo del veterinario: "; cin >> idvet; cout << endl;

		bool PB = false, VB = false, CC = false, ok = false;
		pproducto pr = ListaProductos.primero; while (pr != NULL) { if (pr->Cod == idprod) { PB = true; break; } pr = pr->Sig; }
		pveterinario v = ListaVeterinarios.primero; while (v != NULL) { if (v->Cod == idvet) { VB = true; break; } v = v->Sig; }
		if (PB && VB && ListaMascotas.primero != NULL) {
			pmascota m = ListaMascotas.primero;
			do {
				if (m->Mascota == idmas) {
					pcita c = m->Cita;
					while (c != NULL) {
						if (c->CodCita == idcita) {
							CC = true;
							pmedicacion me = c->Medi;
							while (me != NULL) {
								if (me->CodPro == idprod && me->CodVet == idvet && me->CodMa == idmas) {
									int nuevaCant, nuevoPU, nuevoPT;
									cout << "Nueva cantidad: "; cin >> nuevaCant;
									me->Cant = nuevaCant;  me->CostoT = nuevaCant * me->CostoU;
									ok = true; break;
								}
								me = me->Sig;
							}
							break;
						}
						c = c->Sig;
					}
					break;
				}
				m = m->Sig;
			} while (m != ListaMascotas.primero);
		}
		if (ok) cout << "----Correctamente modificado---" << endl;
		else if (!CC) cout << "------No se encontro la cita------" << endl;
		else cout << "------No se pudo modificar------" << endl;
	}
	else if (opcion == 8) { // Veterinario
		cout << "-------------------------------" << endl;
		int cod; string tel;
		cout << "Modificar Veterinario----------" << endl << endl;
		cout << "Inserte el codigo del veterinario: "; cin >> cod;
		cout << "Inserte el nuevo telefono: "; getline(cin >> ws, tel); cout << endl;
		bool ok = false;
		pveterinario v = ListaVeterinarios.primero;
		while (v != NULL) { if (v->Cod == cod) { v->Tel = tel; ok = true; break; } v = v->Sig; }
		if (ok) cout << "----Correctamente modificado---" << endl; else cout << "------No se encontro------" << endl;
	}
	else if (opcion == 0) {
		cout << "-------------------------------" << endl;
		cout << "Atras--------------------------" << endl;
	}
	else {
		cout << "Opcion incorrecta" << endl;
	}
}

//---------------------------------------------------------------------------------Main-------------------------------------------------------------------------

int main() {


	listaSimple ListaPaises;

	ifstream ArchPaises("Paises.txt");
	string linea;
	int primer = 1;
	while (getline(ArchPaises, linea)) {
		stringstream ss(linea);
		string codigoStr, nombre;
		getline(ss, codigoStr, ';');
		getline(ss, nombre, ';');
		int codigo = stoi(codigoStr);
		if (primer == 1) {
			ListaPaises.InsertarFinal(codigo, nombre);
			primer = 0;
		}
		else {
			int repetido = 0;
			ppais aux = ListaPaises.primero;
			while (aux != NULL) {
				if (aux->Cod == codigo) {
					repetido = 1;
					aux = aux->siguiente;
				}
				else {
					aux = aux->siguiente;
				}
			}
			if (repetido == 0) {
				ListaPaises.InsertarFinal(codigo, nombre);
			}
			repetido = 0;
		}
	}


	ifstream ArchCiudades("Ciudades.txt");
	while (getline(ArchCiudades, linea)) {
		stringstream ss(linea);
		string codigoStr, codigoCiuStr, nombre;
		getline(ss, codigoStr, ';');
		getline(ss, codigoCiuStr, ';');
		getline(ss, nombre, ';');
		int codigo = stoi(codigoStr);
		int codigoCiu = stoi(codigoCiuStr);
		ppais aux = ListaPaises.primero;
		while (aux != NULL) {
			int repetido = 0;
			if (aux->Cod == codigo) {
				if (aux->ciud == NULL) {
					aux->ciud = new ciudad(codigo, codigoCiu, nombre);
				}
				else {
					pciudad auxc = aux->ciud;
					while (auxc != NULL) {
						if (auxc->CodC == codigoCiu) {
							repetido = 1;
						}
						auxc = auxc->Sig;
					}
					if (repetido == 0) {
						auxc = aux->ciud;
						while (auxc->Sig != NULL) {
							auxc = auxc->Sig;
						}
						auxc->Sig = new ciudad(codigo, codigoCiu, nombre, NULL, auxc);
					}
				}
			}
			aux = aux->siguiente;
		}
	}

	const int Tam_Tabla = 13;
	NA* ListaClientes[Tam_Tabla];
	for (int i = 0; i < Tam_Tabla; i++) {
		ListaClientes[i] = new NA(i);
	}

	ifstream ArchClientes("Clientes.txt");
	while (getline(ArchClientes, linea)) {
		stringstream ss(linea);
		string codigoStr, nombre, direccion, codigoPStr, codigoCiuStr, Telefono, DescStr, SaldoStr;
		getline(ss, codigoStr, ';');
		getline(ss, nombre, ';');
		getline(ss, direccion, ';');
		getline(ss, codigoPStr, ';');
		getline(ss, codigoCiuStr, ';');
		getline(ss, Telefono, ';');
		getline(ss, DescStr, ';');
		getline(ss, SaldoStr, ';');
		int iden = stoi(codigoStr);
		int codigoP = stoi(codigoPStr);
		int codigoC = stoi(codigoCiuStr);
		int Desc = stoi(DescStr);
		int Saldo = stoi(SaldoStr);
		ppais aux = ListaPaises.primero;
		bool CB = false;
		bool CR = false;
		while (aux != NULL) {
			if (aux->Cod == codigoP) {
				pciudad auxc = aux->ciud;
				aux = NULL;
				while (auxc != NULL) {
					if (auxc->CodC == codigoC) {
						CB = true;
						auxc = NULL;
					}
					else {
						auxc = auxc->Sig;
					}
				}
			}
			else {
				aux = aux->siguiente;
			}
		}
		if (CB) {
			pcliente ultimo = NULL;
			pcliente auxcl = ListaClientes[iden % Tam_Tabla]->sig;
			if (auxcl == NULL) {
				ListaClientes[iden % Tam_Tabla]->sig = new cliente(iden, nombre, direccion, codigoP, codigoC, Telefono, Desc, Saldo, NULL, NULL);
			}
			else {
				while (auxcl != NULL) {
					if (auxcl->ID == iden) {
						CR = true;
						break;
					}
					else {
						ultimo = auxcl;
						auxcl = auxcl->Sig;
					}
				}
				if (!CR) {
					ultimo->Sig = new cliente(iden, nombre, direccion, codigoP, codigoC, Telefono, Desc, Saldo, NULL, ultimo);
				}
			}
		}
	}

	ifstream ArchMascotas("Mascotas.txt");
	listaDCM ListaMascotas;
	while (getline(ArchMascotas, linea)) {
		stringstream ss(linea);
		string clienteStr, mascotaStr, nombre, especie, raza, DNStr, MNStr, ANStr, Sexo, Color, CastradoStr, DCStr, MCStr, ACStr;
		getline(ss, clienteStr, ';');
		getline(ss, mascotaStr, ';');
		getline(ss, nombre, ';');
		getline(ss, especie, ';');
		getline(ss, raza, ';');
		getline(ss, DNStr, ';');
		getline(ss, MNStr, ';');
		getline(ss, ANStr, ';');
		getline(ss, Sexo, ';');
		getline(ss, Color, ';');
		getline(ss, CastradoStr, ';');
		getline(ss, DCStr, ';');
		getline(ss, MCStr, ';');
		getline(ss, ACStr, ';');
		int Cliente = stoi(clienteStr);
		int Mascota = stoi(mascotaStr);
		int DN = stoi(DNStr);
		int MN = stoi(MNStr);
		int AN = stoi(ANStr);
		int Castrado = stoi(CastradoStr);
		int DC = stoi(DCStr);
		int MC = stoi(MCStr);
		int AC = stoi(ACStr);
		int idx = Cliente % Tam_Tabla;
		bool CB = false;
		bool CR = false;
		pcliente auxcl = ListaClientes[idx]->sig;
		while (auxcl != NULL) {
			if (auxcl->ID == Cliente) {
				CB = true;
				auxcl = NULL;
			}
			else {
				auxcl = auxcl->Sig;
			}
		}
		if (ListaMascotas.primero != NULL) {
			pmascota auxm = ListaMascotas.primero;
			do {
				if (auxm->Mascota == Mascota) {
					CR = true;
					break;
				}
				auxm = auxm->Sig;
			} while (auxm != ListaMascotas.primero);
		}
		if (CB && !CR) {
			if (fechaMayor(DC, MC, AC, DN, MN, AN)) {
				ListaMascotas.InsertarFinal(Cliente, Mascota, nombre, especie, raza, DN, MN, AN, Sexo, Color, Castrado, DC, MC, AC);
				CB = false;
				CR = false;

			}
		}

	}

	ifstream ArchVeterinarios("Veterinarios.txt");
	listaSimpleVet ListaVeterinarios;
	while (getline(ArchVeterinarios, linea)) {
		stringstream ss(linea);
		string CodStr, Nombre, Telefono;
		getline(ss, CodStr, ';');
		getline(ss, Nombre, ';');
		getline(ss, Telefono, ';');
		int Codigo = stoi(CodStr);
		bool CR = false;
		pveterinario auxv = ListaVeterinarios.primero;
		while (auxv != NULL) {
			if (auxv->Cod == Codigo) {
				CR = true;
				auxv = NULL;
			}
			else {
				auxv = auxv->Sig;
			}
		}
		if (!CR) {
			ListaVeterinarios.InsertarFinal(Codigo, Nombre, Telefono);
		}
	}

	ifstream ArchCitas("Citas.txt");
	while (getline(ArchCitas, linea)) {
		stringstream ss(linea);
		string CodCiStr, CodMaStr, CodVeStr, DCStr, MCStr, ACStr, TotalStr, FPStr;
		getline(ss, CodCiStr, ';');
		getline(ss, CodMaStr, ';');
		getline(ss, CodVeStr, ';');
		getline(ss, DCStr, ';');
		getline(ss, MCStr, ';');
		getline(ss, ACStr, ';');
		getline(ss, TotalStr, ';');
		getline(ss, FPStr, ';');
		int Cita = stoi(CodCiStr);
		int Mascota = stoi(CodMaStr);
		int Veterinario = stoi(CodVeStr);
		int DC = stoi(DCStr);
		int MC = stoi(MCStr);
		int AC = stoi(ACStr);
		int Total = stoi(TotalStr);
		int FP = stoi(FPStr);
		bool VB = false;
		bool MB = false;
		bool CR = false;
		pveterinario auxv = ListaVeterinarios.primero;
		while (auxv != NULL) {
			if (auxv->Cod == Veterinario) {
				VB = true;
				auxv = NULL;
			}
			else {
				auxv = auxv->Sig;
			}
		}
		pmascota auxmb = NULL;
		pcita ultimoci = NULL;
		pcita auxc = NULL;
		if (ListaMascotas.primero != NULL) {
			pmascota auxm = ListaMascotas.primero;
			do {
				if (auxm->Mascota == Mascota and fechaMayor(DC, MC, AC, auxm->DiaCi, auxm->MesCi, auxm->AnoCi)) {
					auxmb = auxm;
					MB = true;
					break;
				}
				auxm = auxm->Sig;
			} while (auxm != ListaMascotas.primero);
		}
		if (MB && VB && auxmb != NULL) {
			if (auxmb->Cita == NULL) {
				auxmb->Cita = new cita(Cita, Mascota, Veterinario, DC, MC, AC, Total, FP, NULL, NULL);
			}
			else { // ya hay al menos una cita
				pcita auxc = auxmb->Cita;
				pcita ultimoci = NULL;
				bool CR = false;

				while (auxc != NULL) {
					if (auxc->CodCita == Cita) { CR = true; break; }
					ultimoci = auxc;
					auxc = auxc->Sig;
				}

				if (!CR && ultimoci != NULL) {
					ultimoci->Sig = new cita(Cita, Mascota, Veterinario, DC, MC, AC, Total, FP, NULL, ultimoci);
				}
			}
		}
	}


	ifstream ArchProductos("Productos.txt");
	listaDP ListaProductos;
	while (getline(ArchProductos, linea)) {
		stringstream ss(linea);
		string CodStr, Nombre, Categoria, PrecioStr, StockStr;
		getline(ss, CodStr, ';');
		getline(ss, Nombre, ';');
		getline(ss, Categoria, ';');
		getline(ss, PrecioStr, ';');
		getline(ss, StockStr, ';');
		int Codigo = stoi(CodStr);
		int Precio = stoi(PrecioStr);
		int Stock = stoi(StockStr);
		bool CR = false;
		pproducto auxp = ListaProductos.primero;
		while (auxp != NULL) {
			if (auxp->Cod == Codigo) {
				CR = true;
				auxp = NULL;
			}
			else {
				auxp = auxp->Sig;
			}
		}
		if (!CR) {
			ListaProductos.InsertarFinal(Codigo, Nombre, Categoria, Precio, Stock);
		}

	}


	ifstream ArchMedicacion("Medicacion.txt");
	while (getline(ArchMedicacion, linea)) {
		stringstream ss(linea);
		string CodMaStr, CodCiStr, CodVeStr, CodPrStr, PUStr, CantStr, PTStr;
		getline(ss, CodMaStr, ';');
		getline(ss, CodCiStr, ';');
		getline(ss, CodVeStr, ';');
		getline(ss, CodPrStr, ';');
		getline(ss, PUStr, ';');
		getline(ss, CantStr, ';');
		getline(ss, PTStr, ';');
		int Mascota = stoi(CodMaStr);
		int Cita = stoi(CodCiStr);
		int Veterinario = stoi(CodVeStr);
		int Producto = stoi(CodPrStr);
		int PrecioU = stoi(PUStr);
		int Cantidad = stoi(CantStr);
		int PrecioT = stoi(PTStr);
		bool PB = false;
		bool VB = false;
		bool EC = false;
		pproducto auxp = ListaProductos.primero;
		while (auxp != NULL) {
			if (auxp->Cod == Producto) {
				PB = true;
				break;
			}
			auxp = auxp->Sig;
		}
		pveterinario auxv = ListaVeterinarios.primero;
		while (auxv != NULL) {
			if (auxv->Cod == Veterinario) {
				VB = true;
				break;
			}
			auxv = auxv->Sig;
		}
		pmascota auxm = ListaMascotas.primero;
		pcita auxc = NULL;
		if (auxm != NULL) {
			pmascota start = auxm;
			do {
				if (auxm->Mascota == Mascota) {
					auxc = auxm->Cita;
					break;
				}
				auxm = auxm->Sig;
			} while (auxm != start);
		}
		pcita ultimaci = NULL;
		pmedicacion auxme = NULL;
		if (auxc != NULL) {
			pcita temp = auxc;
			while (temp != NULL) {
				if (temp->CodCita == Cita) {
					ultimaci = temp;
					EC = true;
					break;
				}
				temp = temp->Sig;
			}
		}
		if (PB && VB && EC && ultimaci != NULL) {
			bool CR = false;
			pmedicacion ultimame = NULL;
			auxme = ultimaci->Medi;
			if (auxme == NULL) {
				ultimaci->Medi = new medicacion(Mascota, Cita, Veterinario, Producto, PrecioU, Cantidad, PrecioT, NULL, NULL);
			}
			else {
				pmedicacion temp = auxme;
				while (temp != NULL) {
					if (temp->CodPro == Producto) {
						CR = true;
						break;
					}
					ultimame = temp;
					temp = temp->Sig;
				}
				if (!CR && ultimame != NULL) {
					ultimame->Sig = new medicacion(Mascota, Cita, Veterinario, Producto, PrecioU, Cantidad, PrecioT, NULL, ultimame);
				}
			}
		}
	}


	// llamada (dentro de main):
	VerTodo(ListaClientes, Tam_Tabla, ListaPaises, ListaVeterinarios, ListaMascotas, ListaProductos);

	cout << endl;
	bool endprogram = false;
	int opcion = 0;
	while (endprogram == false) {
		cout << "===============================" << endl;
		cout << "======== Mantenimiento ========" << endl;
		cout << "===============================" << endl;
		cout << "==== Selecione una opcion. ====" << endl;
		cout << "-------------------------------" << endl;
		cout << "1. Insertar" << endl;
		cout << "2. Buscar" << endl;
		cout << "3. Eliminar" << endl;
		cout << "4. Modificar" << endl;
		cout << "5. Reportes" << endl;
		cout << "0. Cerrar programa" << endl;
		cout << "-------------------------------" << endl;
		cout << "Ingrese la opcion: "; cin >> opcion;
		cout << "===============================" << endl << endl;
		if (opcion == 1) {
			Insertar(ListaPaises, Tam_Tabla, ListaClientes, ListaVeterinarios, ListaMascotas, ListaProductos);
		}
		else if (opcion == 2) {
			Buscar(ListaPaises, Tam_Tabla, ListaClientes, ListaVeterinarios, ListaMascotas, ListaProductos);
		}
		else if (opcion == 3) {
			Eliminar(ListaPaises, Tam_Tabla, ListaClientes, ListaVeterinarios, ListaMascotas, ListaProductos);
		}
		else if (opcion == 4) {
			Modificar(ListaPaises, Tam_Tabla, ListaClientes, ListaVeterinarios, ListaMascotas, ListaProductos);
		}
		else if (opcion == 5) {
			Reportes(ListaClientes, Tam_Tabla, ListaPaises, ListaVeterinarios, ListaMascotas, ListaProductos);
		}
		else if (opcion == 0) {
			cout << "Hasta la proxima" << endl << "Fin del programa..." << endl;
			endprogram = true;
		}
		else {
			cout << "Opcion no encontrada." << endl << "Intente de nuevo :)" << endl;
		}
		cout << endl;


	}


	return 0;
}



