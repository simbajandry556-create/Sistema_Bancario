#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>
#include <cstdio>
#include <ctime>
#define MAX 100


using namespace std;

//VARIABLES GLOBALES
string empleados[MAX][9];
int totalEmpleados = 0;

string clientes[MAX][13];
int totalClientes = 0;

string prestamos[MAX][7];
int totalPrestamos = 0;



//Archivos
void crearArchivoClientes() {
	ifstream archivo("clientes.csv");

	if (!archivo.good()) {
		ofstream crear("clientes.csv");
		crear << "Cedula;Nombre;Apellido;Direccion;Telefono;Correo;FechaNacimiento;Contraseña;Estado;SaldoCorriente;SaldoAhorro\n";
		crear.close();
	}
	archivo.close();
}

void crearArchivoEmpleados() {
	ifstream archivo("empleados.csv");

	if (!archivo.good()) {
		ofstream crear("empleados.csv");
		crear << "Cedula;Nombre;Apellido;Direccion;Telefono;Correo;FechaNacimiento;Contraseña;Estado\n";
		crear.close();
	}
	archivo.close();
}

void crearArchivoPrestamos() {
    ifstream archivo("prestamos.csv");

    if (!archivo.good()) {
        ofstream crear("prestamos.csv");
        crear << "CedulaCliente;TipoPrestamo;Monto;Cuotas;SaldoPendiente;Estado;Garante\n";
        crear.close();
    }
    archivo.close();
}

void cargarClientesCSV() {
	ifstream archivo("clientes.csv");
	string linea;

	totalClientes = 0;

	getline(archivo, linea);

	while (getline(archivo, linea)) {
		int col = 0;
		string dato = "";

		for (int i = 0; i <= linea.length(); i++) {
			if (linea[i] == ';' || i == linea.length()) {
				clientes[totalClientes][col++] = dato;
				dato = "";
			} else {
				dato += linea[i];
			}
		}
		totalClientes++;
	}
	archivo.close();
}

void cargarEmpleadosCSV() {
	ifstream archivo("empleados.csv");
	string linea;
	totalEmpleados = 0;
	if (!archivo.is_open()) {
		return;
	}
	getline(archivo, linea);

	while (getline(archivo, linea)) {
		int col = 0;
		string dato = "";
		for (int i = 0; i <= linea.length(); i++) {
			if (linea[i] == ';' || i == linea.length()) {
				empleados[totalEmpleados][col++] = dato;
				dato = "";
			} else {
				dato += linea[i];
			}
		}
		totalEmpleados++;
	}
	archivo.close();
}

void cargarPrestamosCSV() {
    ifstream archivo("prestamos.csv");
    string linea;

    totalPrestamos = 0;

    if (!archivo.is_open()) return;

    getline(archivo, linea); // encabezado

    while (getline(archivo, linea)) {
        int col = 0;
        string dato = "";

        for (int i = 0; i <= linea.length(); i++) {
            if (linea[i] == ';' || i == linea.length()) {
                prestamos[totalPrestamos][col++] = dato;
                dato = "";
            } else {
                dato += linea[i];
            }
        }
        totalPrestamos++;
    }

    archivo.close();
}




//Clientes
void guardarTodosClientesCSV() {
	ofstream archivo("clientes.csv");

	archivo << "Cedula;Nombre;Apellido;Direccion;Telefono;Correo;FechaNacimiento;Contraseña;SaldoCorriente;SaldoAhorro;N°CuentasCorriente;N°CuentaAhorro;Estado\n";

	for (int i = 0; i < totalClientes; i++) {
		archivo << clientes[i][0] << ";"
		        << clientes[i][1] << ";"
		        << clientes[i][2] << ";"
		        << clientes[i][3] << ";"
		        << clientes[i][4] << ";"
		        << clientes[i][5] << ";"
		        << clientes[i][6] << ";"
		        << clientes[i][7] << ";"
		        << clientes[i][8] << ";"
		        << clientes[i][9] << ";"
		        << clientes[i][10] << ";"
		        << clientes[i][11] << ";"
		        << clientes[i][12] << "\n";
	}

	archivo.close();
}

void actualizarCliente() {
    string cedula;
    cout << "\nIngrese cedula del cliente a actualizar: ";
    cin >> cedula;

    for (int i = 0; i < totalClientes; i++) {
        if (clientes[i][0] == cedula) {

            cout << "Nuevo telefono: ";
            cin >> clientes[i][4];

            cout << "Nuevo correo: ";
            cin >> clientes[i][5];

            guardarTodosClientesCSV();

            cout << "Cliente actualizado correctamente.\n";
            return;
        }
    }

    cout << "Cliente no encontrado.\n";
}

void eliminarCliente() {
    string cedula;
    cout << "\nIngrese cedula del cliente a eliminar: ";
    cin >> cedula;

    for (int i = 0; i < totalClientes; i++) {
        if (clientes[i][0] == cedula) {

            clientes[i][12] = "INACTIVO"; // estado

            guardarTodosClientesCSV();

            cout << "Cliente desactivado correctamente.\n";
            return;
        }
    }

    cout << "Cliente no encontrado.\n";
}

void crearCuentaCliente() {
	int numCC = 100000 + rand() % 900000;
	int numCA = 100000 + rand() % 900000;

	char textoCC[20];
	char textoCA[20];

	sprintf(textoCC, "%d", numCC);
	sprintf(textoCA, "%d", numCA);

	cout << "\n--- CREAR CUENTA ---\n";

	cout << "Cedula: ";
	cin >> clientes[totalClientes][0];
	cout << "Nombre: ";
	cin >> clientes[totalClientes][1];
	cout << "Apellido: ";
	cin >> clientes[totalClientes][2];
	cout << "Direccion: ";
	cin >> clientes[totalClientes][3];
	cout << "Telefono: ";
	cin >> clientes[totalClientes][4];
	cout << "Correo: ";
	cin >> clientes[totalClientes][5];
	cout << "Fecha Nacimiento: ";
	cin >> clientes[totalClientes][6];

	cout << "Cree una contraseña: ";
	cin >> clientes[totalClientes][7];

	clientes[totalClientes][8]  = "0";
	clientes[totalClientes][9]  = "0";
	clientes[totalClientes][10] = textoCC;
	clientes[totalClientes][11] = textoCA;
	clientes[totalClientes][12] = "ACTIVO";

	totalClientes++;
	guardarTodosClientesCSV();

	cout << "Cuenta creada correctamente.\n";
	cout << "Cuenta Corriente: " << textoCC << endl;
	cout << "Cuenta Ahorro: " << textoCA << endl;
}

int iniciarSesion() {
	string cedula, pass;

	cout << "\nCedula: ";
	cin >> cedula;
	cout << "Contraseña: ";
	cin >> pass;

	for (int i = 0; i < totalClientes; i++) {
		if (clientes[i][0] == cedula &&
		        clientes[i][7] == pass) {

			cout << "\nBienvenido "
			     << clientes[i][1] << " "
			     << clientes[i][2] << endl;

			return i;
		}
	}

	cout << "Cedula o contrasena incorrecta.\n";
	return -1;
}

void verSaldos(int pos) {
	cout << "\n--- SALDOS ---\n";
	cout << "Cuenta Corriente: $" << clientes[pos][8] << endl;
	cout << "Cuenta de Ahorro: $" << clientes[pos][9] << endl;
}

void verDatosCuenta(int pos) {
	cout << "\n--- DATOS DEL CLIENTE ---\n";
	cout << "Cedula: " << clientes[pos][0] << endl;
	cout << "Nombre: " << clientes[pos][1] << " "
	     << clientes[pos][2] << endl;
	cout << "Correo: " << clientes[pos][5] << endl;
	cout << "Número de Cuenta Corriente: " << clientes[pos][10] << endl;
	cout << "Saldo cuenta Corriete: $" << clientes[pos][8] << endl;
	cout << "Número de Cuenta de Ahorros: " << clientes[pos][11] << endl;
	cout << "Saldo cuenta Ahorrro: $" << clientes[pos][9] << endl;
	cout << "Estado: " << clientes[pos][12] << endl;
}

void menuClienteIni(int pos) {
	int opcion;
	do {
		cout << "\n====== MENU CLIENTE ======\n";
		cout << "1. Ver saldo\n";
		cout << "2. Ver datos de la cuenta\n";
		cout << "3. Actualizar datos\n";
		cout << "4. Eliminar datos\n";
		cout << "0. Cerrar sesión\n";
		cout << "Seleccione: ";
		cin >> opcion;

		switch (opcion) {
			case 1:
				verSaldos(pos);
				break;
			case 2:
				verDatosCuenta(pos);
				break;
		    case 3: 
			    actualizarCliente(); 
			    break;
            case 4:
			    eliminarCliente(); 
			    break;
			case 0:
				cout << "Sesion cerrada.\n";
				break;
			default:
				cout << "Opción invalida.\n";
		}
	} while (opcion != 0);
}


void menuClientes() {
	int opcion;
	do {
		cout << "\n====== CLIENTES ======\n";
		cout << "1. Crear cuenta\n";
		cout << "2. Iniciar sesión\n";
		cout << "0. Volver\n";
		cout << "Seleccione una opcion: ";
		cin >> opcion;

		if(opcion == 1) {
			crearCuentaCliente();
		} else if(opcion == 2) {
			int pos = iniciarSesion();
			if(pos != -1) {
				menuClienteIni(pos);
			}
		}
	} while(opcion != 0);
}


//Prestamos
void depositarPrestamoEnCuenta(int posCliente, float monto) {
	float saldo;
	char textoSaldo[50];

	saldo = atof(clientes[posCliente][9].c_str());
	saldo = saldo + monto;

	sprintf(textoSaldo, "%.2f", saldo);
	clientes[posCliente][9] = textoSaldo;
}

void guardarTodosPrestamosCSV() {
    ofstream archivo("prestamos.csv");

    archivo << "CedulaCliente;TipoPrestamo;Monto;Cuotas;SaldoPendiente;Estado;Garante\n";

    for (int i = 0; i < totalPrestamos; i++) {
        archivo << prestamos[i][0] << ";"
                << prestamos[i][1] << ";"
                << prestamos[i][2] << ";"
                << prestamos[i][3] << ";"
                << prestamos[i][4] << ";"
                << prestamos[i][5] << ";"
                << prestamos[i][6] << "\n";
    }

    archivo.close();
}


void crearPrestamo() {
	string cedulaCliente;
	float monto;


	cout << "\n--- CREAR PRESTAMO ---\n";

	cout << "Cedula del cliente: ";
	cin >> cedulaCliente;


	int posCliente = -1;
	for (int i = 0; i < totalClientes; i++) {
		if (clientes[i][0] == cedulaCliente) {
			posCliente = i;
			break;
		}
	}

	if (posCliente == -1) {
		cout << "Cliente no encontrado.\n";
		return;
	}

	prestamos[totalPrestamos][0] = cedulaCliente;

	cout << "Tipo de prestamo: ";
	cin >> prestamos[totalPrestamos][1];

	cout << "Monto del prestamo: ";
	cin >> monto;

	cout << "Numero de cuotas: ";
	cin >> prestamos[totalPrestamos][3];

	prestamos[totalPrestamos][2] = "";
	prestamos[totalPrestamos][4] = "";
	prestamos[totalPrestamos][5] = "ACTIVO";

	cout << "Nombre del garante: ";
	cin >> prestamos[totalPrestamos][6];

	cout << "Cedula del garante: ";
	cin >> prestamos[totalPrestamos][7];

	if (prestamos[totalPrestamos][7] == cedulaCliente) {
		cout << "El garante no puede ser el mismo cliente.\n";
		return;
	}

	char textoMonto[50];
	sprintf(textoMonto, "%.2f", monto);
	prestamos[totalPrestamos][2] = textoMonto;
	prestamos[totalPrestamos][4] = textoMonto;

	depositarPrestamoEnCuenta(posCliente, monto);

	totalPrestamos++;

	guardarTodosClientesCSV();
	guardarTodosPrestamosCSV();

	cout << "Prestamo creado y dinero depositado en cuenta corriente.\n";
}


//Depositar
void depositar() {
	string numCuenta;
	float monto;
	float saldo;
	char textoSaldo[50];

	cout << "\n--- DEPOSITAR DINERO ---\n";
	cout << "Ingrese numero de cuenta: ";
	cin >> numCuenta;

	cout << "Ingrese monto a depositar: ";
	cin >> monto;

	if (monto <= 0) {
		cout << "Monto invalido.\n";
		return;
	}

	for (int i = 0; i < totalClientes; i++) {

		// Cuenta corriente
		if (clientes[i][10] == numCuenta) {

			if (clientes[i][12] != "ACTIVO") {
				cout << "Cuenta bloqueada.\n";
				return;
			}

			saldo = atof(clientes[i][8].c_str());
			saldo += monto;

			sprintf(textoSaldo, "%.2f", saldo);
			clientes[i][8] = textoSaldo;

			guardarTodosClientesCSV();
			cout << "Deposito realizado en cuenta corriente.\n";
			return;
		}

		// Cuenta de ahorro
		if (clientes[i][11] == numCuenta) {

			if (clientes[i][12] != "ACTIVO") {
				cout << "Cuenta bloqueada.\n";
				return;
			}

			saldo = atof(clientes[i][9].c_str());
			saldo += monto;

			sprintf(textoSaldo, "%.2f", saldo);
			clientes[i][9] = textoSaldo;

			guardarTodosClientesCSV();
			cout << "Deposito realizado en cuenta de ahorro.\n";
			return;
		}
	}

	cout << "Numero de cuenta no encontrado.\n";
}


//Empleados
void guardarTodosEmpleadosCSV() {
	ofstream archivo("empleados.csv");

	archivo << "Cedula;Nombre;Apellido;Direccion;Telefono;Correo;FechaNacimiento;Contrasena;Estado\n";

	for (int i = 0; i < totalEmpleados; i++) {
		archivo << empleados[i][0] << ";"
		        << empleados[i][1] << ";"
		        << empleados[i][2] << ";"
		        << empleados[i][3] << ";"
		        << empleados[i][4] << ";"
		        << empleados[i][5] << ";"
		        << empleados[i][6] << ";"
		        << empleados[i][7] << ";"
		        << empleados[i][8] << "\n";
	}

	archivo.close();
}

void actualizarEmpleado() {
    string cedula;
    cout << "\nIngrese cedula del empleado: ";
    cin >> cedula;

    for (int i = 0; i < totalEmpleados; i++) {
        if (empleados[i][0] == cedula) {

            cout << "Nuevo telefono: ";
            cin >> empleados[i][4];

            cout << "Nuevo correo: ";
            cin >> empleados[i][5];

            guardarTodosEmpleadosCSV();

            cout << "Empleado actualizado correctamente.\n";
            return;
        }
    }

    cout << "Empleado no encontrado.\n";
}

void eliminarEmpleado() {
    string cedula;
    cout << "\nIngrese cedula del empleado: ";
    cin >> cedula;

    for (int i = 0; i < totalEmpleados; i++) {
        if (empleados[i][0] == cedula) {

            empleados[i][8] = "INACTIVO";

            guardarTodosEmpleadosCSV();

            cout << "Empleado desactivado correctamente.\n";
            return;
        }
    }

    cout << "Empleado no encontrado.\n";
}

void crearCuentaEmpleado() {
	cout << "\n--- CREAR CUENTA ---\n";

	cout << "Cedula: ";
	cin >> empleados[totalEmpleados][0];
	cout << "Nombre: ";
	cin >> empleados[totalEmpleados][1];
	cout << "Apellido: ";
	cin >> empleados[totalEmpleados][2];
	cout << "Direccion: ";
	cin >> empleados[totalEmpleados][3];
	cout << "Telefono: ";
	cin >> empleados[totalEmpleados][4];
	cout << "Correo: ";
	cin >> empleados[totalEmpleados][5];
	cout << "Fecha Nacimiento: ";
	cin >> empleados[totalEmpleados][6];

	cout << "Cree una contraseña: ";
	cin >> empleados[totalEmpleados][7];

	empleados[totalEmpleados][8] = "ACTIVO";

	totalEmpleados++;
	guardarTodosEmpleadosCSV();

	cout << "Cuenta creada correctamente.\n";
}

int iniciarSesionE() {
	string cedulaE, passE;

	cout << "\nCedula: ";
	cin >> cedulaE;
	cout << "Contraseña: ";
	cin >> passE;

	for (int i = 0; i < totalEmpleados; i++) {
		if (empleados[i][0] == cedulaE &&
		        empleados[i][7] == passE) {

			cout << "\nBienvenido "
			     << empleados[i][1] << " "
			     << empleados[i][2] << endl;
			return i;
		}
	}

	cout << "Cedula o contrasena incorrecta.\n";
	return -1;
}

void buscarClienteEmpleado() {
	string dato;
	cout << "\n--- BUSCAR CLIENTE ---\n";
	cout << "Ingrese cedula o nombre: ";
	cin >> dato;
	bool encontrado = false;
	for(int i = 0; i < totalClientes; i++) {
		if(clientes[i][0] == dato || clientes[i][1] == dato) {

			cout << "\nCliente encontrado:\n";
			cout << "Cedula: " << clientes[i][0] << endl;
			cout << "Nombre: " << clientes[i][1] << " " << clientes[i][2] << endl;
			cout << "Direccion: " << clientes[i][3] << endl;
			cout << "Telefono: " << clientes[i][4] << endl;
			cout << "Correo: " << clientes[i][5] << endl;
			cout << "Estado: " << clientes[i][12] << endl;

			cout << "\n--- CUENTAS ---\n";
			cout << "Cuenta Corriente\n";
			cout << "Numero: " << clientes[i][10] << endl;
			cout << "Saldo: $" << clientes[i][8] << endl;

			cout << "\nCuenta de Ahorro\n";
			cout << "Numero: " << clientes[i][11] << endl;
			cout << "Saldo: $" << clientes[i][9] << endl;

			cout << "\n--- PRESTAMOS ---\n";
			bool tienePrestamos = false;

			for(int j = 0; j < totalPrestamos; j++) {
				if(prestamos[j][0] == clientes[i][0]) {
					cout << "Monto: $" << prestamos[j][2]
					     << "  Cuotas: " << prestamos[j][3]
					     << "  Estado: " << prestamos[j][5] << endl;
					tienePrestamos = true;
				}
			}

			if(!tienePrestamos) {
				cout << "No tiene prestamos activos.\n";
			}

			encontrado = true;
			break;
		}
	}
	if(!encontrado) {
		cout << "Cliente no encontrado.\n";
	}
}

void menuEmpleadoIni() {
	int op;
	do {
		cout << "\n===== MENU EMPLEADO ======\n";
		cout << "1. Crear prestamo\n";
		cout << "2. Buscar cliente\n";
		cout << "3. Depositar\n";
		cout << "4. Actualizar datos\n";
		cout << "5. Eliminar datos\n";
		cout << "0. Cerrar sesion\n";
		cout << "Seleccione: ";
		cin >> op;

		switch(op) {
			case 1:
				crearPrestamo();
				break;
			case 2:
				buscarClienteEmpleado();
				break;
			case 3:
				depositar();
				break;
			case 4: 
			    actualizarEmpleado(); 
			    break;
            case 5:
			    eliminarEmpleado(); 
			    break;
			case 0:
				cout << "Sesión cerrada.\n";
				break;
			default:
				cout << "Opción invalida\n";
		}
	} while(op != 0);
}

void menuEmpleado() {
	int opcion;
	do {
		cout << "\n====== EMPLEADO ======\n";
		cout << "1. Iniciar sesión\n";
		cout << "2. Crear cuenta\n";
		cout << "0. Volver\n";
		cout << "Seleccione una opcion: ";
		cin >> opcion;

		switch(opcion) {
			case 1: {
				int pos = iniciarSesionE();
				if (pos != -1) {
					menuEmpleadoIni();
				}
				break;
			}
			case 2:
				crearCuentaEmpleado();
			
			case 0:
				cout << "Volviendo al menu principal...\n";
				break;
			default:
				cout << "Opcion invalida\n";
		}
	} while(opcion != 0);
}


//MENU PRINCIPAL
void menuPrincipal() {
	int opcion;
	do {
		cout << "\n============================\n";
		cout << "   SISTEMA BANCARIO\n";
		cout << "============================\n";
		cout << "1. Clientes\n";
		cout << "2. Empleado\n";
		cout << "0. Salir\n";
		cout << "Seleccione una opcion: ";
		cin >> opcion;

		switch(opcion) {
			case 1:
				menuClientes();
				break;
			case 2:
				menuEmpleado();
				break;
			case 0:
				cout << "Saliendo...\n";
				break;
			default:
				cout << "Opcion invalida\n";
		}
	} while(opcion != 0);
}


//Main
int main() {
	setlocale(LC_ALL,"spanish");
	srand(time(NULL));
	crearArchivoClientes();
	cargarClientesCSV();
	crearArchivoEmpleados();
	cargarEmpleadosCSV();
	crearArchivoPrestamos();
	cargarPrestamosCSV();
	menuPrincipal();
	return 0;
}



